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

import java.io.ByteArrayOutputStream;
import java.io.PrintStream;
import java.math.BigDecimal;
import java.util.stream.Stream;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.MethodSource;
import org.junit.jupiter.params.provider.ValueSource;

/** Tests of the operations which AbstractCobolField provides to the fields of all categories. */
class AbstractCobolFieldTest {
    private static final int SEPARATE_SIGN = SIGN | SEPARATE;

    private PrintStream originalErr;
    private boolean originalNibble;

    @BeforeEach
    void setUp() {
        originalErr = System.err;
        originalNibble = CobolUtil.nibbleCForUnsigned;
        TextFieldFixtures.useModule(0, null);
    }

    @AfterEach
    void restore() {
        System.setErr(originalErr);
        CobolUtil.nibbleCForUnsigned = originalNibble;
        CobolRuntimeException.resetThreadState();
        CobolDecimal.resetThreadState();
        resetModule();
    }

    @Test
    void attachDataStorageReplacesTheStorageAndReturnsTheField() {
        AbstractCobolField field =
                CobolFieldFactory.makeCobolField(
                        3,
                        new CobolDataStorage("ABC"),
                        new CobolFieldAttribute(
                                CobolFieldAttribute.COB_TYPE_ALPHANUMERIC, 0, 0, 0, null));
        CobolDataStorage storage = new CobolDataStorage("XYZ");

        assertSame(field, field.attachDataStorage(storage));
        assertSame(storage, field.getDataStorage());
        assertEquals("XYZ", field.getString());
    }

    @Test
    void propertiesCanBeReplaced() {
        AbstractCobolField f = alnum("ABC");
        assertFalse(f.isOmitted());
        f.setDataStorage(new CobolDataStorage("XY"));
        f.setSize(2);
        assertEquals("XY", f.toString());
        CobolFieldAttribute attribute = new CobolFieldAttribute(0x21, 0, 0, JUSTIFIED, null);
        f.setAttribute(attribute);
        assertSame(attribute, f.getAttribute());
        f.moveFrom(alnum("Z"));
        assertEquals(" Z", str(f));
        f.setDataStorage(null);
        assertTrue(f.isOmitted());
    }

    @Test
    void separateSignIsExcludedFromTheDigits() {
        AbstractCobolField trailing = display("123-", 0, SEPARATE_SIGN);
        assertEquals(3, trailing.getFieldSize());
        assertEquals(0, trailing.getFirstDataIndex());
        AbstractCobolField leading = display("-123", 0, SEPARATE_SIGN | LEADING);
        assertEquals(3, leading.getFieldSize());
        assertEquals(1, leading.getFirstDataIndex());
        AbstractCobolField overpunched = display("q23", 0, SIGN | LEADING);
        assertEquals(3, overpunched.getFieldSize());
        assertEquals(0, overpunched.getFirstDataIndex());
    }

    @ParameterizedTest
    @CsvSource({
        "123,0,0,123",
        "123,2,0,1.23",
        "12s,1,1,-12.3",
        "123,0,1,123",
        "q23,0,5,-123",
        "123-,0,3,-123",
        "123+,0,3,123",
        "-123,2,7,-1.23",
        "+123,0,7,123"
    })
    void displayDigitsAreConvertedToADecimal(
            String data, int scale, int flags, BigDecimal expected) {
        CobolDecimal decimal = display(data, scale, flags).getDecimal();
        assertEquals(scale, decimal.getScale());
        assertEquals(expected, decimal.getValue().movePointLeft(scale));
    }

    @Test
    void highAndLowValuesAreOutOfTheRangeOfTheDigits() {
        // the same as cob_decimal_set_display of opensource COBOL
        AbstractCobolField high = field(0x10, bytes(0xFF, 0xFF), 2, 1, 0);
        assertEquals(BigDecimal.valueOf(100), high.getDecimal().getValue());
        assertEquals(1, high.getDecimal().getScale());
        AbstractCobolField low = field(0x10, new byte[2], 2, 1, 0);
        assertEquals(BigDecimal.valueOf(-100), low.getDecimal().getValue());
        assertEquals(1, low.getDecimal().getScale());
    }

