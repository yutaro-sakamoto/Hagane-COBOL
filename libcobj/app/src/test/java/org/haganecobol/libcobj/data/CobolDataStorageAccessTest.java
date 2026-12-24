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
import static org.haganecobol.libcobj.data.TextFieldFixtures.sjis;
import static org.junit.jupiter.api.Assertions.*;

import java.nio.ByteBuffer;
import java.util.function.Consumer;
import java.util.stream.Stream;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.MethodSource;

/** Tests of reading, writing and comparing the bytes of a CobolDataStorage. */
class CobolDataStorageAccessTest {

    /** The storage under test starts at the second byte of "..........". */
    private final byte[] array = sjis("..........");

    private final CobolDataStorage storage = new CobolDataStorage(array, 2);

    @AfterEach
    void resetModule() {
        TextFieldFixtures.resetModule();
    }

    @Test
    void constructorsStoreBytesFromTheBeginning() {
        assertArrayEquals(new byte[3], new CobolDataStorage(3).getData());
        assertArrayEquals(
                bytes(1, 2), CobolDataStorage.makeCobolDataStorage(bytes(1, 2)).getData());
        assertArrayEquals(bytes(0x93, 0xFA, 'A'), new CobolDataStorage("\u65e5A").getData());
        assertNull(new CobolDataStorage().getRefOfData());
        assertEquals(0, new CobolDataStorage().getIndex());
    }

    @Test
    void primitivesAreStoredInBigEndian() {
        assertArrayEquals(
                bytes(0xFE), CobolDataStorage.primitiveToDataStorage((byte) -2).getData());
        assertArrayEquals(
                bytes(1, 2), CobolDataStorage.primitiveToDataStorage((short) 0x0102).getData());
        assertArrayEquals(
                bytes(1, 2, 3, 4), CobolDataStorage.primitiveToDataStorage(0x01020304).getData());
        assertArrayEquals(
                bytes(1, 2, 3, 4, 5, 6, 7, 8),
                CobolDataStorage.primitiveToDataStorage(0x0102030405060708L).getData());
        assertArrayEquals(sjis("AB"), CobolDataStorage.primitiveToDataStorage("AB").getData());
    }

    @Test
    void copyAndSubStoragesShareTheArray() {
        CobolDataStorage copy = storage.copy();
        assertTrue(copy.isSame(storage));
        copy.addIndex(1);
        assertEquals(3, copy.getIndex());
        assertEquals(2, storage.getIndex());
        assertFalse(copy.isSame(storage));
        assertFalse(new CobolDataStorage(array.clone(), 2).isSame(storage));

        assertTrue(storage.getDataStorage(1).isSame(copy));
        assertTrue(storage.getSubDataStorage(1).isSame(copy));
        assertTrue(storage.getSubDataStorage(1L).isSame(copy));

        copy.setByte('X');
        assertEquals('X', storage.getByte(1));
        copy.setIndex(0);
        assertEquals('.', copy.getByte(0));
    }

    @Test
    void setDataRefAndIndexPointsToTheArrayOfTheOtherStorage() {
        CobolDataStorage other = new CobolDataStorage();
        other.setDataRefAndIndex(storage, 5);
        assertSame(array, other.getRefOfData());
        assertEquals(5, other.getIndex());
    }

    @Test
    void readingIsRelativeToTheIndex() {
        CobolDataStorage s = new CobolDataStorage(sjis("ABCDEF"), 2);
        assertArrayEquals(sjis("CDEF"), s.getData());
        assertArrayEquals(sjis("EF"), s.getData(2));
        assertArrayEquals(sjis("DE"), s.getByteArray(1, 2));
        assertSame(s.getRefOfData(), s.getByteArrayRef(1, 2));
        assertThrows(IndexOutOfBoundsException.class, () -> s.getByteArrayRef(1, 4));
        ByteBuffer buffer = s.getByteBuffer(3);
        assertEquals(3, buffer.remaining());
        assertEquals('C', buffer.get());
    }

