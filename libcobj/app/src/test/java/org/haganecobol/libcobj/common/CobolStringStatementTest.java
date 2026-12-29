/*
 * Copyright (C) 2021-2022 TOKYO SYSTEM HOUSE Co., Ltd.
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
package org.haganecobol.libcobj.common;

import static org.haganecobol.libcobj.common.RuntimeTestSupport.*;
import static org.junit.jupiter.api.Assertions.*;

import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.exceptions.CobolExceptionId;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;

/** The STRING and UNSTRING statements. */
class CobolStringStatementTest {

    private static final int EC_OVERFLOW_STRING = 0x0A02;
    private static final int EC_OVERFLOW_UNSTRING = 0x0A03;

    @BeforeEach
    void setUp() {
        CobolUtil.ensureInitialized();
        CobolRunUnit.resetThreadState();
        pushModule("prog");
    }

    @AfterEach
    void tearDown() {
        CobolRunUnit.resetThreadState();
    }

    private static int exceptionCode() {
        return CobolRuntimeException.getExceptionCode();
    }

    // STRING

    @Test
    void stringStopsAtTheDelimiter() {
        AbstractCobolField dst = alnum("..........");

        CobolString.stringInit(dst, 0);
        CobolString.stringDelimited(alnum("--"));
        CobolString.stringAppend(alnum("ab--cd"));
        CobolString.stringAppend(alnum("no-"));
        CobolString.stringDelimited(CobolConstant.space);
        CobolString.stringAppend(alnum("xy  z"));
        CobolString.stringDelimited(0);
        CobolString.stringAppend(alnum("p "));
        CobolString.stringFinish();

        // The rest of the receiving item is left unchanged.
        assertEquals("abno-xyp .", textOf(dst));
        assertEquals(0, exceptionCode());
    }

    @Test
    void stringOverflowKeepsWhatFits() {
        AbstractCobolField dst = alnum("....");
        AbstractCobolField ptr = unsigned(2, 2);

        CobolString.stringInit(dst, ptr);
        CobolString.stringDelimited(0);
        CobolString.stringAppend(alnum("abcdef"));
        CobolString.stringAppend(alnum("zz"));
        CobolString.stringFinish();

        assertEquals(".abc", textOf(dst));
        assertEquals(5, ptr.getInt());
        assertEquals(EC_OVERFLOW_STRING, exceptionCode());
    }

    @ParameterizedTest
    @ValueSource(ints = {0, 5})
    void stringWithPointerOutOfRangeTransfersNothing(int pointer) {
        AbstractCobolField dst = alnum("....");
        AbstractCobolField ptr = unsigned(pointer, 2);

        CobolString.stringInit(dst, ptr);
        CobolString.stringDelimited(0);
        CobolString.stringAppend(alnum("ab"));
        CobolString.stringFinish();

        assertEquals("....", textOf(dst));
        assertEquals(pointer, ptr.getInt());
        assertEquals(EC_OVERFLOW_STRING, exceptionCode());
    }

    @Test
    void stringIntoNationalCountsCharacters() {
        AbstractCobolField dst = national("・・・・・・");
        AbstractCobolField ptr = unsigned(2, 2);

        CobolString.stringInit(dst, ptr);
        CobolString.stringDelimited(CobolConstant.space);
        CobolString.stringAppend(national("あ　い"));
        CobolString.stringDelimited(CobolConstant.zero);
        CobolString.stringAppend(national("う０い"));
        CobolString.stringDelimited(CobolConstant.quote);
        CobolString.stringAppend(national("え”い"));
        CobolString.stringFinish();

        assertEquals("・あうえ・・", textOf(dst));
        assertEquals(5, ptr.getInt());
    }

    @Test
    void stringRequiresAReceivingItem() {
        assertThrows(IllegalArgumentException.class, () -> CobolString.stringInit(0, 0));
        assertThrows(
                IllegalArgumentException.class, () -> CobolString.stringInit(0, unsigned(1, 1)));
    }

    // UNSTRING

