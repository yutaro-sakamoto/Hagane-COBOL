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

import java.nio.file.Files;
import java.nio.file.Paths;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;

/** The statements for ORGANIZATION LINE SEQUENTIAL, including the LINAGE clause. */
class CobolLineSequentialFileTest extends FileStatementTestBase {
    private static final int BEFORE = CobolFile.COB_WRITE_BEFORE;
    private static final int AFTER = CobolFile.COB_WRITE_AFTER;
    private static final int LINES = CobolFile.COB_WRITE_LINES;
    private static final int PAGE = CobolFile.COB_WRITE_PAGE;

    private FileSpec spec(String name) {
        return new FileSpec(CobolFile.COB_ORG_LINE_SEQUENTIAL, path(name));
    }

    /** The example of "LINE SEQUENTIAL write" in tests/run.src/extensions.at. */
    @Test
    void trailingSpacesAreNotWrittenAndLinesAreAdvanced() throws Exception {
        CobolFile file = spec("l").build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        assertEquals("00", write(file, "a", WRITE_LINE));
        assertEquals("00", write(file, "ab", AFTER | LINES | 1));
        assertEquals("00", write(file, "abc", BEFORE | LINES | 2));
        assertEquals("00", write(file, "abcd", WRITE_LINE));
        assertEquals("00", write(file, "", WRITE_LINE));
        close(file);
        assertEquals("a\n\nab\nabc\n\nabcd\n\n", content("l"));
    }

    @Test
    void advancingPageWritesAFormFeed() throws Exception {
        CobolFile file = spec("l").build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        write(file, "a", BEFORE | PAGE);
        write(file, "b", AFTER | PAGE);
        close(file);
        assertEquals("a\f\fb\n", content("l"));
    }

    @Test
    void linesArePaddedOrTruncatedToTheRecord() throws Exception {
        put("l", "a\nabcd\r\nabcdef\n\nxy");
        AbstractCobolField size = num(2, 0);
        CobolFile file = spec("l").varying(0, 4, size).build();
        open(file, CobolFile.COB_OPEN_INPUT);
        String[] records = {"a   ", "abcd", "abcd", "    ", "xy  "};
        int[] sizes = {1, 4, 4, 0, 2};
        for (int i = 0; i < records.length; i++) {
            assertEquals("00", readNext(file));
            assertEquals(records[i], get(file.record));
            assertEquals(sizes[i], size.getInt(), "size of record " + i);
        }
        assertEquals("10", readNext(file));
        close(file);
    }

    @Test
    void shiftJisTextIsKept() throws Exception {
        CobolFile file = spec("l").fixed(8).build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        write(file, "日本語", WRITE_LINE);
        close(file);
        assertEquals("日本語\n", new String(Files.readAllBytes(Paths.get(path("l"))), SJIS));
        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", readNext(file));
        assertEquals("日本語  ", get(file.record));
        close(file);
    }

    @Test
    void lsFixedKeepsTheTrailingSpaces() throws Exception {
        CobolFile.cob_ls_fixed = "Y";
        CobolFile file = spec("l").build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        write(file, "a", WRITE_LINE);
        close(file);
        assertEquals("a   \n", content("l"));
    }

    @Test
    void lsNullsEscapesControlCharacters() throws Exception {
        CobolFile.cob_ls_nulls = "Y";
        CobolFile file = spec("l").build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        write(file, "a\n\1b", WRITE_LINE);
        close(file);
        assertEquals("a\0\n\0\1b\n", content("l"));

        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", readNext(file));
        assertEquals("a\n\1b", get(file.record));
        assertEquals("10", readNext(file));
        close(file);
    }

    @Test
    void lsNullsRejectsAnEscapeWithoutACharacter() throws Exception {
        CobolFile.cob_ls_nulls = "Y";
        put("l", "a\0");
        CobolFile file = spec("l").build();
        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("30", readNext(file));
        close(file);
    }

    private CobolFile linageFile(int lines, Integer footing, Integer top, Integer bottom) {
        FileSpec spec = spec("page");
        spec.features = CobolFile.COB_SELECT_LINAGE;
        CobolFile file = spec.build();
        Linage linage = new Linage();
        linage.setLinage(num(3, lines));
        linage.setLinageCtr(num(3, 0));
        linage.setLatfoot(footing == null ? null : num(3, footing));
        linage.setLattop(top == null ? null : num(3, top));
        linage.setLatbot(bottom == null ? null : num(3, bottom));
        file.setLinorkeyptr(linage);
        return file;
    }

