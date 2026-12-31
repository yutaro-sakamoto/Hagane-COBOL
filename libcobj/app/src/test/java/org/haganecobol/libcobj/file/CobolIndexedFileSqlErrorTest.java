package org.haganecobol.libcobj.file;

import static org.haganecobol.libcobj.file.IndexedTestFile.DYNAMIC;
import static org.haganecobol.libcobj.file.IndexedTestFile.PRIMARY;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.io.ByteArrayOutputStream;
import java.io.PrintStream;
import java.nio.file.Path;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;
import org.sqlite.SQLiteErrorCode;

/** The FILE STATUS and the stored records when an SQL operation fails in I-O mode. */
class CobolIndexedFileSqlErrorTest {
    private static final String SELECT_ALL =
            "select group_concat(v) from (select cast(value as text) v from table0 order by key)";

    @TempDir Path tempDir;

    private Path path;
    private IndexedTestFile file;
    private IndexedSqlFaults faults;
    private PrintStream originalErr;
    private ByteArrayOutputStream err;

    @BeforeEach
    void setUp() {
        originalErr = System.err;
        err = new ByteArrayOutputStream();
        IndexedTestFile.enterRunUnit();
        path = tempDir.resolve("test.idx");
        IndexedTestFile.create(path, 3, "001AAx0001", "002BBx0002");
        file = new IndexedTestFile(path, DYNAMIC, CobolFile.COB_LOCK_AUTOMATIC, false, 3);
        assertEquals("00", file.open(CobolFile.COB_OPEN_I_O));
        faults = IndexedSqlFaults.install(file.file);
        System.setErr(new PrintStream(err, true));
    }

    @AfterEach
    void tearDown() {
        System.setErr(originalErr);
        faults.clear();
        file.close();
        IndexedTestFile.leaveRunUnit();
    }

    private void assertUnchangedAndUsable() throws Exception {
        faults.clear();
        assertEquals("001AAx0001,002BBx0002", IndexedTestFile.query(path, SELECT_ALL));
        assertEquals("00", file.read(PRIMARY, "002"));
        assertEquals("002BBx0002", file.record());
    }

    @ParameterizedTest
    @CsvSource({
        "insert into table0, SQLITE_FULL, 34",
        "insert into table0, SQLITE_BUSY, 51",
        "insert into table1, SQLITE_CONSTRAINT, 22",
        // an extended error code, whose lower 8 bits are SQLITE_CONSTRAINT
        "insert into table2, SQLITE_CONSTRAINT_UNIQUE, 22",
        "insert into table2, SQLITE_IOERR, 30",
        "commit, SQLITE_IOERR, 30",
    })
    void write(String operation, SQLiteErrorCode code, String expected) throws Exception {
        faults.fail(operation, code);
        assertEquals(expected, file.write("003CCx0003"));
        if ("commit".equals(operation)) {
            file.file.filei.connection.rollback();
        }
        assertUnchangedAndUsable();
    }

    @ParameterizedTest
    @ValueSource(
            strings = {
                "select exists",
                "update table0 set locked_by = ?",
                "delete from table0",
                "select dupNo",
                "delete from table1",
                "insert into table0",
                "insert into table2",
            })
    void rewriteIsUndone(String operation) throws Exception {
        faults.fail(operation, SQLiteErrorCode.SQLITE_IOERR);
        assertEquals("30", file.rewrite("002CCy9999"));
        assertEquals(
                IndexedTestFile.EC_I_O_PERMANENT_ERROR, CobolRuntimeException.getExceptionCode());
        assertUnchangedAndUsable();
    }

    @ParameterizedTest
    @ValueSource(
            strings = {
                "select exists",
                "update table0 set locked_by = ?",
                "delete from table0",
                "select dupNo",
                "delete from table2",
            })
    void deleteIsUndone(String operation) throws Exception {
        faults.fail(operation, SQLiteErrorCode.SQLITE_IOERR);
        assertEquals("30", file.delete("001"));
        assertUnchangedAndUsable();
    }

    @ParameterizedTest
    @ValueSource(strings = {"select exists", "update table0 set locked_by = ?", "commit"})
    void readReportsAFailureToLockTheRecord(String operation) throws Exception {
        faults.fail(operation, SQLiteErrorCode.SQLITE_IOERR);
        assertEquals("30", file.read(PRIMARY, "001"));
        faults.clear();
        assertEquals("00", file.start(CobolFile.COB_EQ, file.key(PRIMARY, "001")));
        faults.fail(operation, SQLiteErrorCode.SQLITE_IOERR);
        assertEquals("30", file.next());
        assertUnchangedAndUsable();
    }

    @Test
    void readReportsAFailureToCommitWithoutLocking() throws Exception {
        faults.fail("commit", SQLiteErrorCode.SQLITE_IOERR);
        assertEquals("30", file.read(PRIMARY, "001", CobolFile.COB_READ_NO_LOCK));
        assertEquals("30", file.sequentialRead(CobolFile.COB_READ_NO_LOCK));
        assertUnchangedAndUsable();
    }

    @Test
    void everyStatementReportsALostConnection() throws Exception {
        file.file.filei.connection.close();
        assertEquals("30", file.read(PRIMARY, "001"));
        assertEquals("30", file.next());
        assertEquals("30", file.start(CobolFile.COB_EQ, file.key(PRIMARY, "001")));
        assertEquals("30", file.write("003CCx0003"));
        assertEquals("30", file.rewrite("001CCx0003"));
        assertEquals("30", file.delete("001"));
        assertFalse(file.file.deleteAllRecords());
        assertEquals("30", file.close());
        assertEquals("001AAx0001,002BBx0002", IndexedTestFile.query(path, SELECT_ALL));
    }

    @Test
    void unlockAndCommitAndRollbackIgnoreALostConnection() throws Exception {
        file.file.filei.connection.close();
        file.file.unlock(null);
        assertEquals("00", file.status());
        CobolFile.commit();
        CobolFile.rollback();
        assertEquals("", err.toString());
    }

    @Test
    void failuresWithoutAFileStatusAreReportedToStandardError() {
        faults.fail("commit", SQLiteErrorCode.SQLITE_IOERR);
        file.file.commitJdbcTransaction();
        assertTrue(err.toString().startsWith("Failed to commit a transaction"));
        err.reset();
        file.file.unlock_();
        assertTrue(err.toString().startsWith("Failed to unlock records of an INDEXED file"));
        err.reset();
        file.file.commit_();
        assertTrue(err.toString().startsWith("Failed to commit a transaction"));
    }
}
