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

import static org.haganecobol.libcobj.data.TextFieldFixtures.bytes;
import static org.junit.jupiter.api.Assertions.*;

import java.util.Arrays;
import java.util.stream.Stream;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.MethodSource;

/** Tests of the comparison and the arithmetic of the binary integers in a CobolDataStorage. */
class CobolDataStorageBinaryTest {
    private interface Compare {
        int apply(CobolDataStorage s, long n);
    }

    private interface Update {
        void apply(CobolDataStorage s, long n);
    }

    private interface IntUpdate {
        void apply(CobolDataStorage s, int n);
    }

    /** An integer in big endian which follows one byte and is followed by eight bytes of 0x55. */
    private static CobolDataStorage integer(int size, long value) {
        byte[] data = new byte[size + 9];
        Arrays.fill(data, (byte) 0x55);
        System.arraycopy(bigEndian(size, value), 0, data, 1, size);
        return new CobolDataStorage(data, 1);
    }

    private static byte[] bigEndian(int size, long value) {
        byte[] data = new byte[size];
        for (int i = 0; i < size; ++i) {
            data[i] = (byte) (value >> (8 * (size - 1 - i)));
        }
        return data;
    }

    /** Checks the integer and the bytes around it. */
    private static void assertInteger(int size, long value, CobolDataStorage actual) {
        assertArrayEquals(integer(size, value).getRefOfData(), actual.getRefOfData());
    }

