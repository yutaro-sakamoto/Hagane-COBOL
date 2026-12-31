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

import java.util.Arrays;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolFieldAttribute;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;

/** Intrinsic functions that handle character strings. */
class CobolIntrinsicStringTest {

    private static final int BOTH = 0;
    private static final int LEADING = 1;
    private static final int TRAILING = 2;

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

    @Test
    void lengthCountsBytes() {
        assertEquals(5, CobolIntrinsic.funcLength(alnum("ab", 5)).getInt());
        assertEquals(4, CobolIntrinsic.funcLength(national("あい")).getInt());
    }

    @Test
    void upperCaseConvertsOnlyLetters() {
        AbstractCobolField src = alnum("abC-1z ");

        assertEquals("ABC-1Z ", textOf(CobolIntrinsic.funcUpperCase(0, 0, src)));
        assertEquals("abC-1z ", textOf(src), "the argument must not be modified");
    }

    @Test
    void lowerCaseConvertsOnlyLetters() {
        assertEquals("abc-1z ", textOf(CobolIntrinsic.funcLowerCase(0, 0, alnum("ABc-1Z "))));
    }

    @Test
    void reverseIncludesTrailingSpaces() {
        assertEquals("  cba", textOf(CobolIntrinsic.funcReverse(0, 0, alnum("abc", 5))));
    }

    @ParameterizedTest(name = "({0}:{1}) = {2}")
    @CsvSource({
        "1, 3, ABC",
        "3, 2, CD",
        "4, 0, DEF", // the length is omitted
        "6, 1, F",
        "5, 9, EF"
    })
    void referenceModificationSelectsPartOfTheResult(int offset, int length, String expected) {
        AbstractCobolField upper = CobolIntrinsic.funcUpperCase(offset, length, alnum("abcdef"));
        assertEquals(expected, textOf(upper));
        AbstractCobolField concatenated =
                CobolIntrinsic.funcConcatenate(offset, length, 2, alnum("ABC"), alnum("DEF"));
        assertEquals(expected, textOf(concatenated));
        AbstractCobolField reversed = CobolIntrinsic.funcReverse(offset, length, alnum("FEDCBA"));
        assertEquals(expected, textOf(reversed));
        AbstractCobolField lower = CobolIntrinsic.funcLowerCase(offset, length, alnum("ABCDEF"));
        assertEquals(expected.toLowerCase(java.util.Locale.ROOT), textOf(lower));
        AbstractCobolField trimmed =
                CobolIntrinsic.funcTrim(offset, length, alnum(" ABCDEF "), BOTH);
        assertEquals(expected, textOf(trimmed));
        AbstractCobolField compiled =
                CobolIntrinsic.funcWhenCompiled(offset, length, alnum("ABCDEF"));
        assertEquals(expected, textOf(compiled));
    }

    @Test
    void whenCompiledReturnsTheGivenTimestamp() {
        AbstractCobolField stamp = alnum("2026081512345600+0900");
        assertEquals("2026081512345600+0900", textOf(CobolIntrinsic.funcWhenCompiled(0, 0, stamp)));
    }

    @ParameterizedTest
    @CsvSource({"1, 0", "108, 107", "256, 255", "0, 0", "257, 0", "-5, 0"})
    void charReturnsTheCharacterAtTheOrdinalPosition(String ordinal, int expectedByte) {
        AbstractCobolField result = CobolIntrinsic.funcChar(num(ordinal));

        assertEquals(1, result.getSize());
        assertEquals((byte) expectedByte, bytesOf(result)[0]);
    }

    @ParameterizedTest
    @CsvSource({"k, 108", "A, 66", "0, 49"})
    void ordReturnsTheOrdinalPosition(String character, int expected) {
        assertEquals(expected, CobolIntrinsic.funcOrd(alnum(character)).getInt());
    }

    @Test
    void ordOfLowValueIsOne() {
        AbstractCobolField low =
                field(CobolFieldAttribute.COB_TYPE_ALPHANUMERIC, new byte[] {0, 'x'});
        assertEquals(1, CobolIntrinsic.funcOrd(low).getInt());
    }

    @Test
    void concatenateJoinsAllArgumentsIncludingSpaces() {
        AbstractCobolField result =
                CobolIntrinsic.funcConcatenate(
                        0, 0, 4, alnum("ab", 3), alnum("c"), national("あ"), unsigned(7, 2));

        assertEquals("ab cあ07", textOf(result));
        assertEquals(8, result.getSize());
    }