    @Test
    void textIsReadAsANumber() {
        AbstractCobolField f = alnum("0123");
        assertEquals(123, f.getInt());
        assertEquals(12, f.getInt(3));
        assertEquals(BigDecimal.valueOf(123), f.getDecimal().getValue());
        assertEquals(1234567890123L, alnum("1234567890123").getLong());
        assertEquals(12.5, alnum("12.5").getDouble());
        assertEquals(0.0, alnum("ABC").getDouble());
        assertEquals(20, alnum("1:").getInt(2));
    }

    @Test
    void editedNumberIsReadAsAnInteger() {
        AbstractCobolField f = edited(0x24, 4, 'Z', 3, '-', 1);
        f.moveFrom(display("04r", 0, SIGN));
        assertEquals(" 42-", str(f));
        assertEquals(-42, f.getInt());
        assertEquals(-42L, f.getLong());
    }

    @Test
    void integersAreStored() {
        AbstractCobolField f = display("00000", 2, SIGN);
        f.setInt(123);
        assertEquals("12300", str(f));
        f.setInt(-4);
        assertEquals("0040p", str(f));
        f.setInt(new CobolDataStorage(bytes(0, 0, 0, 5)));
        assertEquals("00500", str(f));
        AbstractCobolField large = display("0000000000000", 0, 0);
        large.setLong(12345678901L);
        assertEquals("0012345678901", str(large));
    }

    @ParameterizedTest
    @CsvSource({"12.5,01250", "-12.5,0125p", "0,00000", "1234,23400", "0.001,00000"})
    void doubleIsStoredInADisplayItem(double value, String expected) {
        AbstractCobolField f = display("99999", 2, SIGN);
        f.moveFrom(value);
        assertEquals(expected, str(f));
    }

    @Test
    void bytesAndStringsAreStoredAsAlphanumericData() {
        AbstractCobolField f = alnum("#####");
        f.memcpy(sjis("ABCD"), 2);
        assertEquals("AB   ", str(f));
        f.memcpy(sjis("ABCD"));
        assertEquals("ABCD ", str(f));
        f.memcpy("日本", 2);
        assertEquals("日   ", str(f));
        f.memcpy("日本");
        assertEquals("日本 ", str(f));
        AbstractCobolField number = display("0000", 0, 0);
        number.memcpy("12");
        assertEquals("0012", str(number));
        f.hankakuMoveFrom(alnum("X"));
        assertEquals("X    ", str(f));
    }

    @ParameterizedTest
    @CsvSource({"'AB  ',AB", "' A B',' A B'", "'   ',''"})
    void fieldToStringRemovesTrailingSpaces(String data, String expected) {
        assertEquals(expected, alnum(data).fieldToString());
        assertEquals(expected, field(0x21, sjis(data + "\0\0"), 0, 0, 0).fieldToString());
    }

    @Test
    void allLiteralIsMovedToNumericItems() {
        AbstractCobolField f = display("000", 0, 0);
        f.moveFrom(all("12"));
        // ALL "12" is regarded as 121212121212121212
        assertEquals("212", str(f));
    }

    @Test
    void additionAndSubtractionAlignTheDecimalPoint() throws CobolStopRunException {
        AbstractCobolField f = display("0100", 2, SIGN);
        assertEquals(0, f.add(display("25", 1, 0), 0));
        assertEquals("0350", str(f));
        assertEquals(0, f.sub(display("5", 0, 0), 0));
        assertEquals("015p", str(f));
    }

    @Test
    void integersAreAddedToAndSubtractedFromBinary() throws CobolStopRunException {
        AbstractCobolField f = binary(4, 1, 100);
        assertEquals(0, f.addInt(5));
        assertEquals(150, f.getDataStorage().intValue());
        assertEquals(0, f.subInt(20));
        assertEquals(-50, f.getDataStorage().intValue());
        assertEquals(0, f.addInt(0));
        assertEquals(0, f.subInt(0));
        assertEquals(-50, f.getDataStorage().intValue());
        AbstractCobolField large = field(0x11, new byte[8], 18, 0, SIGN);
        assertEquals(0, large.subInt(Integer.MIN_VALUE));
        assertEquals(2147483648L, large.getDataStorage().longValue());
    }

