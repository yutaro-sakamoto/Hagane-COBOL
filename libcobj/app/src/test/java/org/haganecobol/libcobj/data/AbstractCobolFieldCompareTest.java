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
package org.haganecobol.libcobj.data;

import static org.haganecobol.libcobj.data.TextFieldFixtures.*;
import static org.junit.jupiter.api.Assertions.*;

import java.util.stream.Stream;
import org.haganecobol.libcobj.common.CobolConstant;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.MethodSource;

/** Tests of the comparison between fields of each category. */
class AbstractCobolFieldCompareTest {

    @BeforeEach
    void useModule() {
        TextFieldFixtures.useModule(0, null);
    }

    @AfterEach
    void resetModule() {
        TextFieldFixtures.resetModule();
    }

    static Stream<Arguments> comparisons() {
        int separate = SIGN | SEPARATE;
        AbstractCobolField space = CobolConstant.space;
        AbstractCobolField zero = CobolConstant.zero;
        AbstractCobolField quote = CobolConstant.quote;
        return Stream.of(
                Arguments.of("X = X", alnum("ABC"), alnum("ABC"), 0),
                Arguments.of("shorter X is padded with spaces", alnum("ABC"), alnum("ABC  "), 0),
                Arguments.of("X < X", alnum("ABC"), alnum("ABD"), -1),
                Arguments.of("X < longer X", alnum("AB"), alnum("ABC"), -1),
                Arguments.of("bytes are unsigned", alnum("ｱ"), alnum("A"), 1),
                Arguments.of("group = X", group("ABC"), alnum("ABC "), 0),
                Arguments.of("group = numeric", group("123"), display("123", 0, 0), 0),
                Arguments.of("numeric = numeric", display("012", 0, 0), display("120", 1, 0), 0),
                Arguments.of("numeric < numeric", display("12s", 0, SIGN), binary(4, 0, 1), -1),
                Arguments.of("X = SPACE", alnum("   "), space, 0),
                Arguments.of("X > SPACE", alnum("  A"), space, 1),
                Arguments.of("X = ZERO", alnum("000"), zero, 0),
                Arguments.of("X < HIGH-VALUE", alnum("ｱA"), CobolConstant.high, -1),
                Arguments.of("X > LOW-VALUE", alnum("A"), CobolConstant.low, 1),
                Arguments.of("numeric = ZERO", display("000", 2, 0), zero, 0),
                Arguments.of("numeric < ZERO", display("00q", 2, SIGN), zero, -1),
                Arguments.of("9(3) = ALL '1'", display("111", 0, 0), all("1"), 0),
                Arguments.of("X = ALL", alnum("ABAB"), all("AB"), 0),
                Arguments.of("X = ALL with a remainder", alnum("ABABA"), all("AB"), 0),
                Arguments.of("X > ALL", alnum("ABAC"), all("AB"), 1),
                Arguments.of("X > ALL in the remainder", alnum("ABABB"), all("AB"), 1),
                Arguments.of("X shorter than ALL", alnum("AB"), all("ABC"), 0),
                Arguments.of("ALL = ALL", all("AB"), all("ABABA"), 0),
                Arguments.of("ALL < ALL", all("AB"), all("ABAC"), -1),
                Arguments.of("N = N", national("日本"), national("日本"), 0),
                Arguments.of("N < N", national("あい"), national("あう"), -1),
                Arguments.of("N = SPACE", national("　　"), space, 0),
                Arguments.of("N = ZERO", national("００"), zero, 0),
                Arguments.of("N = QUOTE", national("””"), quote, 0),
                Arguments.of("N > SPACE", national("　あ"), space, 1),
                Arguments.of("N = national ALL", national("日本日"), nationalAll("日本"), 0),
                Arguments.of("N > national ALL", national("日本本"), nationalAll("日本"), 1),
                Arguments.of("9(3) = X", display("123", 0, 0), alnum("123"), 0),
                Arguments.of("9(3) < X", display("123", 0, 0), alnum("124"), -1),
                Arguments.of("sign is ignored", display("12s", 0, SIGN), alnum("123"), 0),
                Arguments.of("separate sign", display("123-", 0, separate), alnum("123"), 0),
                Arguments.of(
                        "leading sign", display("+123", 0, separate | LEADING), alnum("124"), -1),
                Arguments.of("packed = X", packed(3, 0, SIGN, 0x12, 0x3C), alnum("123"), 0),
                Arguments.of("binary = X", binary(4, 0, 123), alnum("0123"), 0),
                Arguments.of("binary > X", binary(4, 0, 124), alnum("0123"), 1));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("comparisons")
    void comparisonIsAntisymmetricAndKeepsTheData(
            String name, AbstractCobolField left, AbstractCobolField right, int expected) {
        byte[] leftData = raw(left);
        byte[] rightData = raw(right);
        assertEquals(expected, Integer.signum(left.compareTo(right)));
        assertEquals(-expected, Integer.signum(right.compareTo(left)));
        assertArrayEquals(leftData, raw(left));
        assertArrayEquals(rightData, raw(right));
    }

    @Test
    void shorterNationalIsPaddedWithSpaces() {
        AbstractCobolField shorter = national("猫");
        assertEquals(0, shorter.compareTo(national("猫　　")));
        assertEquals(0, national("猫　　").compareTo(shorter));
        // the items initialized through a group have single-byte spaces
        assertEquals(0, shorter.compareTo(national("猫    ")));
        assertNotEquals(0, national("猫　犬").compareTo(shorter));
        assertNotEquals(0, national("猫  A ").compareTo(shorter));
    }

    @Test
    void collatingSequenceOfTheModuleIsUsed() {
        // 'A' and '1' are swapped
        byte[] sequence = new byte[256];
        for (int i = 0; i < sequence.length; ++i) {
            sequence[i] = (byte) i;
        }
        sequence['A'] = '1';
        sequence['1'] = 'A';
        TextFieldFixtures.useModule(0, new CobolDataStorage(sequence));
        assertTrue(alnum("A").compareTo(alnum("1")) < 0);
        assertTrue(alnum("AA").compareTo(all("11")) < 0);
        assertTrue(alnum("AA").compareTo(CobolConstant.zero) > 0);
        assertTrue(alnum("AA").compareTo(all("1")) < 0);
        assertEquals(0, alnum("11").compareTo(all("1")));
    }

    @ParameterizedTest
    @CsvSource({"122,1", "123,0", "124,-1", "-123,1"})
    void numbersAreComparedWithIntegers(int n, int expected) {
        for (AbstractCobolField f :
                new AbstractCobolField[] {
                    display("12300", 2, 0), binary(4, 0, 123), packed(3, 0, SIGN, 0x12, 0x3C)
                }) {
            assertEquals(expected, Integer.signum(f.cmpInt(n)));
            assertEquals(expected, Integer.signum(f.cmpInt((long) n)));
            assertEquals(expected, Integer.signum(f.cmpInteger(n)));
            assertEquals(expected, Integer.signum(f.cmpInteger((long) n)));
            if (n >= 0) {
                assertEquals(expected, Integer.signum(f.cmpUint(n)));
                assertEquals(expected, Integer.signum(f.cmpUint((long) n)));
            }
        }
    }

    @Test
    void cmpIntegerSupportsIntegersLargerThanInt() {
        AbstractCobolField f = display("5000000000", 0, 0);
        assertEquals(0, f.cmpInteger(5000000000L));
        assertTrue(f.cmpInteger(5000000001L) < 0);
    }
}
