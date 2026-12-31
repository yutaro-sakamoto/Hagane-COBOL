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

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.nio.ByteBuffer;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;
import java.util.Random;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.data.CobolFieldAttribute;
import org.haganecobol.libcobj.data.CobolFieldFactory;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;

/** SORT, MERGE, RELEASE and RETURN, and SORT of tables. */
class CobolFileSortTest extends FileStatementTestBase {
    private static final int ASC = CobolFileSort.COB_ASCENDING;
    private static final int DESC = CobolFileSort.COB_DESCENDING;

    private final CobolDataStorage sortReturn = new CobolDataStorage(4);

    private static CobolFile sortFile(int size) {
        return new FileSpec(CobolFile.COB_ORG_SORT, "sortwork").fixed(size).build();
    }

    private FileSpec seq(String name, int size) {
        return new FileSpec(CobolFile.COB_ORG_SEQUENTIAL, path(name)).fixed(size);
    }

    private FileSpec lineSeq(String name, int size) {
        return new FileSpec(CobolFile.COB_ORG_LINE_SEQUENTIAL, path(name)).fixed(size);
    }

    private int sortReturn() {
        return ByteBuffer.wrap(sortReturn.getByteArray(0, 4)).getInt();
    }

    private void release(CobolFile sort, String... records) {
        for (String s : records) {
            set(sort.record, s);
            CobolFileSort.performRelease(sort);
            assertStatus("00", sort);
        }
    }

    private List<String> returnAll(CobolFile sort) {
        List<String> result = new ArrayList<>();
        CobolFileSort.performReturn(sort);
        while ("00".equals(get(status))) {
            result.add(get(sort.record));
            CobolFileSort.performReturn(sort);
        }
        assertStatus("10", sort);
        return result;
    }

    /** SORT ON ASCENDING KEY (1:2) DESCENDING KEY (3:1), the latter numeric. */
    @Test
    void releasedRecordsAreReturnedInTheOrderOfTheKeys() {
        CobolFile sort = sortFile(4);
        sortReturn.set(99);
        CobolFileSort.sortInit(sort, 2, 0, sortReturn, status);
        assertEquals(0, sortReturn());
        CobolDataStorage data = sort.record.getDataStorage();
        CobolFileSort.sortInitKey(sort, ASC, part(data, 0, 2), 0);
        CobolFileSort.sortInitKey(sort, DESC, num(1, 0), 2);
        release(sort, "bb1a", "aa1b", "bb9c", "aa5d", "aa1a");
        assertEquals(Arrays.asList("aa5d", "aa1b", "aa1a", "bb9c", "bb1a"), returnAll(sort));
        CobolFileSort.sortClose(sort);
        assertStatus("00", sort);
        assertEquals(0, sortReturn());
    }

    @Test
    void numericKeysAreComparedByValue() {
        CobolFile sort = sortFile(3);
        CobolFileSort.sortInit(sort, 1, null, sortReturn, status);
        CobolFileSort.sortInitKey(sort, ASC, num(3, 0), 0);
        for (int n : new int[] {5, -10, 0, 120, -3}) {
            sort.record.getDataStorage().memcpy(num(3, n).getDataStorage(), 3);
            CobolFileSort.performRelease(sort);
        }
        List<Integer> values = new ArrayList<>();
        for (int i = 0; i < 5; i++) {
            CobolFileSort.performReturn(sort);
            AbstractCobolField value = num(3, 0);
            value.getDataStorage().memcpy(sort.record.getDataStorage(), 3);
            values.add(value.getInt());
        }
        assertEquals(Arrays.asList(-10, -3, 0, 5, 120), values);
        CobolFileSort.sortClose(sort);
    }