    @ParameterizedTest
    @CsvSource({"17,5,0,003,002", "10,3,1,033,001", "2,4,0,000,002"})
    void quotientAndRemainderAreStored(
            String dividend, String divisor, int scale, String quotient, String remainder)
            throws CobolStopRunException {
        AbstractCobolField q = display("999", scale, 0);
        AbstractCobolField r = display("999", scale, 0);
        assertEquals(0, display(dividend, 0, 0).divQuotient(display(divisor, 0, 0), q, 0));
        assertEquals(0, r.divRemainder(0));
        assertEquals(quotient, str(q));
        assertEquals(remainder, str(r));
    }

    @Test
    void divisionByZeroKeepsTheQuotientAndTheRemainder() throws CobolStopRunException {
        AbstractCobolField q = display("999", 0, 0);
        AbstractCobolField r = display("888", 0, 0);
        display("17", 0, 0).divQuotient(display("0", 0, 0), q, 0);
        assertNotEquals(0, r.divRemainder(0));
        assertEquals("999", str(q));
        assertEquals("888", str(r));
    }

    static Stream<Arguments> numericClasses() {
        return Stream.of(
                Arguments.of("X digits", alnum("0123"), true),
                Arguments.of("X with a space", alnum("12 "), false),
                Arguments.of("9(3)", display("123", 0, 0), true),
                Arguments.of("9(3) with a letter", display("1A3", 0, 0), false),
                Arguments.of("unsigned with an overpunch", display("12s", 0, 0), false),
                Arguments.of("signed with an overpunch", display("12s", 0, SIGN), true),
                Arguments.of("signed with a space", display("1 s", 0, SIGN), false),
                Arguments.of("trailing separate", display("12-", 0, SEPARATE_SIGN), true),
                Arguments.of("leading separate", display("+12", 0, SEPARATE_SIGN | LEADING), true),
                Arguments.of("binary", binary(4, 0, 1), true),
                Arguments.of("double", field(0x14, new byte[8], 0, 0, SIGN), true),
                Arguments.of("packed +", packed(3, 0, SIGN, 0x12, 0x3C), true),
                Arguments.of("packed -", packed(3, 0, SIGN, 0x12, 0x3D), true),
                Arguments.of("packed unsigned", packed(3, 0, 0, 0x12, 0x3F), true),
                Arguments.of("packed high digit", packed(3, 0, 0, 0xA2, 0x3F), false),
                Arguments.of("packed low digit", packed(3, 0, 0, 0x1B, 0x3F), false),
                Arguments.of("packed last digit", packed(3, 0, 0, 0x12, 0xAF), false),
                Arguments.of("packed invalid sign", packed(3, 0, SIGN, 0x12, 0x33), false),
                Arguments.of("packed - in unsigned", packed(3, 0, 0, 0x12, 0x3D), false));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("numericClasses")
    void numericClassCondition(String name, AbstractCobolField f, boolean expected) {
        byte[] before = raw(f);
        assertEquals(expected, f.isNumeric());
        assertArrayEquals(before, raw(f));
    }

    @Test
    void nibbleCOfUnsignedPackedIsNumericOnlyWhenItIsConfigured() {
        AbstractCobolField f = packed(3, 0, 0, 0x12, 0x3C);
        CobolUtil.nibbleCForUnsigned = false;
        assertFalse(f.isNumeric());
        CobolUtil.nibbleCForUnsigned = true;
        assertTrue(f.isNumeric());
        assertFalse(packed(3, 0, 0, 0x12, 0x3D).isNumeric());
    }

    @ParameterizedTest
    @CsvSource({
        "'Ab c',true,false,false",
        "'AB C',true,true,false",
        "'ab c',true,false,true",
        "'    ',true,true,true",
        "'AB1',false,false,false",
        "'ab-',false,false,false"
    })
    void alphabeticClassConditions(String data, boolean alpha, boolean upper, boolean lower) {
        AbstractCobolField f = alnum(data);
        assertEquals(alpha, f.isAlpha());
        assertEquals(upper, f.isUpper());
        assertEquals(lower, f.isLower());
    }

    private static String errorOutputOf(StopRun action) {
        ByteArrayOutputStream err = new ByteArrayOutputStream();
        System.setErr(new PrintStream(err, true));
        CobolStopRunException e = assertThrows(CobolStopRunException.class, action::run);
        assertEquals(1, e.getReturnCode());
        return new String(err.toByteArray(), SJIS);
    }

    private interface StopRun {
        void run() throws CobolStopRunException;
    }

    @Test
    void checkNumericStopsTheRunWhenTheDataIsNotNumeric() throws CobolStopRunException {
        display("123", 0, 0).checkNumeric(sjis("項目"));
        String message = errorOutputOf(() -> display("1A3", 0, 0).checkNumeric(sjis("項目")));
        assertTrue(message.contains("libcobj: '項目' not numeric: '1A3'"), message);
    }

    @ParameterizedTest
    @ValueSource(ints = {0x10, 0x11, 0x12, 0x14, 0x24})
    void checkMoveStrNumStopsTheRunWhenTextIsNotNumeric(int type) throws CobolStopRunException {
        AbstractCobolField dst = field(type, new byte[8], 8, 0, 0);
        alnum("0129").checkMoveStrNum(dst);
        for (String text : new String[] {"12A", "1/2"}) {
            String message = errorOutputOf(() -> alnum(text).checkMoveStrNum(dst));
            assertTrue(message.contains("Numeric value is expected"), message);
        }
    }

    @Test
    void checkMoveStrNumIgnoresOtherCategories() {
        assertDoesNotThrow(() -> alnum("ABC").checkMoveStrNum(alnum("X")));
        assertDoesNotThrow(() -> group("ABC").checkMoveStrNum(display("1", 0, 0)));
    }

    @Test
    void signOfItemsWithoutSignIsNotChanged() {
        AbstractCobolField f = alnum("ABC");
        assertEquals(0, f.getSign());
        f.putSign(-1);
        f.realPutSign(-1);
        assertEquals(0, f.realGetSign());
        assertEquals("ABC", str(f));
    }

    @ParameterizedTest
    @CsvSource({
        "123,1,1,123,12s",
        "12s,1,-1,123,12s",
        "'12 ',1,1,120,12p",
        "q23,5,-1,123,q23",
        "12+,3,1,12+,12-",
        "12-,3,-1,12-,12-",
        "-12,7,-1,-12,-12"
    })
    void realGetSignRemovesAndRealPutSignRestoresTheOverpunch(
            String data, int flags, int sign, String digits, String negative) {
        AbstractCobolField f = display(data, 0, flags);
        assertEquals(sign, f.realGetSign());
        assertEquals(digits, str(f));
        f.realPutSign(-1);
        assertEquals(negative, str(f));
    }

    @Test
    void ebcdicOverpunchIsRemovedAndRestored() {
        TextFieldFixtures.useModule(1, null);
        String positive = "{ABCDEFGHI";
        String negative = "}JKLMNOPQR";
        for (int i = 0; i < 10; ++i) {
            assertEbcdicSign(1, "1" + positive.charAt(i), "1" + i);
            assertEbcdicSign(-1, "1" + negative.charAt(i), "1" + i);
        }
    }

    private static void assertEbcdicSign(int sign, String data, String digits) {
        AbstractCobolField f = display(data, 0, SIGN);
        assertEquals(sign, f.realGetSign());
        assertEquals(digits, str(f));
        f.realPutSign(sign);
        assertEquals(data, str(f));
    }

    @Test
    void signNibbleOfPackedIsReadAndWritten() {
        AbstractCobolField f = packed(3, 0, SIGN, 0x12, 0x3C);
        assertEquals(1, f.realGetSign());
        f.realPutSign(-1);
        assertArrayEquals(bytes(0x12, 0x3D), raw(f));
        assertEquals(-1, f.realGetSign());
        f.realPutSign(1);
        assertArrayEquals(bytes(0x12, 0x3C), raw(f));
    }
}
