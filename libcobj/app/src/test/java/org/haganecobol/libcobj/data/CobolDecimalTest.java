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
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;

/** Arithmetic of COMPUTE and the conversion of its results. */
class CobolDecimalTest {
    private static final int ROUND = CobolDecimal.COB_STORE_ROUND;
    private static final int KEEP = CobolDecimal.COB_STORE_KEEP_ON_OVERFLOW;

    @BeforeEach
    void setUp() {
        pushModule(true);
    }

    @AfterEach
    void tearDown() {
        CobolUtil.setErrorOnExitFlag(false);
        resetThreadState();
    }

    /** A decimal whose scale is the number of digits after the point of the string. */
    private static CobolDecimal decimal(String value) {
        BigDecimal number = new BigDecimal(value);
        return new CobolDecimal(new BigDecimal(number.unscaledValue()), number.scale());
    }

    private static void assertValue(String expected, CobolDecimal actual) {
        BigDecimal value = actual.getValue().movePointLeft(actual.getScale());
        assertEquals(0, new BigDecimal(expected).compareTo(value), () -> "was " + value);
    }

    @Test
    void constructorsAndSetters() {
        assertValue("0", new CobolDecimal());
        for (int n : new int[] {0, 1, 10, -5, Integer.MIN_VALUE}) {
            assertValue(String.valueOf(n), new CobolDecimal(n));
            assertValue(String.valueOf(n), new CobolDecimal((long) n));
        }
        assertValue("12345678901", new CobolDecimal(12345678901L));

        CobolDecimal original = decimal("1.25");
        CobolDecimal copy = new CobolDecimal(original);
        original.set(7);
        assertValue("7", original);
        assertEquals(0, original.getScale());
        assertValue("1.25", copy);
        original.set(copy);
        assertValue("1.25", original);
        original.set(12345678901L);
        assertValue("12345678901", original);
        original.setField(packed(3, 2, SIGN, "125d"));
        assertValue("-1.25", original);
        original.clear();
        assertValue("0", original);
        copy.decimalInit();
        assertValue("0", copy);
    }

    @ParameterizedTest
    @CsvSource({
        "1.5, 2.25, 3.75, -0.75, 3.375",
        "2.25, 1.5, 3.75, 0.75, 3.375",
        "-1, 1, 0, -2, -1",
        "12345678901234567890, 0.1, 12345678901234567890.1, 12345678901234567889.9,"
                + " 1234567890123456789",
    })
    void decimalsAreAlignedByTheirScales(
            String x, String y, String sum, String difference, String product) {
        CobolDecimal d = decimal(x);
        d.add(decimal(y));
        assertValue(sum, d);
        d = decimal(x);
        d.sub(decimal(y));
        assertValue(difference, d);
        d = decimal(x);
        d.mul(decimal(y));
        assertValue(product, d);
    }

    @Test
    void integersAreAppliedToTheUnscaledValue() {
        CobolDecimal d = new CobolDecimal(7);
        d.add(5);
        assertValue("12", d);
        d.sub(2);
        assertValue("10", d);
        d.mul(-3);
        assertValue("-30", d);
        d.div(7);
        assertValue("-4", d);
    }

    @ParameterizedTest
    @CsvSource({
        "6, 4, 1.5",
        "-6, 0.4, -15",
        "0, 3, 0",
        "0.06, 1.5, 0.04",
        "5, 0.00001, 500000",
        "1, 3, 0.3333333333333333333333333333333333333",
        "-2, 3, -0.6666666666666666666666666666666666666",
    })
    void divisionKeepsThirtySevenDigitsAndTruncates(String x, String y, String expected)
            throws CobolStopRunException {
        CobolDecimal d = decimal(x);
        d.div(decimal(y));
        assertValue(expected, d);
    }

    @Test
    void divisionByZeroIsNotANumberAndRaisesTheSizeError() throws CobolStopRunException {
        CobolDecimal d = new CobolDecimal(5);
        d.div(new CobolDecimal(0));
        assertEquals(CobolDecimal.DECIMAL_NAN, d.getScale());

        // NaN is propagated by every operation
        CobolDecimal one = new CobolDecimal(1);
        one.add(d);
        assertEquals(CobolDecimal.DECIMAL_NAN, one.getScale());
        d.sub(new CobolDecimal(1));
        d.mul(new CobolDecimal(1));
        d.div(new CobolDecimal(1));
        d.pow(new CobolDecimal(1));
        assertEquals(CobolDecimal.DECIMAL_NAN, d.getScale());

        CobolNumericField field = display("123");
        assertEquals(SIZE_ERROR, d.getField(field, 0));
        assertEquals("123", text(field));
    }

