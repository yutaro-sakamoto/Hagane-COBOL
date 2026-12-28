/*
 * Copyright (C) 2026 TOKYO SYSTEM HOUSE Co., Ltd.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation; either version 3.0,
 * or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; see the file COPYING.LIB.  If
 * not, write to the Free Software Foundation, 51 Franklin Street, Fifth Floor
 * Boston, MA 02110-1301 USA
 */
package org.haganecobol.libcobj.file;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertSame;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.io.IOException;
import java.nio.file.Files;
import java.util.stream.Stream;
import org.haganecobol.libcobj.common.CobolModule;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.MethodSource;
import org.junit.jupiter.params.provider.ValueSource;

/** The checks and FILE STATUS values common to all organizations. */
class CobolFileStatementTest extends FileStatementTestBase {
    private static final int INPUT = CobolFile.COB_OPEN_INPUT;
    private static final int OUTPUT = CobolFile.COB_OPEN_OUTPUT;
    private static final int I_O = CobolFile.COB_OPEN_I_O;
    private static final int EXTEND = CobolFile.COB_OPEN_EXTEND;

    private FileSpec spec(String name) {
        return new FileSpec(CobolFile.COB_ORG_SEQUENTIAL, path(name));
    }

    /** A file whose I/O returns the prepared result and records the options passed to it. */
    private static final class StubFile extends CobolFile {
        int result;
        int lastOptions = -1;
        boolean failOnOpen;

        StubFile(AbstractCobolField assign, int organization, int access) {
            this.select_name = "TEST-FILE";
            this.file_status = new byte[2];
            this.assign = assign;
            this.record = record(4);
            this.record_min = 4;
            this.record_max = 4;
            this.organization = (char) organization;
            this.access_mode = (char) access;
            this.file = new FileIO();
        }

        @Override
        public int open_(String filename, int mode, int sharing) throws IOException {
            if (failOnOpen) {
                throw new IOException("open");
            }
            return result;
        }

        @Override
        public int close_(int opt) {
            lastOptions = opt;
            return result;
        }

        @Override
        public int start_(int cond, AbstractCobolField key) {
            lastOptions = cond;
            return result;
        }

        @Override
        public int read_(AbstractCobolField key, int readOpts) {
            lastOptions = readOpts;
            return result;
        }

        @Override
        public int readNext(int readOpts) {
            lastOptions = readOpts;
            return result;
        }

        @Override
        public int write_(int opt) {
            lastOptions = opt;
            return result;
        }

        @Override
        public int rewrite_(int opt) {
            lastOptions = opt;
            return result;
        }

        @Override
        public int delete_() {
            lastOptions = 0;
            return result;
        }
    }

    private StubFile stub(int organization, int access) throws IOException {
        put("stub", "x");
        return new StubFile(alnum(path("stub")), organization, access);
    }

    private static void assertException(String name) {
        assertEquals(
                name,
                CobolRuntimeException.getExceptionName(CobolRuntimeException.getExceptionCode()));
    }

    static Stream<Arguments> organizations() {
        return Stream.of(
                Arguments.of(CobolFile.COB_ORG_SEQUENTIAL, CobolSequentialFile.class),
                Arguments.of(CobolFile.COB_ORG_LINE_SEQUENTIAL, CobolLineSequentialFile.class),
                Arguments.of(CobolFile.COB_ORG_RELATIVE, CobolRelativeFile.class),
                Arguments.of(CobolFile.COB_ORG_INDEXED, CobolIndexedFile.class),
                Arguments.of(CobolFile.COB_ORG_SORT, CobolFile.class));
    }

    @ParameterizedTest
    @MethodSource("organizations")
    void theFactoryChoosesTheClassByOrganization(int organization, Class<?> expected) {
        CobolFile file = new FileSpec(organization, "f").build();
        assertSame(expected, file.getClass());
        assertEquals(organization, file.organization);
    }

