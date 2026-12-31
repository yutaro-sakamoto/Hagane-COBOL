package org.haganecobol.libcobj.file;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;
import static org.junit.jupiter.api.Assumptions.assumeTrue;

import java.io.IOException;
import java.io.InputStream;
import java.lang.reflect.Field;
import java.nio.file.Files;
import java.nio.file.LinkOption;
import java.nio.file.Path;
import java.nio.file.attribute.PosixFilePermissions;
import java.util.HashMap;
import java.util.Map;
import java.util.stream.Stream;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;
import org.sqlite.SQLiteJDBCLoader;
import org.sqlite.util.OSInfo;

/** Extraction of the native library of sqlite-jdbc to a directory shared by processes. */
class SqliteNativeLibraryTest {
    private static final String LIB_PATH = "org.sqlite.lib.path";
    private static final String LIB_NAME = "org.sqlite.lib.name";
    private static final String TMPDIR = "org.sqlite.tmpdir";
    private static final String USER_NAME = "user.name";

    @TempDir Path tempDir;

    private final Map<String, String> savedProperties = new HashMap<>();
    private boolean savedPrepared;
    private Path directory;
    private Path library;

    @BeforeEach
    void setUp() throws Exception {
        for (String name : new String[] {LIB_PATH, LIB_NAME, TMPDIR, USER_NAME}) {
            savedProperties.put(name, System.getProperty(name));
        }
        savedPrepared = preparedField().getBoolean(null);
        System.clearProperty(LIB_PATH);
        System.clearProperty(LIB_NAME);
        System.setProperty(TMPDIR, tempDir.toString());
        preparedField().setBoolean(null, false);
        directory =
                tempDir.resolve(
                        "hagane-cobol-sqlitejdbc-"
                                + SQLiteJDBCLoader.getVersion()
                                + "-"
                                + OSInfo.getNativeLibFolderPathForCurrentOS().replace('/', '-'));
        library = directory.resolve(System.mapLibraryName("sqlitejdbc"));
    }

    @AfterEach
    void tearDown() throws Exception {
        for (Map.Entry<String, String> e : savedProperties.entrySet()) {
            if (e.getValue() == null) {
                System.clearProperty(e.getKey());
            } else {
                System.setProperty(e.getKey(), e.getValue());
            }
        }
        preparedField().setBoolean(null, savedPrepared);
    }

    /** The preparation runs once per process, so the tests have to rewind it. */
    private static Field preparedField() throws NoSuchFieldException {
        Field field = SqliteNativeLibrary.class.getDeclaredField("prepared");
        field.setAccessible(true);
        return field;
    }

    private static byte[] bundledLibrary() throws IOException {
        String resource =
                "/org/sqlite/native/"
                        + OSInfo.getNativeLibFolderPathForCurrentOS()
                        + "/"
                        + System.mapLibraryName("sqlitejdbc");
        try (InputStream input = SQLiteJDBCLoader.class.getResourceAsStream(resource)) {
            return input.readAllBytes();
        }
    }

    private static void assumePosix(Path path) {
        assumeTrue(path.getFileSystem().supportedFileAttributeViews().contains("posix"));
    }

    private static void assertNotConfigured() {
        assertNull(System.getProperty(LIB_PATH));
        assertNull(System.getProperty(LIB_NAME));
    }

    private void assertConfigured() throws IOException {
        assertEquals(directory.toString(), System.getProperty(LIB_PATH));
        assertEquals(library.getFileName().toString(), System.getProperty(LIB_NAME));
        assertArrayEquals(bundledLibrary(), Files.readAllBytes(library));
    }

    @Test
    void theLibraryIsExtractedAndSqliteJdbcIsPointedToIt() throws Exception {
        SqliteNativeLibrary.prepare();
        assertConfigured();
        try (Stream<Path> files = Files.list(directory)) {
            assertEquals(1, files.count(), "no temporary file is left");
        }
        if (directory.getFileSystem().supportedFileAttributeViews().contains("posix")) {
            assertEquals(
                    "rwx------",
                    PosixFilePermissions.toString(Files.getPosixFilePermissions(directory)));
        }
    }

