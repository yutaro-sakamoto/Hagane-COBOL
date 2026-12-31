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

import static org.haganecobol.libcobj.data.NumericTestFields.*;
import static org.junit.jupiter.api.Assertions.*;

import java.math.BigDecimal;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;

/** USAGE COMP-3 fields. */
class CobolNumericPackedFieldTest {

    @BeforeEach
    void setUp() {
        pushModule(true);
    }

    @AfterEach
    void tearDown() {
        resetThreadState();
    }

    @ParameterizedTest
    @CsvSource({
        "3, 0, 0, 123f, 123",
        "3, 0, 1, 123c, +123",
        "3, 0, 1, 123d, -123",
        "4, 0, 1, 01234d, -1234",
        "4, 2, 1, 01234d, -12.34",
        "3, 3, 0, 123f, .123",
        "4, -2, 1, 023d, -2300",
    })
    void getStringShowsTheSignAndTheDecimalPoint(
            int digits, int scale, int flags, String content, String expected) {
        assertEquals(expected, packed(digits, scale, flags, content).getString());
    }

    @ParameterizedTest
    @CsvSource({
        "3, 0, 123c, 123",
        "3, 0, 123d, -123",
        "4, 0, 01234d, -1234",
        "9, 2, 123456789c, 123456789",
        "9, 0, 000000005c, 5",
        "9, 0, 000100000c, 100000",
        "10, 0, 01234567890d, -1234567890",
        "13, 3, 1234567890123c, 1234567890123",
        "13, 0, 0000000000007d, -7",
        "13, 0, 0000000000000c, 0",
        "18, 0, 0999999999999999999c, 999999999999999999",
    })
    void getDecimalKeepsAllTheDigits(int digits, int scale, String content, String unscaled) {
        CobolDecimal decimal = packed(digits, scale, SIGN, content).getDecimal();
        assertEquals(0, new BigDecimal(unscaled).compareTo(decimal.getValue()));
        assertEquals(scale, decimal.getScale());
    }

    @ParameterizedTest
    @CsvSource({
        "3, 0, 0, 123f, 123, 0",
        "3, 0, 1, 123c, 123, 1",
        "4, 0, 1, 01234d, -1234, -1",
        "9, 0, 1, 987654321d, -987654321, -1",
        "4, 0, 1, 00000c, 0, 1",
    })
    void integersAreReadWithTheirSign(
            int digits, int scale, int flags, String content, int expected, int sign) {
        CobolNumericPackedField field = packed(digits, scale, flags, content);
        assertEquals(expected, field.getInt());
        assertEquals(expected, field.getLong());
        assertEquals(sign, field.getSign());
    }

    @Test
    void getLongTruncatesTheFraction() {
        assertEquals(-12, packed(4, 2, SIGN, "01299d").getLong());
        assertEquals(12, packed(5, 3, SIGN, "12999c").getLong());
    }

    @Test
    void putSignOnlyChangesTheSignNibble() {
        CobolNumericPackedField field = packed(3, 0, SIGN, "123c");
        field.putSign(-1);
        assertEquals("123d", hex(field));
        field.putSign(1);
        assertEquals("123c", hex(field));
    }

    @Test
    void setZeroStoresThePreferredSign() {
        CobolNumericPackedField signed = packed(5, 0, SIGN, "12345d");
        signed.setZero();
        assertEquals("00000c", hex(signed));
        CobolNumericPackedField unsigned = packed(5, 0, 0, "12345f");
        unsigned.setZero();
        assertEquals("00000f", hex(unsigned));
    }