    // OPEN / CLOSE

    @ParameterizedTest
    @ValueSource(ints = {INPUT, I_O, EXTEND})
    void openOfAMissingFileFails(int mode) {
        CobolFile file = spec("none").build();
        file.open(mode, 0, status);
        assertStatus("35", file);
        assertException("EC-I-O-PERMANENT-ERROR");
        assertSame(file, CobolFile.getErrorFile());
        assertFalse(Files.exists(tempDir.resolve("none")));
    }

    @ParameterizedTest
    @CsvSource({"OC_IO_CREATES," + I_O, "OC_EXTEND_CREATES," + EXTEND})
    void missingFilesAreCreatedIfConfigured(String variable, int mode) throws Exception {
        CobolUtil.setEnv(variable, "yes");
        CobolFile file = spec("new").build();
        open(file, mode);
        close(file);
        assertEquals("", content("new"));
    }

    @ParameterizedTest
    @ValueSource(ints = {OUTPUT, I_O, EXTEND})
    void openCreatesAnOptionalFile(int mode) throws Exception {
        CobolFile file = spec("opt").optional().build();
        file.open(mode, 0, status);
        assertStatus("05", file);
        close(file);
        assertEquals("", content("opt"));
        file.open(mode, 0, status);
        assertStatus("00", file);
        close(file);
    }

    @Test
    void anOptionalMissingInputFileIsAtItsEnd() {
        CobolFile file = spec("opt").optional().build();
        file.open(INPUT, 0, status);
        assertStatus("05", file);
        assertEquals("10", readNext(file));
        assertException("EC-I-O-AT-END");
        file.start(CobolFile.COB_EQ, null, status);
        assertStatus("23", file);
        close(file);
        assertFalse(Files.exists(tempDir.resolve("opt")));
    }

    @ParameterizedTest
    @ValueSource(ints = {OUTPUT, EXTEND})
    void openInAMissingDirectoryIsAPermanentError(int mode) {
        CobolFile file = spec("dir/file").optional().build();
        file.open(mode, 0, status);
        assertStatus("30", file);
    }

    @Test
    void openOutputOfADirectoryIsDenied() throws Exception {
        Files.createDirectory(tempDir.resolve("dir"));
        CobolFile file = spec("dir").build();
        file.open(OUTPUT, 0, status);
        assertStatus("37", file);
    }

    @Test
    void openRejectsANulCharacterInTheName() {
        CobolFile file = new FileSpec(CobolFile.COB_ORG_SEQUENTIAL, path("a") + "\0b").build();
        file.open(OUTPUT, 0, status);
        assertStatus("30", file);
        assertFalse(Files.exists(tempDir.resolve("a")));
    }

    @Test
    void aFileCanBeOpenedOnceAndClosedOnce() {
        CobolFile file = spec("f").build();
        file.close(CobolFile.COB_CLOSE_NORMAL, status);
        assertStatus("42", file);
        assertException("EC-I-O-LOGIC-ERROR");
        open(file, OUTPUT);
        assertEquals(0, CobolRuntimeException.getExceptionCode());
        file.open(OUTPUT, 0, status);
        assertStatus("41", file);
        close(file);
        file.close(CobolFile.COB_CLOSE_NORMAL, null);
        assertArrayEquals(new byte[] {'4', '2'}, file.getFileStatus(), "without FILE STATUS");
    }

    @Test
    void closeWithLockPreventsReopening() {
        CobolFile file = spec("f").build();
        open(file, OUTPUT);
        file.close(CobolFile.COB_CLOSE_LOCK, status);
        assertStatus("00", file);
        file.open(INPUT, 0, status);
        assertStatus("38", file);
        file.cob_delete_file(status);
        assertStatus("38", file);
        assertTrue(Files.exists(tempDir.resolve("f")));
    }

