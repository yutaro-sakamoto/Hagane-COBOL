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

/** USAGE COMP and COMP-5 fields, which are stored in big endian. */
class CobolNumericBinaryFieldTest {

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
        "1, 2, 12, 0c",
        "1, 2, -12, f4",
        "2, 4, 1234, 04d2",
        "2, 4, -1234, fb2e",
        "4, 9, 123456789, 075bcd15",
        "4, 9, -123456789, f8a432eb",
        "8, 18, 123456789012345678, 01b69b4ba630f34e",
        "8, 18, -1, ffffffffffffffff",
    })
    void valueIsStoredInTheSizeOfTheField(int size, int digits, long value, String expected) {
        CobolNumericBinaryField field = binary(size, digits, 0, SIGN, value);
        assertEquals(expected, hex(field));
        assertEquals(value, field.getLongValue());
        assertEquals(Long.signum(value), field.getSign());
        assertEquals(0, BigDecimal.valueOf(value).compareTo(field.getDecimal().getValue()));
    }

    @Test
    void signOfZeroIsZero() {
        assertEquals(0, binary(4, 9, 0, SIGN, 0).getSign());
    }

    @ParameterizedTest
    @CsvSource({
        "4, 0, 1, 12, +0012",
        "4, 0, 1, -12, -0012",
        "4, 2, 1, -1234, -12.34",
        "4, 0, 0, 12, 0012",
    })
    void getStringShowsAllTheDigits(int digits, int scale, int flags, long value, String expected) {
        assertEquals(expected, binary(2, digits, scale, flags, value).getString());
    }

    @Test
    void getLongReadsTheWholeField() {
        assertEquals(1234, binary(2, 4, 0, SIGN, 1234).getLong());
        assertEquals(1234, binary(4, 9, 0, 0, 1234).getLong());
        assertEquals(-1234567890123L, binary(8, 18, 0, SIGN, -1234567890123L).getLong());
        assertEquals(65535, binary(2, 4, 0, 0, 65535).getLong());
    }

    @Test
    void getIntTruncatesTheFraction() {
        assertEquals(-12, binary(4, 9, 2, SIGN, -1299).getInt());
    }

    @Test
    void getDecimalHasTheScaleOfTheField() {
        CobolDecimal decimal = binary(4, 9, 2, SIGN, -1234).getDecimal();
        assertEquals(new BigDecimal(-1234), decimal.getValue());
        assertEquals(2, decimal.getScale());
    }

    @ParameterizedTest
    @CsvSource({
        // digits, scale, flags, content of the source; digits, scale, flags, value of the result
        "3, 0, 0, 123, 4, 0, 1, 123",
        "3, 0, 1, 12s, 4, 0, 1, -123",
        "3, 0, 1, 12s, 4, 0, 0, 123",
        "3, 0, 7, -123, 4, 0, 1, -123",
        "3, 0, 5, q23, 4, 0, 1, -123",
        "3, 0, 3, 123-, 4, 0, 1, -123",
        "4, 2, 0, 1234, 4, 1, 1, 123",
        "4, 1, 0, 1234, 9, 3, 1, 123400",
        "4, -2, 0, 23, 4, 0, 1, 2300",
        "6, 0, 0, 123456, 4, 0, 1, 3456",
        "6, 0, 1, 12345v, 4, 0, 1, -3456",
    })
    void displayIsAlignedAndTruncatedToTheDigits(
            int digits1,
            int scale1,
            int flags1,
            String content1,
            int digits2,
            int scale2,
            int flags2,
            long expected) {
        CobolNumericField source = display(digits1, scale1, flags1, content1);
        CobolNumericBinaryField target = binary(4, digits2, scale2, flags2, 99);
        assertEquals(expected, move(source, target).getLongValue());
        assertEquals(content1, text(source));
    }

    @Test
    void valueIsNotTruncatedToTheDigitsWithoutBinaryTruncate() {
        int comp5 = SIGN | CobolFieldAttribute.COB_FLAG_REAL_BINARY;
        assertEquals(12345, move(display("12345"), binary(2, 4, 0, comp5, 0)).getLongValue());
        assertEquals(2345, move(display("12345"), binary(2, 4, 0, SIGN, 0)).getLongValue());
        pushModule(false);
        assertEquals(12345, move(display("12345"), binary(2, 4, 0, SIGN, 0)).getLongValue());
    }

    @Test
    void otherTypesAreConverted() {
        assertEquals(-123, moveToBinary(packed(3, 0, SIGN, "123d")));
        assertEquals(-123, moveToBinary(binary(2, 4, 0, SIGN, -123)));
        assertEquals(-123, moveToBinary(alphanumeric("-123")));
        assertEquals(-123, moveToBinary(doubleField(-123.75)));
        assertEquals(-123, moveToBinary(move(display(3, 0, SIGN, "12s"), edited("ZZ9-"))));
        assertEquals(333333333, moveToBinary(all("3")));
        assertEquals(0x41424344, moveToBinary(group("ABCD")));
    }

    private static long moveToBinary(AbstractCobolField source) {
        return move(source, binary(4, 9, 0, SIGN, 99)).getLongValue();
    }

    @Test
    void moveOfAnUnsupportedTypeIsRejected() {
        AbstractCobolField source = display("1");
        source.getAttribute().setType(CobolFieldAttribute.COB_TYPE_BOOLEAN);
        assertThrows(CobolRuntimeException.class, () -> moveToBinary(source));
    }

    @Test
    void moveToAnEmptyFieldDoesNothing() {
        CobolNumericBinaryField target = binary(2, 4, 0, SIGN, 12);
        target.setSize(0);
        target.moveFrom(display("34"));
        target.setSize(2);
        assertEquals(12, target.getLongValue());
    }

    @Test
    void setIntAndSetLongStoreTheNumber() {
        CobolNumericBinaryField field = binary(8, 18, 0, SIGN, 0);
        field.setInt(-5);
        assertEquals(-5, field.getLongValue());
        CobolNumericField displayField = display(12, 0, SIGN, "000000000000");
        displayField.setLong(-123456789012L);
        assertEquals("12345678901r", text(displayField));
    }

    @Test
    void integersAreAddedAndSubtracted() throws CobolStopRunException {
        CobolNumericBinaryField field = binary(4, 6, 2, SIGN, 150);
        assertEquals(0, field.addInt(2));
        assertEquals(350, field.getLongValue());
        assertEquals(0, field.subInt(10));
        assertEquals(-650, field.getLongValue());
        assertEquals(0, field.addInt(0));
        assertEquals(0, field.subInt(0));
        assertEquals(-650, field.getLongValue());
    }

    @Test
    void addPackedIntIsRejected() {
        assertThrows(CobolRuntimeException.class, () -> binary(2, 4, 0, SIGN, 1).addPackedInt(1));
    }
}