    @Test
    void trimRemovesSpacesOnTheRequestedSide() {
        assertEquals("a b", textOf(CobolIntrinsic.funcTrim(0, 0, alnum("  a b "), BOTH)));
        assertEquals("a b ", textOf(CobolIntrinsic.funcTrim(0, 0, alnum("  a b "), LEADING)));
        assertEquals("  a b", textOf(CobolIntrinsic.funcTrim(0, 0, alnum("  a b "), TRAILING)));
        assertEquals("ab", textOf(CobolIntrinsic.funcTrim(0, 0, alnum("ab"), BOTH)));
    }

    @Test
    void trimOfSpacesIsOneSpace() {
        assertEquals(" ", textOf(CobolIntrinsic.funcTrim(0, 0, alnum("    "), BOTH)));
    }

    @ParameterizedTest
    @CsvSource({"'123456789012', 12", "' 123456789012', 13", "'', 0"})
    void storedCharLengthIgnoresTrailingSpaces(String value, int expected) {
        assertEquals(expected, CobolIntrinsic.funcStoredCharLength(alnum(value, 24)).getInt());
    }

    @Test
    void substituteReplacesEveryOccurrence() {
        assertEquals(
                "zz1114446665defxxzz",
                textOf(substitute(0, 0, "abc111444555defxxabc", "abc", "zz", "55", "666")));
    }

    @Test
    void substituteDoesNotRescanReplacedText() {
        assertEquals("ba", textOf(substitute(0, 0, "ab", "a", "b", "b", "a")));
    }

    @Test
    void substitutePrefersThePairWrittenFirst() {
        assertEquals(
                "66611444555defxxzz",
                textOf(substitute(0, 0, "abc111444555defxxabc", "abc1", "666", "abc", "zz")));
    }

    @Test
    void substituteWithReferenceModification() {
        assertEquals(
                "z11144466",
                textOf(substitute(2, 9, "abc111444555defxxabc", "abc", "zz", "55", "666")));
    }

    @Test
    void substituteLeavesPartialMatchAtTheEnd() {
        assertEquals("xab", textOf(substitute(0, 0, "xab", "abc", "zz")));
    }

    @Test
    void substituteDistinguishesCaseButSubstituteCaseDoesNot() {
        assertEquals("ABCzz", textOf(substitute(0, 0, "ABCabc", "abc", "zz")));
        assertEquals("zzzz", textOf(substituteCase(0, 0, "ABCabc", "abc", "zz")));
        assertEquals("zzzz", textOf(substituteCase(0, 0, "ABCabc", "ABC", "zz")));
    }

    @Test
    void substituteCaseWithReferenceModification() {
        assertEquals(
                "z11144466",
                textOf(substituteCase(2, 9, "ABC111444555defxxabc", "abc", "zz", "55", "666")));
        assertEquals("xab", textOf(substituteCase(0, 0, "xab", "ABC", "zz")));
    }

    private static AbstractCobolField[] fields(String src, String... pairs) {
        AbstractCobolField[] fields = new AbstractCobolField[pairs.length + 1];
        fields[0] = alnum(src);
        for (int i = 0; i < pairs.length; i++) {
            fields[i + 1] = alnum(pairs[i]);
        }
        return fields;
    }

    private static AbstractCobolField substitute(
            int offset, int length, String src, String... pairs) {
        return CobolIntrinsic.funcSubstitute(offset, length, pairs.length + 1, fields(src, pairs));
    }

    private static AbstractCobolField substituteCase(
            int offset, int length, String src, String... pairs) {
        return CobolIntrinsic.funcSubstituteCase(
                offset, length, pairs.length + 1, fields(src, pairs));
    }

    @ParameterizedTest
    @ValueSource(strings = {"AB1", "ＡＢ１"})
    void nationalConvertsToFullWidth(String value) {
        AbstractCobolField result = CobolIntrinsic.funcNational(alnum(value));

        assertEquals("ＡＢ１", textOf(result));
        assertTrue(result.getAttribute().isTypeNational());
        assertEquals(6, result.getSize());
    }

    @Test
    void resultIsNotOverwrittenByTheNextCall() {
        AbstractCobolField first = CobolIntrinsic.funcUpperCase(0, 0, alnum("ab"));
        AbstractCobolField second = CobolIntrinsic.funcUpperCase(0, 0, alnum("cd"));

        assertEquals(Arrays.asList("AB", "CD"), Arrays.asList(textOf(first), textOf(second)));
    }
}
