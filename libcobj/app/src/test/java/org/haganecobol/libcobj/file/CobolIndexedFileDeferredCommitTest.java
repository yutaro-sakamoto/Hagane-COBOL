package org.haganecobol.libcobj.file;

import static org.haganecobol.libcobj.file.IndexedTestFile.DYNAMIC;
import static org.haganecobol.libcobj.file.IndexedTestFile.SEQUENTIAL;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.lang.reflect.Field;
import java.nio.file.Path;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;
import org.sqlite.SQLiteErrorCode;

/** WRITE to a file opened for OUTPUT, whose commits are deferred. */
class CobolIndexedFileDeferredCommitTest {
    @TempDir Path tempDir;

    private Path path;

    @BeforeEach
    void setUp() {
        IndexedTestFile.enterRunUnit();
        path = tempDir.resolve("test.idx");
    }

    @AfterEach
    void tearDown() {
        IndexedTestFile.leaveRunUnit();
    }

    private IndexedTestFile openOutput(int accessMode, int keyCount) {
        IndexedTestFile f = new IndexedTestFile(path, accessMode, keyCount);
        assertEquals("00", f.open(CobolFile.COB_OPEN_OUTPUT));
        return f;
    }

    /** The keys that another connection sees, i.e. the committed ones. */
    private String committedKeys() throws Exception {
        return IndexedTestFile.query(
                path,
                "select ifnull(group_concat(k), '') from"
                        + " (select cast(key as text) k from table0 order by key)");
    }

    /** Sets what COB_FILE_IDX_COMMIT_INTERVAL would set. It is read only once per process. */
    private static void setCommitInterval(IndexedTestFile f, int interval) throws Exception {
        set(f, "outputCommitIntervalIsInf", false);
        set(f, "outputCommitInterval", interval);
    }

    private static void set(IndexedTestFile f, String name, Object value) throws Exception {
        Field field = CobolIndexedFile.class.getDeclaredField(name);
        field.setAccessible(true);
        field.set(f.file, value);
    }

    @ParameterizedTest
    @ValueSource(ints = {1, 3})
    void closeCommitsTheWrites(int keyCount) throws Exception {
        IndexedTestFile f = openOutput(SEQUENTIAL, keyCount);
        assertEquals("00", f.write("001AAx"));
        assertEquals("00", f.write("002BBx"));
        assertEquals("", committedKeys());
        assertEquals("00", f.close());
        assertEquals("001,002", committedKeys());
    }

    @ParameterizedTest
    @CsvSource({
        // the order of the keys is checked before duplicates in sequential access
        "1, 001CCx, 21",
        "1, 002CCx, 22",
        "1, 003AAx, 22",
        "2, 001CCx, 22",
        "2, 003AAx, 22",
        "2, 000CCx, 00",
    })
    void aRejectedWriteDoesNotAffectTheOthers(int accessMode, String record, String expected)
            throws Exception {
        IndexedTestFile f = openOutput(accessMode, 3);
        assertEquals("00", f.write("001AAx"));
        assertEquals("00", f.write("002BBx"));
        assertEquals(expected, f.write(record));
        assertEquals("00", f.write("004DDx"));
        assertEquals("00", f.close());
        assertEquals("00".equals(expected) ? "000,001,002,004" : "001,002,004", committedKeys());
        assertEquals(
                IndexedTestFile.query(path, "select count(*) from table0"),
                IndexedTestFile.query(path, "select count(*) from table2"));
    }

    @Test
    void duplicatesAreReadInTheOrderOfTheWrites() {
        IndexedTestFile f = openOutput(DYNAMIC, 3);
        f.write("003AAx");
        f.write("001BBx");
        f.write("002CCx");
        f.close();
        assertEquals("00", f.open(CobolFile.COB_OPEN_INPUT));
        f.start(CobolFile.COB_EQ, f.key(IndexedTestFile.DUP, "x"));
        assertEquals("003", f.next().substring(0, 3));
        assertEquals("001", f.next().substring(0, 3));
        assertEquals("002", f.next().substring(0, 3));
        f.close();
    }

    @ParameterizedTest
    @ValueSource(ints = {1, 3})
    void theCommitIntervalCountsSuccessfulWrites(int keyCount) throws Exception {
        IndexedTestFile f = openOutput(SEQUENTIAL, keyCount);
        setCommitInterval(f, 2);
        f.write("001AAx");
        assertEquals("22", f.write("001AAx"));
        assertEquals("", committedKeys());
        f.write("002BBx");
        assertEquals("001,002", committedKeys());
        f.write("003CCx");
        assertEquals("001,002", committedKeys());
        assertEquals("00", f.close());
        assertEquals("001,002,003", committedKeys());
    }