    private static int lineCounter(CobolFile file) {
        return file.getLinorkeyptr().getLinageCtr().getInt();
    }

    @Test
    void linageAddsTheMarginsAtThePageEnd() throws Exception {
        CobolFile file = linageFile(3, null, 2, 1);
        open(file, CobolFile.COB_OPEN_OUTPUT);
        assertEquals(1, lineCounter(file));
        write(file, "A", WRITE_LINE);
        assertEquals(2, lineCounter(file));
        write(file, "B", WRITE_LINE);
        write(file, "C", WRITE_LINE);
        assertEquals(1, lineCounter(file), "first line of the next page");
        write(file, "D", WRITE_LINE);
        close(file);
        assertEquals("\n\n" + "A\nB\nC\n" + "\n" + "\n\n" + "D\n", content("page"));
    }

    @Test
    void linageReportsEndOfPageFromTheFooting() throws Exception {
        CobolFile file = linageFile(4, 3, null, null);
        int opt = WRITE_LINE | CobolFile.COB_WRITE_EOP;
        open(file, CobolFile.COB_OPEN_OUTPUT);
        assertEquals("00", write(file, "A", opt));
        assertEquals("52", write(file, "B", opt), "LINAGE-COUNTER reached the footing area");
        assertEquals(0x0502, CobolRuntimeException.getExceptionCode());
        assertEquals("52", write(file, "C", opt));
        assertEquals("52", write(file, "D", opt), "page overflow");
        assertEquals("00", write(file, "E", opt));
        close(file);
        assertEquals("A\nB\nC\nD\nE\n", content("page"));
    }

    @Test
    void linageIgnoresTheFootingWithoutAnEndOfPagePhrase() throws Exception {
        CobolFile file = linageFile(2, 1, null, null);
        open(file, CobolFile.COB_OPEN_OUTPUT);
        assertEquals("00", write(file, "A", WRITE_LINE));
        assertEquals("00", write(file, "B", WRITE_LINE));
        close(file);
    }

    @Test
    void linageAdvancingSeveralLinesStaysOnThePageOrStartsTheNextOne() throws Exception {
        CobolFile file = linageFile(5, null, 1, 2);
        open(file, CobolFile.COB_OPEN_OUTPUT);
        write(file, "A", BEFORE | LINES | 3);
        assertEquals(4, lineCounter(file));
        write(file, "B", BEFORE | LINES | 3);
        assertEquals(1, lineCounter(file));
        write(file, "C", WRITE_LINE);
        close(file);
        // The first page: the top margin, 5 lines (A, 2 blanks, B, blank) and the bottom margin.
        assertEquals("\n" + "A\n\n\nB\n\n" + "\n\n" + "\n" + "C\n", content("page"));
    }

    @Test
    void linageAdvancingPageFillsTheRestOfThePage() throws Exception {
        CobolFile file = linageFile(4, null, 1, 2);
        open(file, CobolFile.COB_OPEN_OUTPUT);
        write(file, "A", WRITE_LINE);
        write(file, "B", BEFORE | PAGE);
        assertEquals(1, lineCounter(file));
        write(file, "C", WRITE_LINE);
        close(file);
        assertEquals("\n" + "A\nB\n\n\n" + "\n\n" + "\n" + "C\n", content("page"));
    }

    @ParameterizedTest
    @CsvSource({"0,,,", "3,0,,", "3,4,,", "3,,-1,", "3,,,-1"})
    void openRejectsInvalidLinageValues(int lines, Integer footing, Integer top, Integer bottom) {
        CobolFile file = linageFile(lines, footing, top, bottom);
        file.open(CobolFile.COB_OPEN_OUTPUT, 0, status);
        assertStatus("57", file);
        assertEquals(0, lineCounter(file));
        file.close(CobolFile.COB_CLOSE_NORMAL, status);
        assertStatus("42", file);
    }

    @ParameterizedTest
    @ValueSource(ints = {LINES | 5, PAGE})
    void writeRejectsLinageValuesThatBecameInvalid(int advancing) throws Exception {
        CobolFile file = linageFile(3, null, null, null);
        open(file, CobolFile.COB_OPEN_OUTPUT);
        file.getLinorkeyptr().getLinage().setInt(0);
        assertEquals("57", write(file, "A", BEFORE | advancing));
        assertEquals(0, lineCounter(file));
        assertEquals("57", write(file, "B", BEFORE | advancing), "no page to write on");
        assertEquals("57", write(file, "B", AFTER | advancing), "no page to write on");
        close(file);
    }
}
