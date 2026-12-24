package org.haganecobol.libcobj.file;

import static org.haganecobol.libcobj.file.IndexedTestFile.DUP;
import static org.haganecobol.libcobj.file.IndexedTestFile.DYNAMIC;
import static org.haganecobol.libcobj.file.IndexedTestFile.PRIMARY;
import static org.haganecobol.libcobj.file.IndexedTestFile.SEQUENTIAL;
import static org.haganecobol.libcobj.file.IndexedTestFile.UNIQUE;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;

/** READ, START, WRITE, REWRITE and DELETE of an INDEXED file. */
class CobolIndexedFileAccessTest {
    private static final String R1 = "001DDx0001";
    private static final String R2 = "002CCx0002";
    private static final String R3 = "003BBy0003";
    private static final String R4 = "004AAx0004";

    @TempDir Path tempDir;

    private Path path;

    @BeforeEach
    void setUp() {
        IndexedTestFile.enterRunUnit();
        path = tempDir.resolve("test.idx");
        IndexedTestFile.create(path, 3, R1, R2, R3, R4);
    }

    @AfterEach
    void tearDown() {
        IndexedTestFile.leaveRunUnit();
    }

    private IndexedTestFile open(int accessMode, int openMode) {
        IndexedTestFile f = new IndexedTestFile(path, accessMode, 3);
        assertEquals("00", f.open(openMode));
        return f;
    }

    private static List<String> readAll(IndexedTestFile f, boolean forward) {
        List<String> result = new ArrayList<>();
        for (int i = 0; i < 100; ++i) {
            String record = forward ? f.next() : f.previous();
            if (record.length() == 2) {
                assertEquals("10", record);
                return result;
            }
            result.add(record);
        }
        throw new IllegalStateException("no AT END condition");
    }

    private List<String> contents() {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        List<String> result = readAll(f, true);
        assertEquals("00", f.close());
        return result;
    }

    @ParameterizedTest
    @ValueSource(ints = {SEQUENTIAL, DYNAMIC})
    void readNextReturnsTheRecordsInPrimaryKeyOrder(int accessMode) {
        IndexedTestFile f = open(accessMode, CobolFile.COB_OPEN_INPUT);
        assertEquals(Arrays.asList(R1, R2, R3, R4), readAll(f, true));
        assertEquals(IndexedTestFile.EC_I_O_AT_END, CobolRuntimeException.getExceptionCode());
        assertEquals("46", f.next(), "READ NEXT after AT END");
        assertEquals("00", f.close());
    }

    @Test
    void readPreviousGoesBackFromTheEndAndReadNextRestartsFromTheBeginning() {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        readAll(f, true);
        assertEquals(Arrays.asList(R4, R3, R2, R1), readAll(f, false));
        assertEquals("46", f.previous());
        assertEquals(Arrays.asList(R1, R2, R3, R4), readAll(f, true));
        f.close();
    }

    @Test
    void theDirectionOfSequentialReadsCanChangeInTheMiddle() {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        assertEquals(R1, f.next());
        assertEquals(R2, f.next());
        assertEquals(R3, f.next());
        assertEquals(R2, f.previous());
        assertEquals(R3, f.next());
        f.close();
    }

    @ParameterizedTest
    @CsvSource({
        "0, 003, 003BBy0003",
        "1, CC, 002CCx0002",
        // the record that was written first
        "2, x, 001DDx0001",
    })
    void readByEachKey(int key, String value, String expected) {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", f.read(key, value));
        assertEquals(expected, f.record());
        f.close();
    }

    @ParameterizedTest
    @CsvSource({"0, 999", "0, 000", "1, ZZ", "1, A0", "2, z"})
    void readWithAnUnknownKeyIsAnInvalidKeyCondition(int key, String value) {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        assertEquals("23", f.read(key, value));
        assertEquals(IndexedTestFile.EC_I_O_INVALID_KEY, CobolRuntimeException.getExceptionCode());
        f.close();
    }

    @Test
    void readNextContinuesFromARandomReadAlongTheSameKey() {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", f.read(UNIQUE, "BB"));
        assertEquals(R2, f.next());
        assertEquals(R1, f.next());
        assertEquals("10", f.next());
        f.close();
    }

    @ParameterizedTest
    @CsvSource({
        // cond, key, value, READ NEXT, READ NEXT again
        "1, 0, 002, 002CCx0002, 003BBy0003", // =
        "5, 0, 002, 002CCx0002, 003BBy0003", // >=
        "4, 0, 002, 003BBy0003, 004AAx0004", // >
        "2, 0, 003, 002CCx0002, 003BBy0003", // <
        "3, 0, 003, 003BBy0003, 004AAx0004", // <=
        "1, 1, BB, 003BBy0003, 002CCx0002",
        "5, 1, AB, 003BBy0003, 002CCx0002",
        "4, 1, BB, 002CCx0002, 001DDx0001",
        "2, 1, BB, 004AAx0004, 003BBy0003",
        "3, 1, BB, 003BBy0003, 002CCx0002",
        "1, 2, x, 001DDx0001, 002CCx0002",
        "5, 2, a, 001DDx0001, 002CCx0002",
        "4, 2, x, 003BBy0003, 10",
        "2, 2, y, 004AAx0004, 003BBy0003",
    })
    void startPositionsTheFollowingReadNext(
            int cond, int key, String value, String first, String second) {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", f.start(cond, f.key(key, value)));
        assertEquals(first, f.next());
        assertEquals(second, f.next());
        f.close();
    }

