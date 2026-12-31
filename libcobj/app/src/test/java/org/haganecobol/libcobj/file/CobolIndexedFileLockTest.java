package org.haganecobol.libcobj.file;

import static org.haganecobol.libcobj.file.IndexedTestFile.DYNAMIC;
import static org.haganecobol.libcobj.file.IndexedTestFile.PRIMARY;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNull;

import java.nio.file.Path;
import java.util.concurrent.Callable;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;

/** File locks and record locks between two run units (threads) that share an INDEXED file. */
class CobolIndexedFileLockTest {
    private static final int AUTOMATIC = CobolFile.COB_LOCK_AUTOMATIC;
    private static final int MANUAL = CobolFile.COB_LOCK_MANUAL;
    private static final int NO_LOCK = CobolFile.COB_READ_NO_LOCK;
    private static final int LOCK = CobolFile.COB_READ_LOCK;

    @TempDir Path tempDir;

    private Path path;
    private ExecutorService otherRunUnit;

    @BeforeEach
    void setUp() throws Exception {
        IndexedTestFile.enterRunUnit();
        otherRunUnit = Executors.newSingleThreadExecutor();
        other(
                () -> {
                    IndexedTestFile.enterRunUnit();
                    return null;
                });
        path = tempDir.resolve("test.idx");
        IndexedTestFile.create(path, 1, "001A", "002B", "003C");
    }

    @AfterEach
    void tearDown() {
        otherRunUnit.shutdownNow();
        IndexedTestFile.leaveRunUnit();
    }

    /** Runs an action as the other run unit. */
    private <T> T other(Callable<T> action) throws Exception {
        return otherRunUnit.submit(action).get(30, TimeUnit.SECONDS);
    }

    private IndexedTestFile newFile(int lockMode) {
        return new IndexedTestFile(path, DYNAMIC, lockMode, false, 1);
    }

    private IndexedTestFile openForUpdate(int lockMode) {
        IndexedTestFile f = newFile(lockMode);
        assertEquals("00", f.open(CobolFile.COB_OPEN_I_O));
        return f;
    }

    private String lockedKey() throws Exception {
        return IndexedTestFile.query(
                path,
                "select group_concat(cast(key as text)) from table0 where locked_by is not null");
    }

    @ParameterizedTest
    @CsvSource({
        // OPEN OUTPUT is exclusive, all other modes share the file
        "1, 1, 00",
        "1, 3, 00",
        "3, 1, 00",
        "3, 3, 00",
        "3, 4, 00",
        "1, 2, 61",
        "3, 2, 61",
        "4, 2, 61",
        "2, 1, 61",
        "2, 2, 61",
        "2, 3, 61",
        "2, 4, 61",
    })
    void openOfAFileOpenedByAnotherRunUnit(int firstMode, int secondMode, String expected)
            throws Exception {
        // ACCESS MODE IS SEQUENTIAL because EXTEND requires it
        IndexedTestFile mine = new IndexedTestFile(path, IndexedTestFile.SEQUENTIAL, 1);
        IndexedTestFile theirs = new IndexedTestFile(path, IndexedTestFile.SEQUENTIAL, 1);
        assertEquals("00", mine.open(firstMode));
        assertEquals(expected, other(() -> theirs.open(secondMode)));
        assertEquals("00", mine.close());
        if ("61".equals(expected)) {
            assertEquals("00", other(() -> theirs.open(secondMode)), "after CLOSE");
        }
        assertEquals("00", other(theirs::close));
    }

    @Test
    void readWithAutomaticLockLocksOnlyTheRecordReadLast() throws Exception {
        IndexedTestFile mine = openForUpdate(AUTOMATIC);
        IndexedTestFile theirs = newFile(AUTOMATIC);
        assertEquals("00", other(() -> theirs.open(CobolFile.COB_OPEN_I_O)));

        assertEquals("00", mine.read(PRIMARY, "001"));
        assertEquals("001", lockedKey());
        assertEquals("51", other(() -> theirs.read(PRIMARY, "001")));
        assertEquals(
                IndexedTestFile.EC_I_O_RECORD_OPERATION,
                other(CobolRuntimeException::getExceptionCode));
        assertEquals("00", other(() -> theirs.read(PRIMARY, "001", NO_LOCK)));

        assertEquals("00", mine.read(PRIMARY, "002"));
        assertEquals("002", lockedKey());
        assertEquals("00", other(() -> theirs.read(PRIMARY, "003")));
        assertEquals("002,003", lockedKey());

        assertEquals("00", mine.close());
        assertEquals("003", lockedKey(), "CLOSE releases only the locks of its run unit");
        assertEquals("00", other(theirs::close));
        assertNull(lockedKey());
    }