    @Test
    void divisionByZeroStopsTheRunIfRequested() {
        CobolUtil.setErrorOnExitFlag(true);
        CobolDecimal d = new CobolDecimal(5);
        assertThrows(CobolStopRunException.class, () -> d.div(new CobolDecimal(0)));
    }

    @ParameterizedTest
    @CsvSource({
        "2, 10, 1024",
        "1.5, 2, 2.25",
        "-2, 3, -8",
        "7, 0, 1",
        "4, 0.5, 2",
        "2.25, 1.5, 3.375"
    })
    void powRaisesToIntegersAndFractions(String x, String y, String expected) {
        CobolDecimal d = decimal(x);
        d.pow(decimal(y));
        assertValue(expected, d);
    }

    @ParameterizedTest
    @CsvSource({"1.5, 1.50, 0", "1.5, 1.49, 1", "-1.5, 1, -1", "100, 99.999, 1", "0, 0.000, 0"})
    void compareToComparesTheNumericValues(String x, String y, int expected) {
        assertEquals(expected, decimal(x).compareTo(decimal(y)));
        assertEquals(-expected, decimal(y).compareTo(decimal(x)));
    }

    @Test
    void shiftDecimalKeepsTheValueExceptForTruncatedDigits() {
        CobolDecimal d = decimal("1.29");
        d.shiftDecimal(2);
        assertEquals(4, d.getScale());
        assertValue("1.29", d);
        d.shiftDecimal(-3);
        assertEquals(1, d.getScale());
        assertValue("1.2", d);
        d.shiftDecimal(0);
        assertEquals(1, d.getScale());
    }

    @ParameterizedTest
    @CsvSource({
        // value, option (1: ROUNDED), digits, scale, flags, result
        "12.34, 0, 5, 1, 1, 00123",
        "12.35, 1, 5, 1, 1, 00124",
        "-12.35, 1, 5, 1, 1, 0012t",
        "12.34, 1, 5, 1, 1, 00123",
        "0.00, 1, 5, 1, 1, 00000",
        "-12, 0, 3, 0, 0, 012",
        "-12, 0, 3, 0, 7, -012",
        "12, 0, 3, 0, 3, 012+",
        "-12, 0, 3, 0, 5, p12",
        "12345, 0, 3, 0, 0, 345",
        "0.0012, 0, 4, 4, 0, 0012",
    })
    void displayFieldIsStored(
            String value, int opt, int digits, int scale, int flags, String expected)
            throws CobolStopRunException {
        CobolNumericField field = display(digits, scale, flags, expected.replaceAll(".", "9"));
        assertEquals(0, decimal(value).getField(field, opt));
        assertEquals(expected, text(field));
    }

    @ParameterizedTest
    @CsvSource({
        "2300, 4, -2, 0, 23",
        "2350, 4, -2, 1, 24",
        "0.0012, 4, 4, 0, 12",
    })
    void scalingPositionsAreNotStoredInDisplayFields(
            String value, int digits, int scale, int opt, String expected)
            throws CobolStopRunException {
        CobolNumericField field = display(digits, scale, 0, "99");
        assertEquals(0, decimal(value).getField(field, opt));
        assertEquals(expected, text(field));
    }

    @ParameterizedTest
    @CsvSource({
        "12.34, 0, 5, 1, 1, 00123c",
        "-12.35, 1, 5, 1, 1, 00124d",
        "-12, 0, 3, 0, 0, 012f",
        "-1234, 0, 4, 0, 1, 01234d",
        "12345, 0, 4, 0, 1, 02345c",
        "12345, 0, 3, 0, 1, 345c",
        "0.5, 0, 4, 2, 1, 00050c",
    })
    void packedFieldIsStored(
            String value, int opt, int digits, int scale, int flags, String expected)
            throws CobolStopRunException {
        CobolNumericPackedField field = packed(digits, scale, flags, expected.replaceAll(".", "9"));
        assertEquals(0, decimal(value).getField(field, opt));
        assertEquals(expected, hex(field));
    }

    @ParameterizedTest
    @CsvSource({
        "0, 0, 1, 0",
        "1234, 0, 1, 1234",
        "-1234, 0, 1, -1234",
        "-1234, 4, 0, 1234",
        "12.99, 0, 1, 12",
        "12.99, 1, 1, 13",
        "12345, 4, 1, 2345",
        "-12345, 4, 1, -2345",
        "123456, 4, 1, 3456",
    })
    void binaryFieldIsStored(String value, int opt, int flags, long expected)
            throws CobolStopRunException {
        CobolNumericBinaryField field = binary(2, 4, 0, flags, 99);
        assertEquals(0, decimal(value).getField(field, opt));
        assertEquals(expected, field.getLongValue());
    }