    @ParameterizedTest
    @CsvSource({
        "3, 0, 003, 003BBy0003, 002CCx0002",
        "2, 1, CC, 003BBy0003, 004AAx0004",
        // duplicates are read back in the reverse order of the writes
        "3, 2, x, 004AAx0004, 002CCx0002",
    })
    void startPositionsTheFollowingReadPrevious(
            int cond, int key, String value, String first, String second) {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", f.start(cond, f.key(key, value)));
        assertEquals(first, f.previous());
        assertEquals(second, f.previous());
        f.close();
    }

    @ParameterizedTest
    @CsvSource({
        "1, 0, 999",
        "5, 0, 999",
        "4, 0, 004",
        "2, 0, 001",
        "3, 0, 000",
        "4, 1, DD",
        "4, 2, y",
        "2, 2, x",
        // NOT = is not a condition of START
        "6, 0, 001",
    })
    void startWithoutAMatchingRecordIsAnInvalidKeyCondition(int cond, int key, String value) {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        assertEquals("23", f.start(cond, f.key(key, value)));
        f.close();
    }

    @Test
    void startWithAPartialKeyComparesOnlyTheHeadOfTheKey() {
        IndexedTestFile.create(path, 3, "101AAx0001", "102BBx0002", "201CCx0003");
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", f.start(CobolFile.COB_EQ, f.keyHead(PRIMARY, "10")));
        assertEquals("101AAx0001", f.next());
        assertEquals("00", f.start(CobolFile.COB_GT, f.keyHead(PRIMARY, "10")));
        assertEquals("201CCx0003", f.next());
        assertEquals("00", f.start(CobolFile.COB_LT, f.keyHead(PRIMARY, "20")));
        assertEquals("102BBx0002", f.next());
        assertEquals("23", f.start(CobolFile.COB_EQ, f.keyHead(PRIMARY, "11")));
        assertEquals("23", f.start(CobolFile.COB_GT, f.keyHead(PRIMARY, "20")));
        f.close();
    }