    @Test
    void alphanumericKeysAreComparedAsUnsignedBytes() {
        CobolFile sort = sortFile(2);
        CobolFileSort.sortInit(sort, 1, null, sortReturn, status);
        CobolFileSort.sortInitKey(sort, ASC, sort.record, 0);
        release(sort, "日", "zz", "あ", "  ");
        assertEquals(Arrays.asList("  ", "zz", "あ", "日"), returnAll(sort));
        CobolFileSort.sortClose(sort);
    }

    /** A collating sequence in which the ASCII letters and digits are in the reverse order. */
    private static CobolDataStorage reversed() {
        byte[] table = new byte[256];
        for (int i = 0; i < 128; i++) {
            table[i] = (byte) (127 - i);
        }
        for (int i = 128; i < 256; i++) {
            table[i] = (byte) i;
        }
        return new CobolDataStorage(table);
    }

    @ParameterizedTest
    @ValueSource(booleans = {true, false})
    void theCollatingSequenceIsGivenByTheStatementOrTheProgram(boolean statement) {
        CobolFile sort = sortFile(2);
        if (!statement) {
            module.collating_sequence = reversed();
        }
        CobolFileSort.sortInit(sort, 1, statement ? reversed() : null, sortReturn, status);
        CobolFileSort.sortInitKey(sort, ASC, sort.record, 0);
        release(sort, "ab", "ba", "aa");
        assertEquals(Arrays.asList("ba", "ab", "aa"), returnAll(sort));
        CobolFileSort.sortClose(sort);
    }

    @Test
    void usingAndGivingConvertTheRecordsBetweenTheFiles() throws Exception {
        put("in1", "ccXXbbXX");
        put("in2", "a\ndd\n");
        CobolFile sort = sortFile(3);
        CobolFileSort.sortInit(sort, 1, null, sortReturn, status);
        CobolFileSort.sortInitKey(sort, ASC, part(sort.record.getDataStorage(), 0, 2), 0);
        CobolFileSort.sortUsing(sort, seq("in1", 4).build());
        CobolFileSort.sortUsing(sort, lineSeq("in2", 2).build());
        CobolFileSort.sortGiving(
                sort,
                3,
                seq("out1", 4).build(),
                lineSeq("out2", 4).build(),
                seq("out3", 2).build());
        assertEquals("10", new String(sort.getFileStatus(), StandardCharsets.US_ASCII));
        CobolFileSort.sortClose(sort);

        assertEquals("a   " + "bbX " + "ccX " + "dd  ", content("out1"));
        assertEquals("a\nbbX\nccX\ndd\n", content("out2"));
        assertEquals("a bbccdd", content("out3"));
    }

    @Test
    void recordsWithEqualKeysKeepTheirOrder() throws Exception {
        put("in", "b1a1b2a2a3");
        CobolFile sort = sortFile(2);
        CobolFileSort.sortInit(sort, 1, null, sortReturn, status);
        CobolFileSort.sortInitKey(sort, DESC, part(sort.record.getDataStorage(), 0, 1), 0);
        CobolFileSort.sortUsing(sort, seq("in", 2).build());
        CobolFileSort.sortGiving(sort, 1, seq("out", 2).build());
        CobolFileSort.sortClose(sort);
        assertEquals("b1b2a1a2a3", content("out"));
    }

    @Test
    void aMissingInputFileGivesNoRecords() throws Exception {
        CobolFile sort = sortFile(2);
        CobolFileSort.sortInit(sort, 1, null, sortReturn, status);
        CobolFileSort.sortInitKey(sort, ASC, sort.record, 0);
        CobolFileSort.sortUsing(sort, seq("none", 2).build());
        CobolFileSort.sortGiving(sort, 1, seq("out", 2).build());
        CobolFileSort.sortClose(sort);
        assertEquals("", content("out"));
    }

    @Test
    void returnOutsideOfSortIsAPermanentError() {
        CobolFile sort = sortFile(2);
        CobolFileSort.performReturn(sort);
        assertEquals("30", new String(sort.getFileStatus(), StandardCharsets.US_ASCII));
        CobolFileSort.sortClose(sort);
        assertEquals("00", new String(sort.getFileStatus(), StandardCharsets.US_ASCII));
    }