    @Test
    void closeNoRewindClosesAndCloseUnitKeepsTheFileOpen() throws Exception {
        CobolFile file = spec("f").build();
        open(file, OUTPUT);
        write(file, "AAAA", 0);
        file.close(CobolFile.COB_CLOSE_UNIT, status);
        assertStatus("07", file);
        assertEquals("AAAA", content("f"));
        assertEquals("00", write(file, "BBBB", 0));
        file.close(CobolFile.COB_CLOSE_NO_REWIND, status);
        assertStatus("07", file);
        assertEquals("48", write(file, "CCCC", 0));
        assertEquals("AAAABBBB", content("f"));
    }

    @ParameterizedTest
    @CsvSource({
        CobolFile.COB_SPECIAL_KEYBOARD + "," + INPUT + ",00",
        CobolFile.COB_SPECIAL_KEYBOARD + "," + OUTPUT + ",30",
        CobolFile.COB_SPECIAL_DISPLAY + "," + OUTPUT + ",00",
        CobolFile.COB_SPECIAL_DISPLAY + "," + INPUT + ",30"
    })
    void keyboardIsInputOnlyAndDisplayIsOutputOnly(int special, int mode, String expected) {
        CobolFile file =
                new FileSpec(CobolFile.COB_ORG_LINE_SEQUENTIAL, null).special(special).build();
        file.open(mode, 0, status);
        assertStatus(expected, file);
        close(file);
        file.cob_delete_file(status);
        assertStatus("30", file);
    }

    @Test
    void filesAreSharedOnlyForReadingBetweenRunUnits() throws Exception {
        put("f", "AAAA");
        CobolFile file = spec("f").build();
        open(file, INPUT);
        assertEquals("00", openInOtherRunUnit(spec("f"), INPUT, 0));
        assertEquals("61", openInOtherRunUnit(spec("f"), INPUT, 1));
        assertEquals("61", openInOtherRunUnit(spec("f"), OUTPUT, 0));
        close(file);
        assertEquals("AAAA", content("f"));
        open(file, OUTPUT);
        assertEquals("61", openInOtherRunUnit(spec("f"), INPUT, 0));
        close(file);
    }

    @ParameterizedTest
    @CsvSource({
        CobolFile.ENOENT + ",35",
        CobolFile.EACCESS + ",37",
        CobolFile.EISDIR + ",37",
        CobolFile.EROFS + ",37",
        CobolFile.COB_STATUS_61_FILE_SHARING + ",61",
        CobolFile.COB_STATUS_91_NOT_AVAILABLE + ",91",
        CobolFile.COB_STATUS_92_VERSION_INCOMPATIBLE + ",92",
        CobolFile.COB_LINAGE_INVALID + ",57",
        CobolFile.EBADF + ",30"
    })
    void openAndDeleteFileMapTheCauseToTheStatus(int cause, String expected) throws Exception {
        StubFile file = stub(CobolFile.COB_ORG_SEQUENTIAL, CobolFile.COB_ACCESS_SEQUENTIAL);
        file.result = cause;
        file.open(INPUT, 0, status);
        assertStatus(expected, file);

        Files.delete(tempDir.resolve("stub"));
        file.cob_delete_file(status);
        assertStatus(expected, file);
    }

    @Test
    void anIoErrorOfOpenIsAPermanentError() throws Exception {
        StubFile file = stub(CobolFile.COB_ORG_SEQUENTIAL, CobolFile.COB_ACCESS_SEQUENTIAL);
        file.failOnOpen = true;
        file.open(INPUT, 0, status);
        assertStatus("30", file);
        Files.delete(tempDir.resolve("stub"));
        file.cob_delete_file(status);
        assertStatus("30", file);
    }

    // The mode checks

