package org.haganecobol.libcobj.user_util.indexed_file;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.EnumSource;
import org.junit.jupiter.params.provider.ValueSource;

/** The sub commands of cobj-idx. */
class IndexedFileUtilMainTest {
    private static final UserDataFormat TXT = UserDataFormat.LINE_SEQUENTIAL;
    private static final UserDataFormat BIN = UserDataFormat.SEQUENTIAL;

    @TempDir Path tempDir;

    private IndexedFileUtilHarness harness;
    private Path file;

    @BeforeEach
    void setUp() throws Exception {
        harness = new IndexedFileUtilHarness();
        file = tempDir.resolve("test.idx");
        // primary key: 1-2, unique key: 3, key with duplicates: 4
        IndexedFileUtilHarness.create("create", file.toString(), "-s", "5", "-k", "1,2:3,1:d4,1");
    }

    @AfterEach
    void tearDown() {
        harness.close();
    }

    private Path write(String name, String content) throws Exception {
        return Files.write(tempDir.resolve(name), content.getBytes(StandardCharsets.US_ASCII));
    }

    private static String count(Path file) throws Exception {
        return IndexedFileUtilHarness.query(file, "select count(*) from table0");
    }

    private String notValid(Path path) {
        return "error: '" + path + "' is not a valid indexed file.\n";
    }

    @Test
    void createMakesAnEmptyFileThatInfoDescribes() throws Exception {
        assertEquals(0, IndexedFileUtilHarness.info(file));
        assertEquals(
                "Size of a record: 5\n"
                        + "Number of records: 0\n"
                        + "Primary key position: 1-2\n"
                        + "Alternate key position (No duplicate): 3-3\n"
                        + "Alternate key position (Duplicates): 4-4\n",
                harness.out());
        assertEquals("", harness.err());
    }

    @Test
    void createOverwritesAnExistingFileOnlyWithTheNewOption() throws Exception {
        IndexedFileUtilHarness.load(file, false, TXT, write("in", "01ax-\n"));
        Exception e =
                assertThrows(
                        IllegalArgumentException.class,
                        () ->
                                IndexedFileUtilHarness.create(
                                        "create", file.toString(), "-s", "9", "-k", "1,1"));
        assertEquals(
                file + " already exists. Use -n or --new option to overwrite it.", e.getMessage());
        assertEquals("1", count(file));

        IndexedFileUtilHarness.create("create", file.toString(), "-n", "-s", "9", "-k", "1,1");
        assertEquals("0", count(file));
        IndexedFileUtilHarness.info(file);
        assertEquals(
                "Size of a record: 9\nNumber of records: 0\nPrimary key position: 1-1\n",
                harness.out());
    }

    @Test
    void createReportsThatTheFileCannotBeOpened() {
        Path missing = tempDir.resolve("missing").resolve("a.idx");
        Exception e =
                assertThrows(
                        IllegalArgumentException.class,
                        () ->
                                IndexedFileUtilHarness.create(
                                        "create", missing.toString(), "-s", "9", "-k", "1,1"));
        assertEquals("failed to open the indexed file.", e.getMessage());
    }

    @Test
    void loadAndUnloadATextFile() throws Exception {
        assertEquals(
                0, IndexedFileUtilHarness.load(file, false, TXT, write("in", "01ax1\n02b 2\n")));
        assertEquals("2", count(file));
        Path output = tempDir.resolve("out");
        assertEquals(0, IndexedFileUtilHarness.unload(file, TXT, output));
        assertEquals(
                "01ax1\n02b 2\n",
                new String(Files.readAllBytes(output), StandardCharsets.US_ASCII));
        assertEquals("", harness.err());
        assertEquals("0", IndexedFileUtilHarness.query(file, "select count(*) from file_lock"));
    }

