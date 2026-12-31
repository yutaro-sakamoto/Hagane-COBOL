package org.haganecobol.libcobj.file;

import static org.haganecobol.libcobj.file.IndexedTestFile.DUP;
import static org.haganecobol.libcobj.file.IndexedTestFile.PRIMARY;
import static org.haganecobol.libcobj.file.IndexedTestFile.UNIQUE;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotEquals;
import static org.junit.jupiter.api.Assertions.assertSame;

import java.nio.charset.StandardCharsets;
import java.nio.file.Path;
import java.util.Optional;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;

/** Navigation of the cursor that emulates sequential reads of an INDEXED file. */
class IndexedCursorTest {
    @TempDir Path tempDir;

    private IndexedTestFile file;

    @BeforeEach
    void setUp() {
        IndexedTestFile.enterRunUnit();
        Path path = tempDir.resolve("test.idx");
        IndexedTestFile.create(path, 3, "001CCx0001", "002BBy0002", "003AAx0003");
        file = new IndexedTestFile(path, IndexedTestFile.DYNAMIC, 3);
        assertEquals("00", file.open(CobolFile.COB_OPEN_INPUT));
    }

    @AfterEach
    void tearDown() {
        file.close();
        IndexedTestFile.leaveRunUnit();
    }

    private static byte[] bytes(String s) {
        return s.getBytes(StandardCharsets.US_ASCII);
    }

    private IndexedCursor cursor(int key, String value, int comparator) {
        return IndexedCursor.createCursor(
                        file.file.filei, bytes(value), key, key == DUP, comparator)
                .get();
    }

    private static String text(Optional<FetchResult> result) {
        return result.map(
                        r ->
                                new String(r.key, StandardCharsets.US_ASCII)
                                        + "/"
                                        + new String(r.value, StandardCharsets.US_ASCII)
                                        + "/"
                                        + r.dupNo)
                .orElse("none");
    }

    @ParameterizedTest
    @CsvSource({
        "AB, ABC, true",
        "AB, AB, true",
        "AB, AC, false",
        "ABC, AB, false",
        "'', AB, true",
    })
    void matchKeyHeadComparesTheHeadOfTheFetchedKey(String head, String key, boolean expected) {
        assertEquals(expected, IndexedCursor.matchKeyHead(bytes(head), bytes(key)));
    }

    @Test
    void nextWalksForwardUntilTheEnd() {
        IndexedCursor c = cursor(PRIMARY, "002", CobolFile.COB_GE);
        assertEquals("002/002BBy0002/0", text(c.next()));
        assertEquals("003/003AAx0003/0", text(c.next()));
        assertEquals("none", text(c.next()));
        assertEquals("none", text(c.next()));
    }

    @Test
    void prevWalksBackwardUntilTheBeginning() {
        IndexedCursor c = cursor(UNIQUE, "BB", CobolFile.COB_LE);
        assertEquals("BB/002BBy0002/0", text(c.prev()));
        assertEquals("AA/003AAx0003/0", text(c.prev()));
        assertEquals("none", text(c.prev()));
    }

    @Test
    void duplicatesAreWalkedInTheOrderOfTheDuplicateNumber() {
        IndexedCursor c = cursor(DUP, "x", CobolFile.COB_GE);
        assertEquals("x/001CCx0001/0", text(c.next()));
        assertEquals("x/003AAx0003/2", text(c.next()));
        assertEquals("y/002BBy0002/1", text(c.next()));
        assertEquals("x/003AAx0003/2", text(c.prev()));
        assertEquals("x/001CCx0001/0", text(c.prev()));
    }

    @Test
    void moveToFirstAndMoveToLastRepositionTheCursor() {
        IndexedCursor c = cursor(PRIMARY, "002", CobolFile.COB_GE);
        c.moveToLast();
        assertEquals("none", text(c.next()), "there is nothing after the end");
        assertEquals("003/003AAx0003/0", text(c.prev()));
        assertEquals("002/002BBy0002/0", text(c.prev()));
        c.moveToFirst();
        assertEquals("none", text(c.prev()), "there is nothing before the beginning");
        assertEquals("001/001CCx0001/0", text(c.next()));
    }

    @Test
    void readDispatchesTheDirection() {
        IndexedCursor c = cursor(PRIMARY, "001", CobolFile.COB_GE);
        assertEquals("001/001CCx0001/0", text(c.read(CursorReadOption.NEXT)));
        assertEquals("002/002BBy0002/0", text(c.read(CursorReadOption.NEXT)));
        assertEquals("001/001CCx0001/0", text(c.read(CursorReadOption.PREV)));
        assertFalse(c.read(CursorReadOption.FIRST).isPresent());
        assertFalse(c.read(CursorReadOption.LAST).isPresent());
    }

    @Test
    void theComparatorCanBeReplacedAndReloadKeepsTheCursor() {
        IndexedCursor c = cursor(PRIMARY, "002", CobolFile.COB_GE);
        c.setComparator(CobolFile.COB_LT);
        assertEquals(CobolFile.COB_LT, c.getComparator());
        assertSame(c, c.reloadCursor().get());
        assertEquals("001/001CCx0001/0", text(c.next()));
    }

    @ParameterizedTest
    @ValueSource(ints = {PRIMARY, UNIQUE, DUP})
    void aLostConnectionFindsNothing(int key) throws Exception {
        IndexedCursor c = cursor(key, key == PRIMARY ? "001" : key == UNIQUE ? "AA" : "x", 5);
        assertNotEquals("none", text(c.next()));
        file.file.filei.connection.close();
        assertEquals("none", text(c.forwardNextRecord()));
        assertEquals("none", text(c.backwardPrevRecord()));
        assertEquals("none", text(c.fetchFirstRecord()));
        assertEquals("none", text(c.fetchLastRecord()));
        assertEquals("none", text(c.fetchRecord()));
    }
}