    static Stream<Arguments> writers() {
        return Stream.of(
                writer("setByte(int,byte)", s -> s.setByte(1, (byte) 'A'), "...A......"),
                writer("setByte(int,int)", s -> s.setByte(1, 0x141), "...A......"),
                writer("setByte(int,char)", s -> s.setByte(1, 'A'), "...A......"),
                writer("setByte(byte)", s -> s.setByte((byte) 'A'), "..A......."),
                writer("setByte(int)", s -> s.setByte(0x41), "..A......."),
                writer("setByte(char)", s -> s.setByte('A'), "..A......."),
                writer("set(byte)", s -> s.set((byte) 'A'), "..A......."),
                writer("fillBytes(byte)", s -> s.fillBytes((byte) 'A', 3), "..AAA....."),
                writer("fillBytes(int)", s -> s.fillBytes(0x41, 3), "..AAA....."),
                writer("fillBytes(char)", s -> s.fillBytes('A', 3), "..AAA....."),
                writer("fillBytes(int,byte)", s -> s.fillBytes(2, (byte) 'A', 3), "....AAA..."),
                writer("fillBytes(int,int)", s -> s.fillBytes(2, 0x41, 3), "....AAA..."),
                writer("fillBytes(int,char)", s -> s.fillBytes(2, 'A', 3), "....AAA..."),
                writer("setData", s -> s.setData(sjis("ABC")), "..ABC....."),
                writer("setData truncates", s -> s.setData(sjis("ABCDEFGHIJ")), "..ABCDEFGH"),
                writer("setData offset", s -> s.setData(sjis("ABCDEF"), 4), "......ABCD"),
                writer("setBytes", s -> s.setBytes(sjis("ABC")), "..ABC....."),
                writer("setBytes length", s -> s.setBytes(sjis("ABC"), 2), "..AB......"),
                writer("setBytes offset", s -> s.setBytes(3, sjis("ABC"), 2), ".....AB..."),
                writer("setBytes string", s -> s.setBytes("ABC", 2), "..AB......"),
                writer("setBytes storage", s -> s.setBytes(source(), 2), "..AB......"),
                writer("setBytes storage dst", s -> s.setBytes(source(), 2, 3), ".....AB..."),
                writer("setBytes storage src", s -> s.setBytes(source(), 2, 3, 1), ".....BC..."),
                writer("set(byte[])", s -> s.set(sjis("ABC")), "..ABC....."),
                writer("set(byte[]) truncates", s -> s.set(sjis("ABCDEFGHIJ")), "..ABCDEFGH"),
                writer(
                        "padding spaces",
                        s -> s.setByByteArrayAndPaddingSpaces(sjis("AB"), 4),
                        "..AB  ...."),
                writer(
                        "padding spaces truncates",
                        s -> s.setByByteArrayAndPaddingSpaces(sjis("ABCDE"), 4),
                        "..ABCD...."));
    }

    private static Arguments writer(
            String name, Consumer<CobolDataStorage> write, String expected) {
        return Arguments.of(name, write, expected);
    }