    @Test
    void sizeErrorKeepsTheValue() throws CobolStopRunException {
        CobolNumericField displayField = display("12");
        assertEquals(SIZE_ERROR, new CobolDecimal(100).getField(displayField, KEEP));
        assertEquals("12", text(displayField));
        CobolNumericPackedField packedField = packed(3, 0, SIGN, "012c");
        assertEquals(SIZE_ERROR, new CobolDecimal(1000).getField(packedField, KEEP));
        assertEquals("012c", hex(packedField));
        assertEquals(0, new CobolDecimal(999).getField(packedField, KEEP));
        assertEquals("999c", hex(packedField));
    }

    @ParameterizedTest
    @CsvSource({"9999, false", "-9999, false", "10000, true", "-10000, true", "40000, true"})
    void sizeErrorOfBinaryFieldsIsDecidedByTheDigits(int value, boolean sizeError)
            throws CobolStopRunException {
        CobolNumericBinaryField field = binary(2, 4, 0, SIGN, 12);
        new CobolDecimal(value).getField(field, KEEP);
        // The generated code examines this exception code
        assertEquals(sizeError ? SIZE_ERROR : 0, CobolRuntimeException.getExceptionCode());
        assertEquals(sizeError ? 12 : value, field.getLongValue());
    }

    @Test
    void sizeErrorOfBinaryFieldsIsDecidedByTheSizeWithoutBinaryTruncate()
            throws CobolStopRunException {
        pushModule(false);
        CobolNumericBinaryField field = binary(2, 4, 0, SIGN, 12);
        new CobolDecimal(32767).getField(field, KEEP);
        assertEquals(32767, field.getLongValue());
        assertEquals(0, CobolRuntimeException.getExceptionCode());
        new CobolDecimal(32768).getField(field, KEEP);
        assertEquals(32767, field.getLongValue());
        assertEquals(SIZE_ERROR, CobolRuntimeException.getExceptionCode());
        // Without ON SIZE ERROR the low order bytes are stored
        new CobolDecimal(65536 + 5).getField(field, 0);
        assertEquals(5, field.getLongValue());
    }

    @Test
    void doubleFieldIsStored() throws CobolStopRunException {
        CobolNumericDoubleField field = doubleField(9);
        assertEquals(0, decimal("-1.25").getField(field, 0));
        assertEquals(-1.25, field.getDouble(), 1e-12);
        assertEquals(0, new CobolDecimal(new BigDecimal(12), -2).getDoubleField(field, 0));
        assertEquals(1200, field.getDouble(), 1e-12);
    }

    @Test
    void floatFieldIsNotSupported() {
        AbstractCobolField field = doubleField(0);
        field.getAttribute().setType(CobolFieldAttribute.COB_TYPE_NUMERIC_FLOAT);
        assertThrows(CobolRuntimeException.class, () -> new CobolDecimal(1).getField(field, 0));
    }

    @Test
    void editedFieldIsStoredThroughADisplayField() throws CobolStopRunException {
        CobolNumericEditedField field = edited("ZZ9.99-");
        assertEquals(0, decimal("-12.345").getField(field, ROUND));
        assertEquals(" 12.35-", text(field));
        new CobolDecimal(1000).getField(field, KEEP);
        assertEquals(" 12.35-", text(field));
        assertEquals(SIZE_ERROR, CobolRuntimeException.getExceptionCode());
    }

    @Test
    void divideStoresTheQuotientAndTheRemainder() throws CobolStopRunException {
        CobolNumericField quotient = display("000");
        CobolNumericField remainder = display(3, 0, SIGN, "000");
        assertEquals(0, display(3, 0, SIGN, "10p").divQuotient(display("7"), quotient, 0));
        assertEquals(0, remainder.divRemainder(0));
        assertEquals("014", text(quotient));
        assertEquals("00r", text(remainder));

        display("100").divQuotient(display("0"), quotient, 0);
        assertEquals("014", text(quotient));
        assertEquals(SIZE_ERROR, remainder.divRemainder(0));
        assertEquals("00r", text(remainder));
    }

    @Test
    void numByteMemcpyCopiesBetweenThePositions() {
        CobolDataStorage target = new CobolDataStorage("abcdef");
        CobolDecimal.numByteMemcpy(target, 1, new CobolDataStorage("12345"), 2, 3);
        assertArrayEquals("a345ef".getBytes(AbstractCobolField.charSetSJIS), target.getRefOfData());
    }
}
