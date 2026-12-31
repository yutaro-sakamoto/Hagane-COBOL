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

import java.nio.charset.StandardCharsets;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;

/** MOVE to USAGE DISPLAY fields. */
class CobolNumericFieldMoveTest {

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
        // digits, scale, flags, content of the source; digits, scale, flags, content of the result
        "3, 0, 0, 123, 5, 0, 0, 00123",
        "3, 0, 0, 123, 2, 0, 0, 23",
        "5, 2, 0, 12345, 5, 1, 0, 01234",
        "4, 1, 0, 1234, 6, 3, 0, 123400",
        "4, -2, 0, 23, 5, 0, 0, 02300",
        "4, 0, 0, 2345, 4, -2, 0, 23",
        "4, 4, 0, 12, 4, 4, 0, 0012",
        "2, 2, 0, 12, 2, 0, 0, 00",
        "3, 0, 1, 12s, 3, 0, 0, 123",
        "3, 0, 1, 12s, 3, 0, 1, 12s",
        "3, 0, 1, 12s, 3, 0, 3, 123-",
        "3, 0, 1, 12s, 3, 0, 5, q23",
        "3, 0, 1, 12s, 3, 0, 7, -123",
        "3, 0, 7, -123, 4, 0, 1, 012s",
        "3, 0, 3, 123-, 4, 0, 1, 012s",
        "3, 0, 5, q23, 4, 0, 1, 012s",
        "3, 0, 0, 123, 3, 0, 7, +123",
        "3, 0, 0, '1 3', 3, 0, 0, 103",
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
        CobolNumericField source = display(digits1, scale1, flags1, content1);
        CobolNumericField target =
                move(source, display(digits2, scale2, flags2, expected.replaceAll(".", "9")));
        assertEquals(expected, text(target));
        assertEquals(content1, text(source));
    }

    @ParameterizedTest
    @CsvSource({
        "5, 0, 1, 12345d, 5, 0, 1, 1234u",
        "4, 0, 1, 01234c, 5, 0, 1, 01234",
        "4, 0, 0, 01234f, 3, 0, 0, 234",
        "5, 2, 1, 12345d, 4, 1, 1, 123t",
        "3, 1, 1, 123c, 5, 2, 7, +01230",
    })
    void packedIsAlignedByTheDecimalPoint(
            int digits1,
            int scale1,
            int flags1,
            String content1,
            int digits2,
            int scale2,
            int flags2,
            String expected) {
        CobolNumericField target = display(digits2, scale2, flags2, expected.replaceAll(".", "9"));
        assertEquals(expected, text(move(packed(digits1, scale1, flags1, content1), target)));
    }

    @ParameterizedTest
    @CsvSource({
        "123, 0, 5, 0, 1, 00123",
        "-123, 0, 5, 0, 1, 0012s",
        "-123, 1, 4, 2, 7, -1230",
        "0, 0, 3, 0, 1, 000",
        "987654321, 0, 4, 0, 0, 4321",
    })
    void binaryIsAlignedByTheDecimalPoint(
            long value, int scale1, int digits2, int scale2, int flags2, String expected) {
        CobolNumericField target = display(digits2, scale2, flags2, expected.replaceAll(".", "9"));
        assertEquals(expected, text(move(binary(4, 9, scale1, SIGN, value), target)));
    }

    @ParameterizedTest
    @CsvSource({
        // size, digits, scale, flags, value of the source; digits, scale, flags, result
        "2, 4, 0, 1, -5, 3, 0, 0, 005",
        "4, 6, 2, 1, -123456, 6, 2, 0, 123456",
        "8, 18, 0, 1, -123456789012345678, 18, 0, 0, 123456789012345678",
        "8, 18, 0, 1, -9223372036854775808, 19, 0, 0, 9223372036854775808",
        "8, 18, 0, 1, -9223372036854775808, 19, 0, 7, -9223372036854775808",
    })
    void signOfABinaryIsDroppedOnlyByAnUnsignedField(
            int size,
            int digits1,
            int scale1,
            int flags1,
            long value,
            int digits2,
            int scale2,
            int flags2,
            String expected) {
        CobolNumericField target = display(digits2, scale2, flags2, expected.replaceAll(".", "9"));
        assertEquals(expected, text(move(binary(size, digits1, scale1, flags1, value), target)));
    }

    @ParameterizedTest
    @CsvSource({
        // size and value of the source with the highest bit set, result
        "1, 200, 200",
        "2, 40000, 40000",
        "4, 4000000000, 4000000000",
        "8, -1, 18446744073709551615",
    })
    void unsignedBinaryWithTheHighestBitIsPositive(int size, long value, String expected) {
        int digits = expected.length();
        String nines = expected.replaceAll(".", "9");
        AbstractCobolField source = binary(size, digits, 0, 0, value);
        assertEquals(expected, text(move(source, display(nines))));
        assertEquals("+" + expected, text(move(source, display(digits, 0, 7, "+" + nines))));
    }

    @ParameterizedTest
    @CsvSource({
        "123, 5, 0, 0, 00123",
        "'  123', 5, 0, 0, 00123",
        "'12 ', 5, 0, 0, 00012",
        "'     ', 5, 0, 0, 00000",
        "1234, 2, 0, 0, 34",
        "-123, 4, 0, 1, 012s",
        "+123, 4, 0, 1, 0123",
        "-123, 4, 0, 3, 0123-",
        "12.34, 4, 2, 0, 1234",
        "12.34, 4, 1, 0, 0123",
        "12.34, 6, 3, 0, 012340",
        "9 12.3, 3, 1, 0, 123",
        "1X2, 3, 0, 1, 000",
        "1.2.3, 4, 2, 0, 0000",
    })
    void alphanumericIsConvertedToANumber(
            String source, int digits, int scale, int flags, String expected) {
        CobolNumericField target = display(digits, scale, flags, expected.replaceAll(".", "9"));
        assertEquals(expected, text(move(alphanumeric(source), target)));
    }

    @ParameterizedTest
    @CsvSource({
        // picture, value moved to the edited field, target
        "'Z,ZZ9.99-', 12345v, 7, 3, 1, 123456p",
        "ZZ9CR, 00012s, 3, 0, 1, 12s",
        "ZZ9CR, 000123, 3, 0, 1, 123",
        "ZZ9, 000012, 3, 0, 0, 012",
    })
    void numericEditedIsDeEdited(
            String picture, String value, int digits, int scale, int flags, String expected) {
        int sourceScale = picture.indexOf('.') < 0 ? 0 : 2;
        CobolNumericEditedField source =
                move(display(6, sourceScale, SIGN, value), edited(picture));
        CobolNumericField target = display(digits, scale, flags, expected.replaceAll(".", "9"));
        assertEquals(expected, text(move(source, target)));
    }

    @ParameterizedTest
    @CsvSource({
        // picture without a decimal point character, content, target
        "ZZV99, 1234, 5, 2, 01234",
        "99PP, 23, 5, 0, 02300",
        "PP99, 12, 4, 4, 0012",
        "**9, *12, 3, 0, 012",
        "ZZ0, 120, 3, 0, 120",
    })
    void scaleOfNumericEditedIsTakenFromThePicture(
            String picture, String content, int digits, int scale, String expected) {
        CobolNumericEditedField source = edited(picture);
        source.getDataStorage().memcpy(content.getBytes(StandardCharsets.US_ASCII));
        CobolNumericField target = display(digits, scale, 0, expected.replaceAll(".", "9"));
        assertEquals(expected, text(move(source, target)));
    }

    @Test
    void numericEditedIsDeEditedWithTheDecimalPointOfTheModule() {
        pushModule(true, ',', '$');
        CobolNumericEditedField source = edited("9.999,99");
        source.getDataStorage().memcpy("1.234,56".getBytes(StandardCharsets.US_ASCII));
        assertEquals("123456", text(move(source, display(6, 2, 0, "999999"))));
    }

    @Test
    void groupIsMovedAsCharacters() {
        assertEquals("AB   ", text(move(group("AB"), display("99999"))));
    }

    @Test
    void figurativeConstantsFillTheField() {
        assertEquals("00000", text(move(all("0"), display("99999"))));
        // ALL "12" is repeated to 18 digits, of which the last ones are stored
        assertEquals("21212", text(move(all("12"), display("00000"))));
    }

    @Test
    void moveToAnEmptyFieldDoesNothing() {
        CobolNumericField target = display("12");
        target.setSize(0);
        target.moveFrom(display("34"));
        assertEquals("12", text(target));
    }

    @Test
    void moveOfAnUnsupportedTypeIsRejected() {
        AbstractCobolField source = display("1");
        source.getAttribute().setType(CobolFieldAttribute.COB_TYPE_BOOLEAN);
        assertThrows(CobolRuntimeException.class, () -> display("12").moveFrom(source));
    }

    @Test
    void moveOfAnIntStoresItsDigits() {
        CobolNumericField field = display(5, 0, SIGN, "99999");
        field.moveFrom(-123);
        assertEquals("0012s", text(field));
        field.moveFrom(1234567);
        assertEquals("34567", text(field));
        CobolNumericField unsigned = display("999");
        unsigned.moveFrom(-12);
        assertEquals("012", text(unsigned));
    }

    @Test
    void moveOfCharactersReplacesTheContent() {
        CobolNumericField field = display("999");
        field.moveFrom("012");
        assertEquals(12, field.getInt());
        field.moveFrom("345".getBytes(StandardCharsets.US_ASCII));
        assertEquals(345, field.getInt());
    }
}