    @ParameterizedTest
    @CsvSource({
        // mode, READ, WRITE, REWRITE, DELETE, START
        INPUT + ",00,48,49,49,00",
        OUTPUT + ",47,00,49,49,47",
        I_O + ",00,48,43,43,00",
        EXTEND + ",47,00,49,49,47"
    })
    void sequentialAccessAllowsStatementsByOpenMode(
            int mode, String read, String write, String rewrite, String delete, String start)
            throws Exception {
        assertAllowed(CobolFile.COB_ACCESS_SEQUENTIAL, mode, read, write, rewrite, delete, start);
    }

    @ParameterizedTest
    @CsvSource({
        INPUT + ",00,48,49,49,00",
        OUTPUT + ",47,00,49,49,47",
        I_O + ",00,00,00,00,00",
        EXTEND + ",47,48,49,49,47"
    })
    void dynamicAccessAllowsStatementsByOpenMode(
            int mode, String read, String write, String rewrite, String delete, String start)
            throws Exception {
        assertAllowed(CobolFile.COB_ACCESS_DYNAMIC, mode, read, write, rewrite, delete, start);
    }

    private void assertAllowed(
            int access,
            int mode,
            String read,
            String write,
            String rewrite,
            String delete,
            String start)
            throws Exception {
        StubFile file = stub(CobolFile.COB_ORG_RELATIVE, access);
        open(file, mode);
        file.write(file.record, 0, status);
        assertStatus(write, file);
        file.rewrite(file.record, 0, status);
        assertStatus(rewrite, file);
        file.delete(status);
        assertStatus(delete, file);
        file.start(CobolFile.COB_GE, num(1, 1), status);
        assertStatus(start, file);
        file.read(num(1, 1), status, 0);
        assertStatus(read, file);
        close(file);
    }

    @Test
    void statementsForAClosedFileAreRejected() throws Exception {
        StubFile file = stub(CobolFile.COB_ORG_RELATIVE, CobolFile.COB_ACCESS_DYNAMIC);
        file.read(null, status, CobolFile.COB_READ_NEXT);
        assertStatus("47", file);
        file.start(CobolFile.COB_EQ, num(1, 1), status);
        assertStatus("47", file);
        file.write(file.record, 0, status);
        assertStatus("48", file);
        file.rewrite(file.record, 0, status);
        assertStatus("49", file);
        file.delete(status);
        assertStatus("49", file);
        assertEquals(-1, file.lastOptions, "no I/O was performed");
    }

    @Test
    void startIsRejectedForRandomAccess() throws Exception {
        StubFile file = stub(CobolFile.COB_ORG_RELATIVE, CobolFile.COB_ACCESS_RANDOM);
        open(file, I_O);
        file.start(CobolFile.COB_EQ, num(1, 1), status);
        assertStatus("47", file);
        close(file);
    }

    @Test
    void bothEndsOfTheFileAreRemembered() throws Exception {
        StubFile file = stub(CobolFile.COB_ORG_INDEXED, CobolFile.COB_ACCESS_DYNAMIC);
        open(file, INPUT);
        file.result = CobolFile.COB_STATUS_10_END_OF_FILE;
        file.read(0, status, CobolFile.COB_READ_PREVIOUS);
        assertStatus("10", file);
        file.read(0, status, CobolFile.COB_READ_PREVIOUS);
        assertStatus("46", file);
        file.read(0, status, CobolFile.COB_READ_NEXT);
        assertStatus("10", file);
        file.read(0, status, CobolFile.COB_READ_NEXT);
        assertStatus("46", file);

        file.result = 0;
        file.start(CobolFile.COB_EQ, num(1, 1), status);
        assertStatus("00", file);
        file.read(0, status, CobolFile.COB_READ_NEXT);
        assertStatus("00", file);
        close(file);
    }