    @Test
    void unstringSplitsAtDelimitersAndReportsThem() {
        AbstractCobolField ptr = unsigned(1, 2);
        AbstractCobolField[] dst = {alnum("####"), alnum("####"), alnum("####")};
        AbstractCobolField[] dlm = {alnum("##"), alnum("##"), alnum("##")};
        AbstractCobolField[] cnt = {unsigned(9, 2), unsigned(9, 2), unsigned(9, 2)};
        AbstractCobolField tally = unsigned(5, 2);

        CobolString.unstringInit(alnum("ab,cdefg;;h"), ptr, 2);
        CobolString.unstringDelimited(alnum(","), false);
        CobolString.unstringDelimited(alnum(";;"), false);
        for (int i = 0; i < 3; i++) {
            CobolString.unstringInto(dst[i], dlm[i], cnt[i]);
        }
        assertDoesNotThrow(() -> CobolString.unstringTallying(tally));
        CobolString.unstringFinish();

        assertEquals("ab  ", textOf(dst[0]));
        assertEquals(", ", textOf(dlm[0]));
        assertEquals(2, cnt[0].getInt());
        assertEquals("cdef", textOf(dst[1]), "truncated to the receiving item");
        assertEquals(";;", textOf(dlm[1]));
        assertEquals(5, cnt[1].getInt());
        assertEquals("h   ", textOf(dst[2]));
        assertEquals("  ", textOf(dlm[2]), "the end of the item is not a delimiter");
        assertEquals(1, cnt[2].getInt());
        assertEquals(8, tally.getInt());
        assertEquals(12, ptr.getInt());
        assertEquals(0, exceptionCode());
    }

    @Test
    void consecutiveDelimitersMakeAnEmptyItemUnlessAllIsSpecified() {
        AbstractCobolField first = alnum("##");
        AbstractCobolField second = alnum("##");

        CobolString.unstringInit(alnum("a,,,b"), 0, 1);
        CobolString.unstringDelimited(alnum(","), true);
        CobolString.unstringInto(first, 0, 0);
        CobolString.unstringInto(second, 0, 0);
        CobolString.unstringFinish();
        assertEquals("a b ", textOf(first) + textOf(second));
        assertEquals(0, exceptionCode());

        AbstractCobolField count = unsigned(9, 1);
        CobolString.unstringInit(alnum("a,,,b"), 0, 1);
        CobolString.unstringDelimited(alnum(","), false);
        CobolString.unstringInto(first, 0, 0);
        CobolString.unstringInto(second, 0, count);
        CobolString.unstringFinish();
        assertEquals("a   ", textOf(first) + textOf(second));
        assertEquals(0, count.getInt());
        assertEquals(EC_OVERFLOW_UNSTRING, exceptionCode(), "characters are left");
    }

    @Test
    @SuppressWarnings("deprecation")
    void allDelimiterAtTheEndOfTheItem() {
        AbstractCobolField first = alnum("##");
        AbstractCobolField second = alnum("##");
        AbstractCobolField tally = unsigned(0, 1);

        CobolString.unstringInit(alnum("a--------"), 0, 1);
        CobolString.unstringDelimited(alnum("---"), 1);
        CobolString.unstringInto(first, 0, 0);
        CobolString.unstringInto(second, 0, 0);
        assertDoesNotThrow(() -> CobolString.unstringTallying(tally));

        assertEquals("a --", textOf(first) + textOf(second));
        assertEquals(2, tally.getInt());
    }

    @Test
    void unstringWithoutDelimitersFillsTheReceivingItems() {
        AbstractCobolField first = alnum("##");
        AbstractCobolField second = unsigned(0, 3);
        AbstractCobolField third = alnum("####");
        AbstractCobolField untouched = alnum("##");
        AbstractCobolField count = unsigned(0, 1);

        CobolString.unstringInit(alnum("ab123cd"), 0, 0);
        CobolString.unstringInto(first, 0, 0);
        CobolString.unstringInto(second, 0, 0);
        CobolString.unstringInto(third, 0, count);
        CobolString.unstringInto(untouched, 0, 0);
        CobolString.unstringFinish();

        assertEquals("ab", textOf(first));
        assertEquals(123, second.getInt());
        assertEquals("cd  ", textOf(third));
        assertEquals(2, count.getInt());
        assertEquals("##", textOf(untouched), "the sending item is exhausted");
    }

    @Test
    void numericDelimiterItemBecomesZeroAtTheEnd() {
        AbstractCobolField delimiter = unsigned(7, 1);

        CobolString.unstringInit(alnum("abc"), 0, 1);
        CobolString.unstringDelimited(alnum(","), false);
        CobolString.unstringInto(alnum("###"), delimiter, 0);

        assertEquals("0", textOf(delimiter));
    }