    @Test
    void commitStatementMakesTheWritesPermanentAndRollbackStatementDiscardsTheRest()
            throws Exception {
        IndexedTestFile f = openOutput(SEQUENTIAL, 3);
        f.write("001AAx");
        CobolFile.commit();
        assertEquals("001", committedKeys());
        f.write("002BBx");
        f.write("005EEx");
        CobolFile.rollback();
        assertEquals("00", f.write("002CCx"), "the key can be written again after ROLLBACK");
        assertEquals("00", f.close());
        assertEquals("001,002", committedKeys());
        assertEquals(
                "AA,CC",
                IndexedTestFile.query(
                        path,
                        "select group_concat(k) from"
                                + " (select cast(key as text) k from table1 order by key)"));
    }

    @ParameterizedTest
    @CsvSource({"SQLITE_FULL, 34", "SQLITE_BUSY, 51", "SQLITE_LOCKED, 51", "SQLITE_IOERR, 30"})
    void aFailedIntervalCommitIsReportedByWriteAndRetriedByClose(
            SQLiteErrorCode code, String expected) throws Exception {
        IndexedTestFile f = openOutput(SEQUENTIAL, 1);
        setCommitInterval(f, 1);
        IndexedSqlFaults faults = IndexedSqlFaults.install(f.file);
        faults.failOnce("commit", code);
        assertEquals(expected, f.write("001"));
        assertEquals("", committedKeys());
        assertEquals("00", f.close());
        assertEquals("001", committedKeys());
    }

    @ParameterizedTest
    @CsvSource({
        "1, insert into table0, SQLITE_FULL, 34",
        "3, insert into table0, SQLITE_IOERR, 30",
        "3, insert into table2, SQLITE_FULL, 34",
    })
    void closeReportsThatWritesMayBeLostAfterAnSqlError(
            int keyCount, String operation, SQLiteErrorCode code, String expected) {
        IndexedTestFile f = openOutput(SEQUENTIAL, keyCount);
        IndexedSqlFaults faults = IndexedSqlFaults.install(f.file);
        assertEquals("00", f.write("001AAx"));
        faults.failOnce(operation, code);
        assertEquals(expected, f.write("002BBx"));
        assertEquals("30", f.close());
    }

    @Test
    void aConstraintViolationIsADuplicateKeyAndDoesNotLoseWrites() throws Exception {
        IndexedTestFile f = openOutput(SEQUENTIAL, 3);
        IndexedSqlFaults faults = IndexedSqlFaults.install(f.file);
        assertEquals("00", f.write("001AAx"));
        faults.failOnce("insert into table1", SQLiteErrorCode.SQLITE_CONSTRAINT);
        assertEquals("22", f.write("002BBx"));
        assertEquals("00", f.close());
        assertEquals("001", committedKeys());
    }

    @Test
    void aFailureToReleaseTheSavepointDiscardsTheBufferedWrites() throws Exception {
        IndexedTestFile f = openOutput(SEQUENTIAL, 3);
        IndexedSqlFaults faults = IndexedSqlFaults.install(f.file);
        assertEquals("00", f.write("001AAx"));
        faults.failOnce("releaseSavepoint", SQLiteErrorCode.SQLITE_IOERR);
        assertEquals("30", f.write("002BBx"));
        assertEquals("30", f.close());
        assertEquals("", committedKeys());
    }

    @Test
    void aFailureToCreateTheSavepointKeepsTheBufferedWrites() throws Exception {
        IndexedTestFile f = openOutput(SEQUENTIAL, 3);
        IndexedSqlFaults faults = IndexedSqlFaults.install(f.file);
        assertEquals("00", f.write("001AAx"));
        faults.failOnce("setSavepoint", SQLiteErrorCode.SQLITE_IOERR);
        assertEquals("30", f.write("002BBx"));
        assertEquals("00", f.close());
        assertEquals("001", committedKeys());
    }

    @Test
    void rollbackStatementClearsTheReportOfLostWrites() throws Exception {
        IndexedTestFile f = openOutput(SEQUENTIAL, 1);
        IndexedSqlFaults faults = IndexedSqlFaults.install(f.file);
        assertEquals("00", f.write("001"));
        faults.failOnce("insert into table0", SQLiteErrorCode.SQLITE_FULL);
        assertEquals("34", f.write("002"));
        CobolFile.rollback();
        assertEquals("00", f.write("001"));
        assertEquals("00", f.close());
        assertEquals("001", committedKeys());
    }

    @Test
    void aFailedCloseCanBeRetried() throws Exception {
        IndexedTestFile f = openOutput(SEQUENTIAL, 1);
        IndexedSqlFaults faults = IndexedSqlFaults.install(f.file);
        assertEquals("00", f.write("001"));
        faults.failOnce("commit", SQLiteErrorCode.SQLITE_IOERR);
        assertEquals("30", f.close());
        assertEquals("00", f.write("002"), "the file is still open");
        assertEquals("00", f.close());
        assertEquals("001,002", committedKeys());
    }
}