    @ParameterizedTest
    @CsvSource({
        // lock mode, READ options, whether the record is locked
        "2, 0, false",
        "2, 16, true",
        "2, 32, false",
        "4, 0, true",
        "4, 32, false",
    })
    void whetherReadLocksDependsOnTheLockModeAndTheLockPhrase(
            int lockMode, int readOpts, boolean locked) throws Exception {
        IndexedTestFile f = openForUpdate(lockMode);
        assertEquals("00", f.read(PRIMARY, "002", readOpts));
        assertEquals(locked ? "002" : null, lockedKey());
        f.close();
    }

    @Test
    void readOfAFileOpenedForInputNeverLocks() throws Exception {
        IndexedTestFile f = newFile(AUTOMATIC);
        assertEquals("00", f.open(CobolFile.COB_OPEN_INPUT));
        assertEquals("00", f.read(PRIMARY, "002", LOCK));
        assertNull(lockedKey());
        f.close();
    }

    @Test
    void readNextAfterStartLocksTheRecord() throws Exception {
        IndexedTestFile mine = openForUpdate(AUTOMATIC);
        assertEquals("00", mine.start(CobolFile.COB_EQ, mine.key(PRIMARY, "002")));
        assertEquals("002B", mine.next().substring(0, 4));
        assertEquals("002", lockedKey());

        IndexedTestFile theirs = newFile(AUTOMATIC);
        assertEquals("00", other(() -> theirs.open(CobolFile.COB_OPEN_I_O)));
        other(() -> theirs.start(CobolFile.COB_EQ, theirs.key(PRIMARY, "002")));
        assertEquals("51", other(theirs::next));
        other(theirs::close);
        mine.close();
    }

    @ParameterizedTest
    @CsvSource({"999, 23", "003, 51"})
    void anUnsuccessfulReadReleasesThePreviousLock(String key, String expected) throws Exception {
        IndexedTestFile theirs = newFile(AUTOMATIC);
        other(() -> theirs.open(CobolFile.COB_OPEN_I_O));
        other(() -> theirs.read(PRIMARY, "003"));

        IndexedTestFile mine = openForUpdate(AUTOMATIC);
        assertEquals("00", mine.read(PRIMARY, "001"));
        assertEquals("001,003", lockedKey());
        assertEquals(expected, mine.read(PRIMARY, key));
        assertEquals("003", lockedKey());
        mine.close();
        other(theirs::close);
    }

    @Test
    void rewriteAndDeleteOfARecordLockedByAnotherRunUnitFail() throws Exception {
        IndexedTestFile theirs = newFile(MANUAL);
        other(() -> theirs.open(CobolFile.COB_OPEN_I_O));
        other(() -> theirs.read(PRIMARY, "002", LOCK));

        IndexedTestFile mine = openForUpdate(MANUAL);
        assertEquals("51", mine.rewrite("002Z"));
        assertEquals("51", mine.delete("002"));
        assertEquals("00", mine.rewrite("001Z"));
        assertEquals("00", other(() -> theirs.rewrite("002Y")), "the owner can update it");
        assertNull(lockedKey(), "REWRITE releases the lock");
        assertEquals("00", mine.rewrite("002Z"));
        assertEquals("00", mine.delete("002"));
        mine.close();
        other(theirs::close);
        assertEquals("2", IndexedTestFile.query(path, "select count(*) from table0"));
    }

    @ParameterizedTest
    @CsvSource({"unlock", "commit", "rollback", "write", "delete"})
    void statementsThatReleaseTheRecordLock(String statement) throws Exception {
        IndexedTestFile f = openForUpdate(AUTOMATIC);
        assertEquals("00", f.read(PRIMARY, "002"));
        assertEquals("002", lockedKey());
        switch (statement) {
            case "unlock":
                f.file.unlock(null);
                break;
            case "commit":
                CobolFile.commit();
                break;
            case "rollback":
                CobolFile.rollback();
                break;
            case "write":
                // released even if WRITE fails
                assertEquals("22", f.write("001"));
                break;
            default:
                assertEquals("00", f.delete("003"));
                break;
        }
        assertNull(lockedKey());
        f.close();
    }
}