    private static CobolDataStorage source() {
        return new CobolDataStorage(sjis("-ABC"), 1);
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("writers")
    void writingIsRelativeToTheIndex(
            String name, Consumer<CobolDataStorage> write, String expected) {
        write.accept(storage);
        assertEquals(expected, new String(array, TextFieldFixtures.SJIS));
    }

    @Test
    void setStringPadsTheWholeStorageWithSpaces() {
        CobolDataStorage s = new CobolDataStorage(sjis("....."));
        s.setString("AB");
        assertArrayEquals(sjis("AB   "), s.getData());
    }

    @Test
    void numbersAreWrittenAndReadInBigEndian() {
        storage.set((short) 0x0102);
        assertArrayEquals(bytes(1, 2, '.'), storage.getByteArray(0, 3));
        assertEquals(0x0102, storage.shortValue());
        storage.set(-2);
        assertArrayEquals(bytes(0xFF, 0xFF, 0xFF, 0xFE, '.'), storage.getByteArray(0, 5));
        assertEquals(-2, storage.intValue());
        storage.set(0x0102030405060708L);
        assertArrayEquals(bytes(1, 2, 3, 4, 5, 6, 7, 8), storage.getData());
        assertEquals(0x0102030405060708L, storage.longValue());
        storage.set(-1.5);
        assertArrayEquals(bytes(0xBF, 0xF8, 0, 0, 0, 0, 0, 0), storage.getData());
        assertEquals(-1.5, storage.doubleValue());
        storage.set(7, 4);
        assertArrayEquals(bytes(0, 0, 0, 7), storage.getData(4));
        storage.set(new CobolDataStorage(bytes(0, 0, 0, 9)));
        assertEquals(9, storage.intValue());
        assertEquals('.', array[1]);
    }

    @Test
    void bswapReadsSignedBigEndianIntegers() {
        CobolDataStorage s = new CobolDataStorage(bytes(9, 0xFF, 0xFE, 0, 0, 0, 0, 0, 1), 1);
        assertEquals(-2, s.bswap_16());
        assertEquals(0xFFFE0000, s.bswap_32());
        assertEquals(0xFFFE000000000001L, s.bswap_64());
    }

    @ParameterizedTest
    @CsvSource({"ABC,ABC,3,0", "ABC,ABD,2,0", "ABC,ABD,3,-1", "\uff71BC,ABC,3,1", "ABC,XBC,0,0"})
    void memcmpComparesUnsignedBytes(String left, String right, int size, int sign) {
        CobolDataStorage l = new CobolDataStorage(sjis("-" + left), 1);
        CobolDataStorage r = new CobolDataStorage(sjis("--" + right), 2);
        assertEquals(sign, Integer.signum(l.memcmp(sjis(right), size)));
        assertEquals(sign, Integer.signum(l.memcmp(right, size)));
        assertEquals(sign, Integer.signum(l.memcmp(r, size)));
        assertEquals(
                sign, Integer.signum(new CobolDataStorage(sjis("-" + left)).memcmp(1, r, size)));
        assertEquals(-sign, Integer.signum(r.memcmp(l, size)));
    }

    @ParameterizedTest
    @CsvSource({
        "000,0,0",
        "007,7,0",
        "123,122,1",
        "123,124,-1",
        "999999999,999999999,0",
        "000,-1,1"
    })
    void unsignedDisplayDigitsAreComparedAsANumber(String digits, long n, int expected) {
        CobolDataStorage s = new CobolDataStorage(sjis("9" + digits), 1);
        assertEquals(expected, s.cmpNumdisp(digits.length(), n));
        assertEquals(expected, s.cmpLongNumdisp(digits.length(), n));
        assertEquals(expected, s.cmpSignNumdisp(digits.length(), n));
        assertEquals(expected, s.cmpLongSignNumdisp(digits.length(), n));
    }

    @ParameterizedTest
    @CsvSource({"12s,-123,0", "12s,-122,-1", "12s,-124,1", "12s,123,-1", "00p,0,0", "00y,-9,0"})
    void overpunchedDisplayDigitsAreComparedAsANegativeNumber(String digits, long n, int expected) {
        TextFieldFixtures.useModule(0, null);
        CobolDataStorage s = new CobolDataStorage(sjis("9" + digits), 1);
        assertEquals(expected, s.cmpSignNumdisp(3, n));
        assertEquals(expected, s.cmpLongSignNumdisp(3, n));
    }

    @Test
    void ebcdicOverpunchedDigitsAreComparedAsASignedNumber() {
        TextFieldFixtures.useModule(1, null);
        String positive = "{ABCDEFGHI";
        String negative = "}JKLMNOPQR";
        for (int i = 0; i < 10; ++i) {
            CobolDataStorage p = new CobolDataStorage("12" + positive.charAt(i));
            assertEquals(0, p.cmpSignNumdisp(3, 120 + i));
            assertEquals(0, p.cmpLongSignNumdisp(3, 120 + i));
            CobolDataStorage n = new CobolDataStorage("12" + negative.charAt(i));
            assertEquals(0, n.cmpSignNumdisp(3, -120 - i));
            assertEquals(0, n.cmpLongSignNumdisp(3, -120 - i));
        }
    }

    @ParameterizedTest
    @CsvSource({"0,0", "0123,123", "999999999,999999999", "1:,20"})
    void getNumdispReadsDigits(String digits, int expected) {
        assertEquals(
                expected, new CobolDataStorage(sjis("9" + digits), 1).getNumdisp(digits.length()));
    }
}