    @Test
    void anExtractedLibraryIsReused() throws Exception {
        SqliteNativeLibrary.prepare();
        Object key = Files.getLastModifiedTime(library);
        System.clearProperty(LIB_PATH);
        System.clearProperty(LIB_NAME);
        preparedField().setBoolean(null, false);
        SqliteNativeLibrary.prepare();
        assertConfigured();
        assertEquals(key, Files.getLastModifiedTime(library));
    }

    @Test
    void aTruncatedLibraryIsReplaced() throws Exception {
        SqliteNativeLibrary.prepare();
        Files.write(library, new byte[] {1, 2, 3});
        preparedField().setBoolean(null, false);
        System.clearProperty(LIB_PATH);
        System.clearProperty(LIB_NAME);
        SqliteNativeLibrary.prepare();
        assertConfigured();
    }

    @Test
    void thePreparationRunsOnlyOnce() throws Exception {
        preparedField().setBoolean(null, true);
        SqliteNativeLibrary.prepare();
        assertNotConfigured();
        assertFalse(Files.exists(directory));
    }

    @ParameterizedTest
    @ValueSource(strings = {LIB_PATH, LIB_NAME})
    void theSettingsOfTheUserAreRespected(String property) {
        System.setProperty(property, "user-setting");
        SqliteNativeLibrary.prepare();
        assertEquals("user-setting", System.getProperty(property));
        assertNull(System.getProperty(LIB_PATH.equals(property) ? LIB_NAME : LIB_PATH));
        assertFalse(Files.exists(directory));
    }

    @Test
    void aSymbolicLinkIsNotTrusted() throws Exception {
        assumePosix(tempDir);
        Path target = Files.createDirectory(tempDir.resolve("target"));
        Files.createSymbolicLink(directory, target);
        SqliteNativeLibrary.prepare();
        assertNotConfigured();
        assertFalse(Files.exists(target.resolve(library.getFileName()), LinkOption.NOFOLLOW_LINKS));
    }

    @ParameterizedTest
    @ValueSource(strings = {"rwxrwx---", "rwx----w-"})
    void aDirectoryWritableByOthersIsNotTrusted(String permissions) throws Exception {
        assumePosix(tempDir);
        Files.createDirectory(directory);
        Files.setPosixFilePermissions(directory, PosixFilePermissions.fromString(permissions));
        SqliteNativeLibrary.prepare();
        assertNotConfigured();
        assertFalse(Files.exists(library));
    }

    @Test
    void aDirectoryOfAnotherUserIsNotTrusted() throws Exception {
        assumePosix(tempDir);
        Files.createDirectory(
                directory,
                PosixFilePermissions.asFileAttribute(PosixFilePermissions.fromString("rwx------")));
        System.setProperty(USER_NAME, "somebody-else");
        SqliteNativeLibrary.prepare();
        assertNotConfigured();
        assertFalse(Files.exists(library));
    }

    @Test
    void aFailureToPlaceTheLibraryLeavesNoTemporaryFile() throws Exception {
        assumePosix(tempDir);
        Files.createDirectory(
                directory,
                PosixFilePermissions.asFileAttribute(PosixFilePermissions.fromString("rwx------")));
        // A directory that is not empty cannot be replaced by the library
        Files.createDirectories(library.resolve("child"));
        SqliteNativeLibrary.prepare();
        assertNotConfigured();
        assertTrue(Files.isDirectory(library));
        try (Stream<Path> files = Files.list(directory)) {
            assertEquals(1, files.count());
        }
    }

    @Test
    void anUnusableTemporaryDirectoryIsIgnored() throws Exception {
        Path notADirectory = Files.write(tempDir.resolve("file"), new byte[] {0});
        System.setProperty(TMPDIR, notADirectory.toString());
        SqliteNativeLibrary.prepare();
        assertNotConfigured();
    }
}