    @ParameterizedTest
    @CsvSource({
        // OPEN mode, LOCK MODE, READ options, options passed to the I/O
        I_O + "," + CobolFile.COB_LOCK_AUTOMATIC + ",1,17",
        I_O + "," + CobolFile.COB_LOCK_AUTOMATIC + ",33,33",
        I_O + "," + CobolFile.COB_LOCK_MANUAL + ",1,1",
        I_O + "," + CobolFile.COB_LOCK_MANUAL + ",17,17",
        I_O + "," + CobolFile.COB_LOCK_EXCLUSIVE + ",17,1",
        INPUT + "," + CobolFile.COB_LOCK_AUTOMATIC + ",17,1"
    })
    void indexedReadLocksRecordsOnlyInIoModeWithoutExclusiveLock(
            int mode, int lockMode, int readOptions, int expected) throws Exception {
        StubFile file = stub(CobolFile.COB_ORG_INDEXED, CobolFile.COB_ACCESS_DYNAMIC);
        file.lock_mode = (char) lockMode;
        open(file, mode);
        file.read(null, status, readOptions);
        assertEquals(expected, file.lastOptions);
        close(file);
    }

    @Test
    void theRecordLengthIsStoredAfterRead() throws Exception {
        StubFile file = stub(CobolFile.COB_ORG_RELATIVE, CobolFile.COB_ACCESS_DYNAMIC);
        file.record_size = num(3, 0);
        open(file, INPUT);
        file.read(num(1, 1), status, 0);
        assertEquals(4, file.record_size.getInt());
        close(file);
    }

    @Test
    void theExMethodsPerformOnlyTheIo() throws Exception {
        StubFile file = stub(CobolFile.COB_ORG_RELATIVE, CobolFile.COB_ACCESS_DYNAMIC);
        AbstractCobolField key = num(1, 1);
        file.startEx(CobolFile.COB_GT, key, status);
        assertEquals(CobolFile.COB_GT, file.lastOptions);
        file.readEx(key, status, 11);
        assertEquals(11, file.lastOptions);
        file.writeEx(file.record, 12, status);
        assertEquals(12, file.lastOptions);
        file.rewriteEx(file.record, 13, status);
        assertEquals(13, file.lastOptions);
        file.deleteEx(status);
        assertEquals(0, file.lastOptions);
        file.openEx(OUTPUT, 0, status);
        assertEquals(CobolFile.COB_OPEN_CLOSED, file.open_mode);
        assertEquals("  ", get(status), "FILE STATUS is not updated");
    }

    // COMMIT, ROLLBACK, UNLOCK and the end of the run unit

    @Test
    void commitRollbackAndUnlockFlushTheOpenFiles() throws Exception {
        CobolFile file = spec("f").build();
        open(file, OUTPUT);
        write(file, "AAAA", 0);
        CobolFile.commit();
        assertEquals("AAAA", content("f"));
        write(file, "BBBB", 0);
        CobolFile.rollback();
        assertEquals("AAAABBBB", content("f"), "written records are not cancelled");
        write(file, "CCCC", 0);
        file.unlock(status);
        assertStatus("00", file);
        assertEquals("AAAABBBBCCCC", content("f"));
        close(file);
        file.unlock(status);
        assertStatus("00", file);
        CobolFile.commit();
    }

    @Test
    void exitFileIoClosesTheOpenFilesWithAWarning() throws Exception {
        CobolFile open = spec("open").build();
        CobolFile closed = spec("closed").build();
        open(open, OUTPUT);
        write(open, "AAAA", 0);
        open(closed, OUTPUT);
        close(closed);

        String err = captureErr(CobolFile::exitFileIO);

        assertEquals("WARNING - Implicit CLOSE of TEST-FILE (\"" + path("open") + "\") \n", err);
        assertEquals("AAAA", content("open"));
        assertEquals("", captureErr(CobolFile::exitFileIO), "nothing is left open");
    }

    @Test
    void exitFileIoReportsAFailedClose() throws Exception {
        StubFile file = stub(CobolFile.COB_ORG_SEQUENTIAL, CobolFile.COB_ACCESS_SEQUENTIAL);
        open(file, OUTPUT);
        file.result = CobolFile.COB_STATUS_30_PERMANENT_ERROR;
        String err = captureErr(CobolFile::exitFileIO);
        assertTrue(err.contains("failed with file status 30\n"), err);
    }