    @ParameterizedTest
    @CsvSource({
        // digits, scale, flags, content of the source; digits, scale, flags, content of the result
        "3, 0, 0, 123, 5, 0, 1, 00123c",
        "3, 0, 0, 123, 2, 0, 0, 023f",
        "3, 0, 1, 12s, 3, 0, 1, 123d",
        "3, 0, 1, 12s, 3, 0, 0, 123f",
        "3, 0, 7, -123, 4, 0, 1, 00123d",
        "3, 0, 3, 123-, 4, 0, 1, 00123d",
        "3, 0, 5, q23, 4, 0, 1, 00123d",
        "5, 2, 0, 12345, 5, 1, 1, 01234c",
        "4, 1, 0, 1234, 6, 3, 1, 0123400c",
        "4, 0, 0, 2345, 4, -2, 1, 023c",
        "4, 0, 1, 003t, 3, -2, 1, 0c",
        "3, 0, 1, 00p, 3, 0, 1, 000c",
        "3, 0, 0, '1 3', 3, 0, 0, 103f",
    })
    void displayIsAlignedByTheDecimalPoint(
            int digits1,
            int scale1,
            int flags1,
            String content1,
            int digits2,
            int scale2,
            int flags2,
            String expected) {
        CobolNumericPackedField target =
                packed(digits2, scale2, flags2, expected.replaceAll(".", "9"));
        assertEquals(expected, hex(move(display(digits1, scale1, flags1, content1), target)));
    }

    @Test
    void displayFilledWithLowValuesBecomesLowValues() {
        assertEquals("0000", hex(move(display("\0\0\0"), packed(3, 0, SIGN, "123c"))));
    }

    @Test
    void otherTypesAreConverted() {
        String old = "99999c";
        assertEquals("01234d", hex(move(packed(4, 0, SIGN, "01234d"), packed(5, 0, SIGN, old))));
        assertEquals("02300d", hex(move(packed(4, -2, SIGN, "023d"), packed(5, 0, SIGN, old))));
        assertEquals("01234d", hex(move(binary(4, 9, 0, SIGN, -1234), packed(5, 0, SIGN, old))));
        assertEquals("01234d", hex(move(alphanumeric("-1234"), packed(5, 0, SIGN, old))));
        CobolNumericEditedField edited = move(display(4, 2, SIGN, "123t"), edited("Z9.99-"));
        assertEquals("01234d", hex(move(edited, packed(5, 2, SIGN, old))));
        assertEquals("33333c", hex(move(all("3"), packed(5, 0, SIGN, old))));
        assertEquals("414220", hex(move(group("AB"), packed(5, 0, SIGN, old))));
    }

    @Test
    void moveOfAnUnsupportedTypeIsRejected() {
        AbstractCobolField source = display("1");
        source.getAttribute().setType(CobolFieldAttribute.COB_TYPE_BOOLEAN);
        assertThrows(
                CobolRuntimeException.class, () -> packed(3, 0, SIGN, "123c").moveFrom(source));
    }

    @Test
    void moveToAnEmptyFieldDoesNothing() {
        CobolNumericPackedField target = packed(3, 0, SIGN, "123c");
        target.setSize(0);
        target.moveFrom(display("456"));
        target.setSize(2);
        assertEquals("123c", hex(target));
    }

    @ParameterizedTest
    @CsvSource({
        "5, 1, 123, 00123c",
        "5, 1, -123, 00123d",
        "5, 0, 123, 00123f",
        "4, 1, 12345, 02345c",
        "3, 1, 12345, 345c",
        "3, 1, 0, 000c",
        "10, 1, -2147483648, 02147483648d",
        "13, 1, -2147483648, 0002147483648d",
        "5, 1, -2147483648, 83648d",
        "9, 1, 2147483647, 147483647c",
    })
    void moveOfAnIntStoresItsLowOrderDigits(int digits, int flags, int n, String expected) {
        CobolNumericPackedField field = packed(digits, 0, flags, expected.replaceAll("[1-9]", "5"));
        field.moveFrom(n);
        assertEquals(expected, hex(field));
    }

    @Test
    void getNumericFieldUnpacksTheDigits() {
        CobolNumericField field = packed(4, 2, SIGN, "01234d").getNumericField();
        assertEquals("-12.34", field.getString());
        assertEquals(4, field.getSize());
    }

    @ParameterizedTest
    @CsvSource({
        // digits, content, addend, result
        "3, 123c, 7, 130c",
        "3, 123c, 0, 123c",
        "3, 123d, -7, 130d",
        "3, 123d, 23, 100d",
        "3, 123d, 200, 077c",
        "3, 123c, -200, 077d",
        "3, 123c, -123, 000c",
        "9, 199999999c, 1, 200000000c",
        "9, 199999999d, -800000000, 999999999d",
        "5, 00000c, 12345, 12345c",
    })
    void addPackedIntAdds(int digits, String content, int n, String expected) {
        CobolNumericPackedField field = packed(digits, 0, SIGN, content);
        assertEquals(0, field.addPackedInt(n));
        assertEquals(expected, hex(field));
    }