    // SORT of tables

    /** Sorts the elements of the table on the whole element. */
    private static String sortTable(String table, int size, int flag, CobolDataStorage collating) {
        CobolDataStorage data = new CobolDataStorage(table.getBytes(SJIS));
        AbstractCobolField element = part(data, 0, size);
        CobolFileSort.sortTableInit(1, collating);
        CobolFileSort.sortTableInitKey(flag, element, 0);
        CobolFileSort.sortTable(element, table.getBytes(SJIS).length / size);
        return new String(data.getData(), SJIS);
    }

    @ParameterizedTest
    @ValueSource(
            strings = {
                "1", "12", "21", "123", "132", "213", "231", "312", "321", "5341762", "7654321",
                "1112221", "9191919", "3333333", "2345671", "7123456"
            })
    void aTableIsSortedInBothDirections(String table) {
        char[] chars = table.toCharArray();
        Arrays.sort(chars);
        String expected = new String(chars);
        assertEquals(expected, sortTable(table, 1, ASC, null));
        assertEquals(
                new StringBuilder(expected).reverse().toString(), sortTable(table, 1, DESC, null));
    }

    @Test
    void aLargeTableIsSortedLikeAReferenceSort() {
        Random random = new Random(20240401L);
        for (int size : new int[] {500, 200, 1000}) {
            List<String> elements = new ArrayList<>();
            for (int i = 0; i < size; i++) {
                elements.add(String.format("%03d", random.nextInt(300)));
            }
            String actual = sortTable(String.join("", elements), 3, DESC, null);
            elements.sort(Collections.reverseOrder());
            assertEquals(String.join("", elements), actual);
        }
    }

    @Test
    void aTableIsSortedOnSeveralKeysInAPartOfTheStorage() {
        // OCCURS 4 after a 2 byte item: PIC X, PIC 9 and PIC X
        CobolDataStorage data = new CobolDataStorage("##b1xa1ya2zb3w##".getBytes(SJIS));
        CobolFileSort.sortTableInit(2, 0);
        CobolFileSort.sortTableInitKey(ASC, part(data, 2, 1), 0);
        CobolFileSort.sortTableInitKey(DESC, num(1, 0), 1);
        CobolFileSort.sortTable(part(data, 2, 3), 4);
        assertEquals("##a2za1yb3wb1x##", new String(data.getData(), SJIS));
    }

    @Test
    void theCollatingSequenceIsUsedForTables() {
        assertEquals("cba", sortTable("bca", 1, ASC, reversed()));
        module.collating_sequence = reversed();
        assertEquals("cba", sortTable("bca", 1, ASC, null));
    }

    @Test
    void nationalKeysAreSorted() {
        CobolDataStorage data = new CobolDataStorage("うあい".getBytes(SJIS));
        AbstractCobolField element =
                CobolFieldFactory.makeCobolField(
                        2,
                        data,
                        new CobolFieldAttribute(
                                CobolFieldAttribute.COB_TYPE_NATIONAL, 0, 0, 0, null));
        CobolFileSort.sortTableInit(1, null);
        CobolFileSort.sortTableInitKey(ASC, element, 0);
        CobolFileSort.sortTable(element, 3);
        assertEquals("あいう", new String(data.getData(), SJIS));
    }

    @Test
    void theOrderOfSortedStringsMatchesTheByteOrder() {
        List<String> elements = Arrays.asList("ｱ", "z", "A", "0", " ", "ﾝ");
        List<String> expected = new ArrayList<>(elements);
        expected.sort(Comparator.comparingInt(s -> s.getBytes(SJIS)[0] & 0xff));
        assertEquals(String.join("", expected), sortTable(String.join("", elements), 1, ASC, null));
    }
}