    @Test
    void resetThreadStateForgetsTheFiles() {
        CobolFile file = spec("f").build();
        open(file, OUTPUT);
        CobolFile.putExternalFile("EXT", file);
        CobolFile.setEopStatus(1);
        CobolFile.resetThreadState();
        assertNull(CobolFile.getErrorFile());
        assertNull(CobolFile.getExternalFile("EXT"));
        assertEquals(0, CobolFile.getEopStatus());
        assertEquals("", captureErr(CobolFile::exitFileIO));
        close(file);
    }

    @Test
    void externalFilesAreSharedByName() throws Exception {
        CobolFile first = spec("f").build();
        CobolFile second = spec("g").build();
        assertNull(CobolFile.getExternalFile("EXT"));
        assertNull(CobolFile.putExternalFile("EXT", first));
        assertSame(first, CobolFile.getExternalFile("EXT"));
        assertSame(first, CobolFile.putExternalFile("EXT", second));

        byte[] bytes = CobolFile.getExternalFileStatus("EXT");
        assertArrayEquals(new byte[2], bytes);
        assertSame(bytes, CobolFile.getExternalFileStatus("EXT"));
        assertNull(inOtherRunUnit(() -> CobolFile.getExternalFile("EXT")), "per run unit");
    }

    // The file name

    @ParameterizedTest
    @CsvSource({
        "covd_name,DD_covd_name",
        "covd_name,dd_covd_name",
        "covd_name,covd_name",
        "$COVD_DIR/file,",
        "$COVD_DIR/$COVD_NAME,"
    })
    void theFileNameIsMappedByEnvironmentVariables(String assign, String variable)
            throws Exception {
        mapFileNames();
        if (variable != null) {
            CobolUtil.setEnv(variable, path("file"));
        }
        CobolUtil.setEnv("COVD_DIR", tempDir.toString());
        CobolUtil.setEnv("COVD_NAME", "file");
        CobolFile file = new FileSpec(CobolFile.COB_ORG_SEQUENTIAL, assign).build();

        file.open(INPUT, 0, status);
        assertStatus("35", file);
        file.cob_delete_file(status);
        assertStatus("35", file);

        open(file, OUTPUT);
        write(file, "AAAA", 0);
        close(file);
        assertEquals("AAAA", content("file"));
    }

    @Test
    void simpleFileNamesAreLookedUpInTheFilePath() throws Exception {
        mapFileNames();
        CobolFile.cob_file_path = tempDir.toString();
        CobolFile file = new FileSpec(CobolFile.COB_ORG_SEQUENTIAL, "covd-name").build();
        file.open(INPUT, 0, status);
        assertStatus("35", file);
        file.cob_delete_file(status);
        assertStatus("35", file);
        open(file, OUTPUT);
        close(file);
        assertEquals("", content("covd-name"));
    }

    @Test
    void anUndefinedVariableInTheFileNameIsRemoved() throws Exception {
        mapFileNames();
        CobolFile file = spec("a$COVD_UNDEFINED.dat").build();
        open(file, OUTPUT);
        close(file);
        assertEquals("", content("a.dat"));
    }

    private void mapFileNames() {
        CobolModule.pop();
        CobolModule.push(newModule(1));
    }

    @Test
    void theSelectNameIsUsedWithoutAssign() {
        CobolFile.cob_file_path = tempDir.toString();
        mapFileNames();
        CobolFile file = new FileSpec(CobolFile.COB_ORG_SEQUENTIAL, null).build();
        assertEquals("TEST-FILE", file.getSelectName());
        file.open(INPUT, 0, status);
        assertStatus("35", file);
        file.cob_delete_file(status);
        assertStatus("35", file);
        open(file, OUTPUT);
        close(file);
        assertTrue(Files.exists(tempDir.resolve("TEST-FILE")));
    }