    @Test
    void unstringStartsAtThePointer() {
        AbstractCobolField ptr = unsigned(4, 2);
        AbstractCobolField dst = alnum("##");

        CobolString.unstringInit(alnum("ab,cd,ef"), ptr, 1);
        CobolString.unstringDelimited(alnum(","), false);
        CobolString.unstringInto(dst, 0, 0);
        CobolString.unstringFinish();

        assertEquals("cd", textOf(dst));
        assertEquals(7, ptr.getInt());
        assertEquals(EC_OVERFLOW_UNSTRING, exceptionCode());
    }

    @Test
    void unstringWithPointerBeyondTheItemTransfersNothing() {
        AbstractCobolField ptr = unsigned(5, 2);
        AbstractCobolField dst = alnum("##");

        CobolString.unstringInit(alnum("ab,c"), ptr, 1);
        CobolString.unstringDelimited(alnum(","), false);
        CobolString.unstringInto(dst, 0, 0);
        CobolString.unstringFinish();

        assertEquals("##", textOf(dst));
        assertEquals(5, ptr.getInt());
        assertEquals(EC_OVERFLOW_UNSTRING, exceptionCode());
    }

    @Test
    void unstringNationalCountsCharacters() {
        AbstractCobolField ptr = unsigned(1, 2);
        AbstractCobolField[] dst = {national("・・"), national("・・"), national("・・"), national("・・")};
        AbstractCobolField[] cnt = {unsigned(0, 1), unsigned(0, 1), unsigned(0, 1), unsigned(0, 1)};

        CobolString.unstringInit(national("あ　いう０え”お"), ptr, 4);
        CobolString.unstringDelimited(CobolConstant.space, false);
        CobolString.unstringDelimited(CobolConstant.zero, false);
        CobolString.unstringDelimited(CobolConstant.quote, false);
        for (int i = 0; i < 4; i++) {
            CobolString.unstringInto(dst[i], 0, cnt[i]);
        }
        CobolString.unstringFinish();

        assertEquals("あ　", textOf(dst[0]));
        assertEquals("いう", textOf(dst[1]));
        assertEquals("え　", textOf(dst[2]));
        assertEquals("お　", textOf(dst[3]));
        assertEquals("1211", textOf(cnt[0]) + textOf(cnt[1]) + textOf(cnt[2]) + textOf(cnt[3]));
        assertEquals(9, ptr.getInt());
    }

    @ParameterizedTest
    @ValueSource(ints = {3, 9, 12})
    void unstringAcceptsManyDelimiters(int delimiters) {
        // The table of delimiters grows from one statement to the next.
        for (int n = 1; n <= delimiters; n += delimiters - 1) {
            AbstractCobolField dst = alnum("#");
            CobolString.unstringInit(alnum("x" + (char) ('A' + n - 1) + "y"), 0, n);
            for (int i = 0; i < n; i++) {
                CobolString.unstringDelimited(alnum("" + (char) ('A' + i)), false);
            }
            CobolString.unstringInto(dst, 0, 0);
            CobolString.unstringInto(dst, 0, 0);
            CobolString.unstringFinish();
            assertEquals("y", textOf(dst));
            assertEquals(0, exceptionCode());
        }
    }

    @Test
    void unstringOfASubordinateItemStaysInsideTheItem() {
        // The sending item is characters 4-5 of a larger record.
        AbstractCobolField src = alnum("ab,cd,ef");
        src.setDataStorage(new CobolDataStorage(sjis("ab,cd,ef"), 3));
        src.setSize(2);
        AbstractCobolField dst = alnum("####");

        CobolString.unstringInit(src, 0, 1);
        CobolString.unstringDelimited(alnum(","), false);
        CobolString.unstringInto(dst, 0, 0);
        CobolString.unstringFinish();

        assertEquals("cd  ", textOf(dst));
    }

    @Test
    void unstringRequiresASendingItem() {
        assertThrows(IllegalArgumentException.class, () -> CobolString.unstringInit(0, 0, 1));
        assertThrows(
                IllegalArgumentException.class,
                () -> CobolString.unstringInit(0, unsigned(1, 1), 1));
    }

    @Test
    void anEarlierExceptionIsClearedByBothStatements() {
        CobolRuntimeException.setException(CobolExceptionId.COB_EC_SIZE_ZERO_DIVIDE);
        CobolString.stringInit(alnum(".."), 0);
        assertEquals(0, exceptionCode());

        CobolRuntimeException.setException(CobolExceptionId.COB_EC_SIZE_ZERO_DIVIDE);
        CobolString.unstringInit(alnum(".."), 0, 1);
        assertEquals(0, exceptionCode());
    }
}