    @Test
    void readsOfAnEmptyFileFindNothing() {
        IndexedTestFile.create(path, 3);
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_INPUT);
        assertEquals("10", f.next());
        assertEquals("10", f.previous());
        assertEquals("23", f.start(CobolFile.COB_GE, f.key(PRIMARY, "000")));
        assertEquals("23", f.read(UNIQUE, "AA"));
        f.close();
    }

    @Test
    void writeInsertsARecordThatEveryKeyFinds() {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_I_O);
        assertEquals("00", f.write("000EEy0005"));
        assertEquals("00", f.read(PRIMARY, "000"));
        assertEquals("000EEy0005", f.record());
        assertEquals("00", f.read(UNIQUE, "EE"));
        assertEquals("000EEy0005", f.record());
        assertEquals("00", f.start(CobolFile.COB_EQ, f.key(DUP, "y")));
        assertEquals(Arrays.asList(R3, "000EEy0005"), readAll(f, true));
        f.close();
        assertEquals(Arrays.asList("000EEy0005", R1, R2, R3, R4), contents());
    }

    @ParameterizedTest
    @ValueSource(strings = {"002ZZz9999", "009BBz9999"})
    void writeWithAnExistingPrimaryOrUniqueKeyIsRejected(String record) {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_I_O);
        assertEquals("22", f.write(record));
        assertEquals(IndexedTestFile.EC_I_O_INVALID_KEY, CobolRuntimeException.getExceptionCode());
        f.close();
        assertEquals(Arrays.asList(R1, R2, R3, R4), contents());
    }

    @ParameterizedTest
    @CsvSource({"0040, 00", "003Z, 21", "004Z, 22", "005Z, 00"})
    void extendInSequentialAccessRequiresAscendingKeys(String head, String expected)
            throws Exception {
        IndexedTestFile.create(path, 1, "001");
        IndexedTestFile f = new IndexedTestFile(path, SEQUENTIAL, 1);
        assertEquals("00", f.open(CobolFile.COB_OPEN_EXTEND));
        if ("0040".equals(head)) {
            assertEquals(expected, f.write("004"));
        } else {
            assertEquals("00", f.write("004"));
            assertEquals(expected, f.write(head));
        }
        f.close();
        assertEquals(
                "005Z".equals(head) ? "3" : "2",
                IndexedTestFile.query(path, "select count(*) from table0"));
    }

    @Test
    void rewriteReplacesTheRecordAndItsAlternateKeys() {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_I_O);
        assertEquals("00", f.rewrite("002ZZy9999"));
        assertEquals("23", f.read(UNIQUE, "CC"));
        assertEquals("00", f.read(UNIQUE, "ZZ"));
        assertEquals("002ZZy9999", f.record());
        assertEquals("00", f.start(CobolFile.COB_EQ, f.key(DUP, "x")));
        assertEquals(R1, f.next());
        assertEquals(R4, f.next());
        f.close();
        assertEquals(Arrays.asList(R1, "002ZZy9999", R3, R4), contents());
    }

    @Test
    void rewriteKeepsThePositionAmongTheDuplicatesOfTheKeyOfReference() {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_I_O);
        assertEquals("00", f.start(CobolFile.COB_EQ, f.key(DUP, "x")));
        assertEquals(R1, f.next());
        assertEquals(R2, f.next());
        assertEquals("00", f.rewrite("002CCx9999"));
        assertEquals(R4, f.next(), "the sequential read continues after the rewritten record");
        assertEquals("00", f.start(CobolFile.COB_EQ, f.key(DUP, "x")));
        assertEquals(Arrays.asList(R1, "002CCx9999", R4, R3), readAll(f, true));
        f.close();
    }

    @Test
    void rewriteToTheUniqueKeyOfAnotherRecordIsRejectedAndUndone() {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_I_O);
        assertEquals("22", f.rewrite("002AAy9999"));
        assertEquals("00", f.read(UNIQUE, "CC"));
        assertEquals(R2, f.record());
        f.close();
        assertEquals(Arrays.asList(R1, R2, R3, R4), contents());
    }

    @Test
    void rewriteAndDeleteOfAMissingRecordAreInvalidKeyConditions() {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_I_O);
        assertEquals("23", f.rewrite("999ZZz9999"));
        assertEquals("23", f.delete("999"));
        f.close();
        assertEquals(Arrays.asList(R1, R2, R3, R4), contents());
    }

    @Test
    void deleteRemovesTheRecordFromEveryKey() throws Exception {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_I_O);
        assertEquals("00", f.delete("002"));
        assertEquals("23", f.read(PRIMARY, "002"));
        assertEquals("23", f.read(UNIQUE, "CC"));
        assertEquals("00", f.start(CobolFile.COB_EQ, f.key(DUP, "x")));
        assertEquals(Arrays.asList(R1, R4, R3), readAll(f, true));
        assertEquals("23", f.delete("002"));
        f.close();
        for (String table : new String[] {"table0", "table1", "table2"}) {
            assertEquals("3", IndexedTestFile.query(path, "select count(*) from " + table));
        }
    }

    @Test
    void sequentialAccessRewritesAndDeletesTheRecordReadLast() {
        IndexedTestFile f = open(SEQUENTIAL, CobolFile.COB_OPEN_I_O);
        assertEquals("43", f.rewrite(R1), "REWRITE without READ");
        assertEquals("43", f.delete(), "DELETE without READ");
        assertEquals(R1, f.next());
        assertEquals("00", f.rewrite("001DDx9999"));
        assertEquals(R2, f.next());
        assertEquals("21", f.rewrite("003CCx9999"), "REWRITE must not change the primary key");
        f.close();
        assertEquals(Arrays.asList("001DDx9999", R2, R3, R4), contents());

        IndexedTestFile g = open(SEQUENTIAL, CobolFile.COB_OPEN_I_O);
        assertEquals("001DDx9999", g.next());
        assertEquals(R2, g.next());
        assertEquals("00", g.delete());
        assertEquals(R3, g.next());
        g.close();
        assertEquals(Arrays.asList("001DDx9999", R3, R4), contents());
    }

    @Test
    void deleteAllRecordsEmptiesEveryTable() throws Exception {
        IndexedTestFile f = open(DYNAMIC, CobolFile.COB_OPEN_I_O);
        assertTrue(f.file.deleteAllRecords());
        for (String table : new String[] {"table0", "table1", "table2"}) {
            assertEquals("0", IndexedTestFile.query(path, "select count(*) from " + table));
        }
        assertEquals("10", f.next());
        f.close();
    }

    @Test
    void commitOnModificationOffDefersTheCommitOfWrites() throws Exception {
        String count = "select count(*) from table0";
        IndexedTestFile f = open(SEQUENTIAL, CobolFile.COB_OPEN_EXTEND);
        f.file.setCommitOnModification(false);
        assertTrue(f.file.deleteAllRecords());
        assertEquals("00", f.write(R1));
        assertEquals("4", IndexedTestFile.query(path, count));
        f.file.commitJdbcTransaction();
        assertEquals("1", IndexedTestFile.query(path, count));
        f.close();
    }

    @ParameterizedTest
    @CsvSource({"0, table0, cursor0", "12, table12, cursor12"})
    void namesOfTheTablesAndCursors(int index, String table, String cursor) {
        assertEquals(table, CobolIndexedFile.getTableName(index));
        assertEquals(cursor, CobolIndexedFile.getCursorName(index));
    }
}