    @ParameterizedTest
    @CsvSource({
        // digits, scale, flags, content, addend, result
        "3, 0, 1, 123c, 7, 130c",
        "3, 0, 1, 123c, 0, 123c",
        "3, 0, 1, 123d, -7, 130d",
        "3, 0, 1, 123d, 7, 116d",
        "3, 0, 1, 007c, -20, 013d",
        "3, 0, 1, 007d, 20, 013c",
        "3, 0, 1, 123c, -123, 000c",
        "3, 0, 1, 005c, -1000, 995d",
        "4, 0, 1, 01999c, 1, 02000c",
        "4, 2, 1, 01234c, 5, 01734c",
        "4, 2, 1, 00050d, 1, 00050c",
        "13, 0, 1, 0999999999999c, 1, 1000000000000c",
        "3, 0, 0, 123f, 7, 130f",
        "3, 0, 0, 005f, -7, 002f",
        "0, 0, 1, 0c, 7, 0c",
    })
    void addIntAddsAtTheDecimalPoint(
            int digits, int scale, int flags, String content, int n, String expected) {
        CobolNumericPackedField field = packed(digits, scale, flags, content);
        assertEquals(0, field.addInt(n));
        assertEquals(expected, hex(field));
    }

    @Test
    void subIntSubtracts() throws CobolStopRunException {
        CobolNumericPackedField field = packed(3, 0, SIGN, "123c");
        assertEquals(0, field.subInt(200));
        assertEquals("077d", hex(field));
        CobolNumericPackedField large = packed(11, 0, SIGN, "00000000000c");
        assertEquals(0, large.subInt(Integer.MIN_VALUE));
        assertEquals("02147483648c", hex(large));
    }

    @Test
    void addWithTheSizeErrorKeepsTheValue() throws CobolStopRunException {
        CobolNumericPackedField field = packed(3, 0, SIGN, "998c");
        int keep = CobolDecimal.COB_STORE_KEEP_ON_OVERFLOW;
        assertEquals(0, field.add(display("1"), keep));
        assertEquals("999c", hex(field));
        assertEquals(SIZE_ERROR, field.add(display("1"), keep));
        assertEquals("999c", hex(field));
        assertEquals(0, field.sub(display("1000"), keep));
        assertEquals("001d", hex(field));
    }

    @ParameterizedTest
    @CsvSource({
        "3, 123c, 123, 0",
        "3, 123c, 124, -1",
        "3, 123c, 122, 1",
        "3, 123d, -123, 0",
        "3, 123d, 123, -1",
        "4, 00001d, 0, -1",
        "10, 01234567890c, 1234567890, 0",
        "10, 01234567890c, 1234567889, 1",
        "10, 01234567890c, 1234567891, -1",
        "10, 01234567890d, -1234567890, 0",
        "10, 01234567890d, -1234567889, -1",
        "10, 01234567890d, -1234567891, 1",
        "13, 0000000000000c, 0, 0",
        "13, 0000000000005c, -5, 1",
        "13, 0000000000005d, 5, -1",
        "13, 0000000000005c, 0, 1",
        "13, 1000000000005c, 5, 1",
    })
    void cmpIntComparesTheNumericValues(int digits, String content, int n, int expected) {
        CobolNumericPackedField field = packed(digits, 0, SIGN, content);
        assertEquals(expected, Integer.signum(field.cmpInt(n)));
        // The second comparison uses the packed form of n cached by the first one
        assertEquals(expected, Integer.signum(field.cmpInt(n)));
        assertEquals(expected, Integer.signum(field.cmpInteger(n)));
    }

    @Test
    void cmpIntDoesNotUseTheCacheOfAnotherValue() {
        CobolNumericPackedField field = packed(13, 0, SIGN, "0000000000012c");
        assertTrue(field.cmpInt(1234567) < 0);
        assertEquals(0, field.cmpInt(12));
        assertTrue(field.cmpInt(0) > 0);
    }
}