    @Test
    void loadAndUnloadABinaryFile() throws Exception {
        assertEquals(0, IndexedFileUtilHarness.load(file, false, BIN, write("in", "01ax102b 2")));
        assertEquals(0, IndexedFileUtilHarness.unload(file, BIN, null));
        assertEquals("01ax102b 2\n", harness.out());
    }

    @ParameterizedTest
    @EnumSource(UserDataFormat.class)
    void loadFromTheStandardInput(UserDataFormat format) throws Exception {
        harness.setIn(format == TXT ? "01ax1\n02bx2\n" : "01ax102bx2\n");
        assertEquals(0, IndexedFileUtilHarness.load(file, false, format, null));
        assertEquals(0, IndexedFileUtilHarness.unload(file, TXT, null));
        assertEquals("01ax1\n02bx2\n", harness.out());
    }

    @ParameterizedTest
    @EnumSource(UserDataFormat.class)
    void unloadOfAnEmptyFileWritesNothing(UserDataFormat format) throws Exception {
        Path output = tempDir.resolve("out");
        assertEquals(0, IndexedFileUtilHarness.unload(file, format, output));
        assertEquals(0, Files.size(output));
    }

    @Test
    void loadAddsRecordsOrReplacesThemAll() throws Exception {
        IndexedFileUtilHarness.load(file, false, TXT, write("in1", "01ax1\n"));
        IndexedFileUtilHarness.load(file, false, TXT, write("in2", "02bx2\n"));
        assertEquals("2", count(file));
        assertEquals(0, IndexedFileUtilHarness.load(file, true, TXT, write("in3", "01cx3\n")));
        IndexedFileUtilHarness.unload(file, TXT, null);
        assertEquals("01cx3\n", harness.out());
    }

    @ParameterizedTest
    @ValueSource(strings = {"02bx2\n01cx3\n", "02ax2\n"})
    void loadOfADuplicateKeyLoadsNothing(String input) throws Exception {
        IndexedFileUtilHarness.load(file, false, TXT, write("in1", "01ax1\n"));
        assertEquals(1, IndexedFileUtilHarness.load(file, false, TXT, write("in2", input)));
        assertEquals("error: loading fails because of duplicate keys.\n", harness.err());
        assertEquals("1", count(file));
    }

    @ParameterizedTest
    @EnumSource(UserDataFormat.class)
    void loadOfARecordWithAWrongSizeFails(UserDataFormat format) throws Exception {
        String input = format == TXT ? "01ax1\n02bx\n" : "01ax102bx";
        assertEquals(1, IndexedFileUtilHarness.load(file, false, format, write("in", input)));
        assertEquals("error: all record must have the length of 5 bytes.\n", harness.err());
        assertEquals("0", count(file));
    }

    @Test
    void loadAndUnloadOfALockedFileAreIoErrors() throws Exception {
        IndexedFileUtilHarness.execute(
                file, "insert into file_lock values ('other', '1', null, 'OUTPUT')");
        assertEquals(1, IndexedFileUtilHarness.load(file, false, TXT, write("in", "01ax1\n")));
        assertEquals(1, IndexedFileUtilHarness.unload(file, TXT, null));
        assertEquals("error: IO error.\nerror: IO error.\n", harness.err());

        IndexedFileUtilHarness.unlock(file);
        assertEquals(0, IndexedFileUtilHarness.unload(file, TXT, null));
    }

    @Test
    void unloadToAnUnwritableFileIsAnIoError() throws Exception {
        assertEquals(1, IndexedFileUtilHarness.unload(file, TXT, tempDir));
        assertEquals("error: IO error.\n", harness.err());
    }

    @Test
    void commandsOnAMissingFileFail() throws Exception {
        Path missing = tempDir.resolve("missing.idx");
        assertEquals(1, IndexedFileUtilHarness.info(missing));
        assertEquals(1, IndexedFileUtilHarness.load(missing, false, TXT, null));
        assertEquals(1, IndexedFileUtilHarness.unload(missing, TXT, null));
        String message = "error: '" + missing + "' does not exist.\n";
        assertEquals(message + message + message, harness.err());
        assertFalse(Files.exists(missing));
    }