    // DELETE FILE

    @ParameterizedTest
    @ValueSource(ints = {0, 1})
    void deleteFileRemovesAClosedFile(int filenameMapping) {
        CobolModule.pop();
        CobolModule.push(newModule(filenameMapping));
        CobolFile file = spec("f").build();
        open(file, OUTPUT);
        file.cob_delete_file(status);
        assertStatus("41", file);
        assertTrue(Files.exists(tempDir.resolve("f")));
        close(file);
        file.cob_delete_file(status);
        assertStatus("00", file);
        assertFalse(Files.exists(tempDir.resolve("f")));
    }

    @Test
    void deleteFileOfANonEmptyDirectoryIsDenied() throws Exception {
        Files.createDirectory(tempDir.resolve("dir"));
        put("dir/child", "x");
        CobolFile file = spec("dir").build();
        file.open(OUTPUT, 0, status);
        file.cob_delete_file(status);
        assertStatus("37", file);
        assertEquals("x", content("dir/child"));
    }

    // Settings and messages

    @ParameterizedTest
    @CsvSource({"Y,1", "yes,1", "P,2", "p,2", "N,0"})
    void initReadsTheSyncSetting(String value, int expected) {
        CobolUtil.setEnv("COB_SYNC", value);
        CobolFile.cob_init_fileio();
        assertEquals(expected, CobolFile.cob_do_sync);
    }

    @ParameterizedTest
    @CsvSource({"0,0", "1,1", "' 2 ',2", "3,3", "4,1", "-1,1", "x,1", "'',1"})
    void initReadsTheVariableSequentialFormat(String value, int expected) {
        CobolFile.cob_varseq_format = -1;
        CobolUtil.setEnv("COB_VARSEQ_FORMAT", value);
        CobolFile.cob_init_fileio();
        assertEquals(expected, CobolFile.cob_varseq_format);
    }

    @Test
    void initReadsTheFilePathAndLineSequentialSettings() {
        CobolUtil.setEnv("COB_FILE_PATH", "/data");
        CobolUtil.setEnv("COB_LS_NULLS", "Y");
        CobolUtil.setEnv("COB_LS_FIXED", "1");
        CobolFile.cob_init_fileio();
        assertEquals("/data", CobolFile.cob_file_path);
        assertEquals("Y", CobolFile.cob_ls_nulls);
        assertEquals("1", CobolFile.cob_ls_fixed);
        CobolUtil.setEnv("COB_FILE_PATH", " /data");
        CobolFile.cob_init_fileio();
        assertNull(CobolFile.cob_file_path, "a value that starts with a space is ignored");
    }

    @ParameterizedTest
    @CsvSource({
        "10,End of file",
        "14,Key out of range",
        "21,Key order not ascending",
        "22,Record key already exists",
        "23,Record key does not exist",
        "30,Permanent file error",
        "35,File does not exist",
        "37,Permission denied",
        "41,File already open",
        "42,File not open",
        "43,READ must be executed first",
        "44,Record overflow",
        "46,Failed to read",
        "47,READ/START not allowed",
        "48,WRITE not allowed",
        "49,DELETE/REWRITE not allowed",
        "51,Record locked by another file connector",
        "52,A page overflow condition occurred",
        "57,LINAGE values invalid",
        "61,File sharing conflict",
        "91,Runtime library is not configured for this operation",
        "92,Unknown file error"
    })
    void theDefaultErrorHandlerPrintsTheStatus(int code, String message) {
        CobolFile file = new FileSpec(CobolFile.COB_ORG_SEQUENTIAL, "data.txt").build();
        file.saveStatus(code, null);
        assertEquals(
                String.format("libcobj: %s (STATUS = %02d) File : 'data.txt'%n", message, code),
                captureErr(CobolFile::defaultErrorHandle));
    }
}