    static Stream<Arguments> comparisons() {
        return Stream.of(
                Arguments.of("cmpU8Binary", 1, (Compare) CobolDataStorage::cmpU8Binary),
                Arguments.of("cmpS8Binary", 1, (Compare) CobolDataStorage::cmpS8Binary),
                Arguments.of("cmpU16Binary", 2, (Compare) CobolDataStorage::cmpU16Binary),
                Arguments.of("cmpS16Binary", 2, (Compare) CobolDataStorage::cmpS16Binary),
                Arguments.of("cmpU32Binary", 4, (Compare) CobolDataStorage::cmpU32Binary),
                Arguments.of("cmpS32Binary", 4, (Compare) CobolDataStorage::cmpS32Binary),
                Arguments.of("cmpU64Binary", 8, (Compare) CobolDataStorage::cmpU64Binary),
                Arguments.of("cmpS64Binary", 8, (Compare) CobolDataStorage::cmpS64Binary),
                Arguments.of("cmpAlignU8Binary", 1, (Compare) CobolDataStorage::cmpAlignU8Binary),
                Arguments.of("cmpAlignS8Binary", 1, (Compare) CobolDataStorage::cmpAlignS8Binary),
                Arguments.of("cmpAlignU16Binary", 2, (Compare) CobolDataStorage::cmpAlignU16Binary),
                Arguments.of("cmpAlignS16Binary", 2, (Compare) CobolDataStorage::cmpAlignS16Binary),
                Arguments.of("cmpAlignU32Binary", 4, (Compare) CobolDataStorage::cmpAlignU32Binary),
                Arguments.of("cmpAlignS32Binary", 4, (Compare) CobolDataStorage::cmpAlignS32Binary),
                Arguments.of("cmpAlignU64Binary", 8, (Compare) CobolDataStorage::cmpAlignU64Binary),
                Arguments.of("cmpAlignS64Binary", 8, (Compare) CobolDataStorage::cmpAlignS64Binary),
                Arguments.of("cmpSwpU8Binary", 1, (Compare) CobolDataStorage::cmpSwpU8Binary),
                Arguments.of("cmpSwpS8Binary", 1, (Compare) CobolDataStorage::cmpSwpS8Binary),
                Arguments.of("cmpSwpU16Binary", 2, (Compare) CobolDataStorage::cmpSwpU16Binary),
                Arguments.of("cmpSwpS16Binary", 2, (Compare) CobolDataStorage::cmpSwpS16Binary),
                Arguments.of("cmpSwpU32Binary", 4, (Compare) CobolDataStorage::cmpSwpU32Binary),
                Arguments.of("cmpSwpS32Binary", 4, (Compare) CobolDataStorage::cmpSwpS32Binary),
                Arguments.of("cmpSwpU64Binary", 8, (Compare) CobolDataStorage::cmpSwpU64Binary),
                Arguments.of("cmpSwpS64Binary", 8, (Compare) CobolDataStorage::cmpSwpS64Binary),
                Arguments.of(
                        "cmpSwpAlignU8Binary", 1, (Compare) CobolDataStorage::cmpSwpAlignU8Binary),
                Arguments.of(
                        "cmpSwpAlignS8Binary", 1, (Compare) CobolDataStorage::cmpSwpAlignS8Binary),
                Arguments.of(
                        "cmpSwpAlignU16Binary",
                        2,
                        (Compare) CobolDataStorage::cmpSwpAlignU16Binary),
                Arguments.of(
                        "cmpSwpAlignS16Binary",
                        2,
                        (Compare) CobolDataStorage::cmpSwpAlignS16Binary),
                Arguments.of(
                        "cmpSwpAlignU32Binary",
                        4,
                        (Compare) CobolDataStorage::cmpSwpAlignU32Binary),
                Arguments.of(
                        "cmpSwpAlignS32Binary",
                        4,
                        (Compare) CobolDataStorage::cmpSwpAlignS32Binary),
                Arguments.of(
                        "cmpSwpAlignU64Binary",
                        8,
                        (Compare) CobolDataStorage::cmpSwpAlignU64Binary),
                Arguments.of(
                        "cmpSwpAlignS64Binary",
                        8,
                        (Compare) CobolDataStorage::cmpSwpAlignS64Binary));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("comparisons")
    void comparesPositiveIntegers(String name, int size, Compare compare) {
        CobolDataStorage s = integer(size, 100);
        assertEquals(0, compare.apply(s, 100));
        assertTrue(compare.apply(s, 99) > 0);
        assertTrue(compare.apply(s, 101) < 0);
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("comparisons")
    void integerWithTheHighestBitIsNegativeOnlyWhenItIsSigned(
            String name, int size, Compare compare) {
        CobolDataStorage s = integer(size, -100);
        boolean signed = name.contains("S" + size * 8);
        assertEquals(signed, compare.apply(s, 1) < 0);
        if (signed) {
            assertEquals(0, compare.apply(s, -100));
            assertTrue(compare.apply(s, -101) > 0);
        }
    }

    @Test
    void comparisonAndArithmeticSupportLittleEndian() {
        CobolDataStorage s = new CobolDataStorage(bytes(0x01, 0x02, 0, 0));
        assertEquals(0, s.compareToBinary(0x0201, 2, true, false));
        assertEquals(0, s.compareToBinary(0x0201, 4, true, false));
        s.addBinary(0xFF, 2, true, false);
        assertArrayEquals(bytes(0x00, 0x03, 0, 0), s.getData());
        s.subBinary(1, 4, true, false);
        assertArrayEquals(bytes(0xFF, 0x02, 0, 0), s.getData());
    }

    static Stream<Arguments> additions() {
        return Stream.of(
                Arguments.of("addU8Binary", 1, (Update) CobolDataStorage::addU8Binary),
                Arguments.of("addS8Binary", 1, (Update) CobolDataStorage::addS8Binary),
                Arguments.of("addU16Binary", 2, (Update) CobolDataStorage::addU16Binary),
                Arguments.of("addS16Binary", 2, (Update) CobolDataStorage::addS16Binary),
                Arguments.of("addU32Binary", 4, (Update) CobolDataStorage::addU32Binary),
                Arguments.of("addS32Binary", 4, (Update) CobolDataStorage::addS32Binary),
                Arguments.of("addU64Binary", 8, (Update) CobolDataStorage::addU64Binary),
                Arguments.of("addS64Binary", 8, (Update) CobolDataStorage::addS64Binary),
                Arguments.of("addAlignU8Binary", 1, (Update) CobolDataStorage::addAlignU8Binary),
                Arguments.of("addAlignS8Binary", 1, (Update) CobolDataStorage::addAlignS8Binary),
                Arguments.of("addAlignU16Binary", 2, (Update) CobolDataStorage::addAlignU16Binary),
                Arguments.of("addAlignS16Binary", 2, (Update) CobolDataStorage::addAlignS16Binary),
                Arguments.of("addAlignU32Binary", 4, (Update) CobolDataStorage::addAlignU32Binary),
                Arguments.of("addAlignS32Binary", 4, (Update) CobolDataStorage::addAlignS32Binary),
                Arguments.of("addAlignU64Binary", 8, (Update) CobolDataStorage::addAlignU64Binary),
                Arguments.of("addAlignS64Binary", 8, (Update) CobolDataStorage::addAlignS64Binary),
                Arguments.of("addSwpU8Binary", 1, (Update) CobolDataStorage::addSwpU8Binary),
                Arguments.of("addSwpS8Binary", 1, (Update) CobolDataStorage::addSwpS8Binary),
                Arguments.of("addSwpU16Binary", 2, (Update) CobolDataStorage::addSwpU16Binary),
                Arguments.of("addSwpS16Binary", 2, (Update) CobolDataStorage::addSwpS16Binary),
                Arguments.of("addSwpU32Binary", 4, (Update) CobolDataStorage::addSwpU32Binary),
                Arguments.of("addSwpS32Binary", 4, (Update) CobolDataStorage::addSwpS32Binary),
                Arguments.of("addSwpU64Binary", 8, (Update) CobolDataStorage::addSwpU64Binary),
                Arguments.of("addSwpS64Binary", 8, (Update) CobolDataStorage::addSwpS64Binary),
                Arguments.of(
                        "addSwpAlignU8Binary", 1, (Update) CobolDataStorage::addSwpAlignU8Binary),
                Arguments.of(
                        "addSwpAlignS8Binary", 1, (Update) CobolDataStorage::addSwpAlignS8Binary),
                Arguments.of(
                        "addSwpAlignU16Binary", 2, (Update) CobolDataStorage::addSwpAlignU16Binary),
                Arguments.of(
                        "addSwpAlignS16Binary", 2, (Update) CobolDataStorage::addSwpAlignS16Binary),
                Arguments.of(
                        "addSwpAlignU32Binary", 4, (Update) CobolDataStorage::addSwpAlignU32Binary),
                Arguments.of(
                        "addSwpAlignS32Binary", 4, (Update) CobolDataStorage::addSwpAlignS32Binary),
                Arguments.of(
                        "addSwpAlignU64Binary", 8, (Update) CobolDataStorage::addSwpAlignU64Binary),
                Arguments.of(
                        "addSwpAlignS64Binary",
                        8,
                        (Update) CobolDataStorage::addSwpAlignS64Binary));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("additions")
    void addsToTheInteger(String name, int size, Update add) {
        CobolDataStorage s = integer(size, 100);
        add.apply(s, 27);
        assertInteger(size, 127, s);
        add.apply(s, -127);
        assertInteger(size, 0, s);
    }

    static Stream<Arguments> subtractions() {
        return Stream.of(
                Arguments.of("subU8Binary", 1, (Update) CobolDataStorage::subU8Binary),
                Arguments.of("subS8Binary", 1, (Update) CobolDataStorage::subS8Binary),
                Arguments.of("subU16Binary", 2, (Update) CobolDataStorage::subU16Binary),
                Arguments.of("subS16Binary", 2, (Update) CobolDataStorage::subS16Binary),
                Arguments.of("subU32Binary", 4, (Update) CobolDataStorage::subU32Binary),
                Arguments.of("subS32Binary", 4, (Update) CobolDataStorage::subS32Binary),
                Arguments.of("subU64Binary", 8, (Update) CobolDataStorage::subU64Binary),
                Arguments.of("subS64Binary", 8, (Update) CobolDataStorage::subS64Binary),
                Arguments.of("subAlignU8Binary", 1, (Update) CobolDataStorage::subAlignU8Binary),
                Arguments.of("subAlignS8Binary", 1, (Update) CobolDataStorage::subAlignS8Binary),
                Arguments.of("subAlignU16Binary", 2, (Update) CobolDataStorage::subAlignU16Binary),
                Arguments.of("subAlignS16Binary", 2, (Update) CobolDataStorage::subAlignS16Binary),
                Arguments.of("subAlignU32Binary", 4, (Update) CobolDataStorage::subAlignU32Binary),
                Arguments.of("subAlignS32Binary", 4, (Update) CobolDataStorage::subAlignS32Binary),
                Arguments.of("subAlignU64Binary", 8, (Update) CobolDataStorage::subAlignU64Binary),
                Arguments.of("subAlignS64Binary", 8, (Update) CobolDataStorage::subAlignS64Binary),
                Arguments.of("subSwpU8Binary", 1, (Update) (s, n) -> s.subSwpU8Binary((int) n)),
                Arguments.of("subSwpS8Binary", 1, (Update) (s, n) -> s.subSwpS8Binary((int) n)),
                Arguments.of("subSwpU16Binary", 2, (Update) (s, n) -> s.subSwpU16Binary((int) n)),
                Arguments.of("subSwpS16Binary", 2, (Update) (s, n) -> s.subSwpS16Binary((int) n)),
                Arguments.of("subSwpU32Binary", 4, (Update) (s, n) -> s.subSwpU32Binary((int) n)),
                Arguments.of("subSwpS32Binary", 4, (Update) (s, n) -> s.subSwpS32Binary((int) n)),
                Arguments.of("subSwpU64Binary", 8, (Update) (s, n) -> s.subSwpU64Binary((int) n)),
                Arguments.of("subSwpS64Binary", 8, (Update) (s, n) -> s.subSwpS64Binary((int) n)),
                Arguments.of(
                        "subSwpAlignU8Binary",
                        1,
                        (Update) (s, n) -> s.subSwpAlignU8Binary((int) n)),
                Arguments.of(
                        "subSwpAlignS8Binary",
                        1,
                        (Update) (s, n) -> s.subSwpAlignS8Binary((int) n)),
                Arguments.of(
                        "subSwpAlignU16Binary",
                        2,
                        (Update) (s, n) -> s.subSwpAlignU16Binary((int) n)),
                Arguments.of(
                        "subSwpAlignS16Binary",
                        2,
                        (Update) (s, n) -> s.subSwpAlignS16Binary((int) n)),
                Arguments.of(
                        "subSwpAlignU32Binary",
                        4,
                        (Update) (s, n) -> s.subSwpAlignU32Binary((int) n)),
                Arguments.of(
                        "subSwpAlignS32Binary",
                        4,
                        (Update) (s, n) -> s.subSwpAlignS32Binary((int) n)),
                Arguments.of(
                        "subSwpAlignU64Binary",
                        8,
                        (Update) (s, n) -> s.subSwpAlignU64Binary((int) n)),
                Arguments.of(
                        "subSwpAlignS64Binary",
                        8,
                        (Update) (s, n) -> s.subSwpAlignS64Binary((int) n)));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("subtractions")
    void subtractsFromTheInteger(String name, int size, Update sub) {
        CobolDataStorage s = integer(size, 100);
        sub.apply(s, 99);
        assertInteger(size, 1, s);
        sub.apply(s, -9);
        assertInteger(size, 10, s);
        if (name.contains("S" + size * 8)) {
            sub.apply(s, 13);
            assertInteger(size, -3, s);
        }
    }

    static Stream<Arguments> setters() {
        return Stream.of(
                Arguments.of("setSwpU16Binary", 2, (IntUpdate) CobolDataStorage::setSwpU16Binary),
                Arguments.of("setSwpS16Binary", 2, (IntUpdate) CobolDataStorage::setSwpS16Binary),
                Arguments.of("setSwpU32Binary", 4, (IntUpdate) CobolDataStorage::setSwpU32Binary),
                Arguments.of("setSwpS32Binary", 4, (IntUpdate) CobolDataStorage::setSwpS32Binary),
                Arguments.of("setSwpU64Binary", 8, (IntUpdate) CobolDataStorage::setSwpU64Binary),
                Arguments.of("setSwpS64Binary", 8, (IntUpdate) CobolDataStorage::setSwpS64Binary));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("setters")
    void setsTheInteger(String name, int size, IntUpdate set) {
        CobolDataStorage s = integer(size, -1);
        set.apply(s, 0x1234);
        assertInteger(size, 0x1234, s);
        if (name.contains("SwpS")) {
            set.apply(s, -5);
            assertInteger(size, -5, s);
        }
    }
}