    private void assertNotAnIndexedFile(Path path) throws Exception {
        assertEquals(1, IndexedFileUtilHarness.info(path));
        assertEquals(1, IndexedFileUtilHarness.load(path, false, TXT, null));
        assertEquals(1, IndexedFileUtilHarness.unload(path, TXT, null));
        assertEquals(notValid(path) + notValid(path) + notValid(path), harness.err());
        assertEquals("", harness.out());
    }

    @Test
    void commandsOnADirectoryFail() throws Exception {
        assertNotAnIndexedFile(tempDir);
    }

    @Test
    void commandsOnAFileThatIsNotADatabaseFail() throws Exception {
        assertNotAnIndexedFile(write("plain.txt", "this is not a database, but a plain text"));
    }

    @Test
    void commandsOnADatabaseWithoutTheRecordSizeFail() throws Exception {
        IndexedFileUtilHarness.execute(file, "delete from metadata_string_int");
        assertNotAnIndexedFile(file);
    }

    @Test
    void migrateAddsTheLockTableAndColumnsToAnOldFile() throws Exception {
        IndexedFileUtilHarness.load(file, false, TXT, write("in", "01ax1\n"));
        IndexedFileUtilHarness.execute(
                file,
                "drop table file_lock",
                "create table old (key blob not null primary key, value blob not null)",
                "insert into old select key, value from table0",
                "drop table table0",
                "alter table old rename to table0");
        IndexedFileUtilHarness.migrate(file);
        IndexedFileUtilHarness.migrate(file);
        assertEquals(
                "key,value,locked_by,process_id,locked_at",
                IndexedFileUtilHarness.query(
                        file, "select group_concat(name) from pragma_table_info('table0')"));
        assertEquals(0, IndexedFileUtilHarness.unload(file, TXT, null));
        assertEquals("01ax1\n", harness.out());
    }

    @Test
    void unlockClearsFileLocksAndRecordLocks() throws Exception {
        IndexedFileUtilHarness.load(file, false, TXT, write("in", "01ax1\n"));
        IndexedFileUtilHarness.execute(
                file,
                "insert into file_lock values ('other', '1', null, 'I-O')",
                "update table0 set locked_by = 'other', process_id = '1', locked_at = 'now'");
        IndexedFileUtilHarness.unlock(file);
        assertEquals("0", IndexedFileUtilHarness.query(file, "select count(*) from file_lock"));
        assertEquals(
                "1",
                IndexedFileUtilHarness.query(
                        file,
                        "select count(*) from table0 where locked_by is null and process_id is"
                                + " null and locked_at is null"));
    }

    @Test
    void migrateAndUnlockReportAFileThatIsNotADatabase() throws Exception {
        Path plain = write("plain.txt", "this is not a database, but a plain text");
        String message = "failed to connect to the indexed file: " + plain;
        assertEquals(
                message,
                assertThrows(Exception.class, () -> IndexedFileUtilHarness.migrate(plain))
                        .getMessage());
        assertEquals(
                message,
                assertThrows(Exception.class, () -> IndexedFileUtilHarness.unlock(plain))
                        .getMessage());
    }

    @Test
    void helpDescribesEverySubCommandAndOption() throws Exception {
        IndexedFileUtilHarness.help();
        String help = harness.out();
        for (String subCommand :
                new String[] {"info", "create", "load", "unload", "migrate", "unlock"}) {
            assertTrue(
                    help.contains(System.lineSeparator() + "cobj-idx " + subCommand + " <indexed"),
                    subCommand);
        }
        for (String option : new String[] {"-f <format>", "-h --help", "-n, --new", "-v, "}) {
            assertTrue(help.contains(System.lineSeparator() + "" + option), option);
        }
    }
}
