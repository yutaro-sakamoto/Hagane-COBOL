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

/** Reading, arithmetic and comparison of USAGE DISPLAY fields. */
class CobolNumericFieldTest {
    private static final int KEEP = CobolDecimal.COB_STORE_KEEP_ON_OVERFLOW;

    @BeforeEach
    void setUp() {
        pushModule(true);
    }

    @AfterEach
    void tearDown() {
        resetThreadState();
    }

    // The expected values are those of tests/misc.src/display-numeric.at.
    @ParameterizedTest
    @CsvSource({
        // digits, scale, flags, content, string
        "2, 0, 0, 23, 23",
        "2, 0, 1, 23, +23",
        "2, 0, 1, 2s, -23",
        "2, 0, 3, 23+, +23",
        "2, 0, 3, 23-, -23",
        "2, 0, 5, r3, -23",
        "2, 0, 7, +23, +23",
        "2, 0, 7, -23, -23",
        "4, 2, 0, 2345, 23.45",
        "4, 2, 1, 234u, -23.45",
        "4, 2, 3, 2345-, -23.45",
        "4, 2, 5, r345, -23.45",
        "4, 2, 7, -2345, -23.45",
        "4, -2, 0, 23, 2300",
        "4, -2, 1, 2s, -2300",
        "4, -2, 7, -23, -2300",
        "3, 3, 0, 023, .023",
        "3, 3, 1, 02s, -.023",
        "3, 3, 5, p23, -.023",
        "3, 3, 7, +023, +.023",
        "3, 3, 0, 23, .023",
        "4, 4, 1, 2s, -.0023",
    })
    void getStringShowsTheSignAndTheDecimalPoint(
            int digits, int scale, int flags, String content, String expected) {
        assertEquals(expected, display(digits, scale, flags, content).getString());
    }

    @Test
    void getStringUsesTheDecimalPointOfTheModule() {
        pushModule(true, ',', '$');
        assertEquals("23,45", display(4, 2, 0, "2345").getString());
        assertEquals(",023", display(3, 3, 0, "023").getString());
    }

    @ParameterizedTest
    @CsvSource({
        "3, 0, 0, 123, 123",
        "3, 0, 0, 000, 0",
        "3, 0, 1, 12s, -123",
        "3, 0, 3, 123-, -123",
        "3, 0, 5, q23, -123",
        "3, 0, 7, -123, -123",
        "4, 2, 1, 1299, 12",
        "4, 2, 1, 129y, -12",
        "4, -2, 0, 23, 2300",
        "4, -2, 1, 2s, -2300",
        "3, 3, 0, 123, 0",
    })
    void getIntTruncatesTheFraction(
            int digits, int scale, int flags, String content, int expected) {
        CobolNumericField field = display(digits, scale, flags, content);
        assertEquals(expected, field.getInt());
        assertEquals(content, text(field));
    }

    @ParameterizedTest
    @CsvSource({
        "12, 0, 0, 123456789012, 123456789012",
        "5, 2, 0, 00123, 1",
        "4, -2, 0, 23, 2300",
        "5, 0, 1, 00000, 0",
    })
    void getLongReadsDigitsWithoutSignCharacters(
            int digits, int scale, int flags, String content, long expected) {
        assertEquals(expected, display(digits, scale, flags, content).getLong());
    }

    @ParameterizedTest
    @CsvSource({
        // flags, content, sign, content after putSign(-1), content after putSign(1)
        "0, 12, 0, 12, 12",
        "1, 12, 1, 1r, 12",
        "1, 1r, -1, 1r, 12",
        "3, 12+, 1, 12-, 12+",
        "3, 12-, -1, 12-, 12+",
        "5, 12, 1, q2, 12",
        "5, q2, -1, q2, 12",
        "7, +12, 1, -12, +12",
        "7, -12, -1, -12, +12",
    })
    void signIsReadAndWrittenAtThePositionOfTheSignClause(
            int flags, String content, int sign, String negative, String positive) {
        CobolNumericField field = display(2, 0, flags, content);
        assertEquals(sign, field.getSign());
        field.putSign(-1);
        assertEquals(negative, text(field));
        field.putSign(1);
        assertEquals(positive, text(field));
    }

    @ParameterizedTest
    @CsvSource({
        // digits, scale, flags, content, addend, result
        "3, 0, 0, 123, 7, 130",
        "3, 0, 0, 199, 1, 200",
        "3, 0, 0, 123, 0, 123",
        "3, 0, 1, 12s, 23, 10p",
        "3, 0, 1, 12s, 123, 000",
        "3, 0, 1, 12s, 200, 077",
        "3, 0, 1, 12s, -7, 13p",
        "3, 0, 1, 123, -200, 07w",
        "3, 0, 1, 123, -999, 87v",
        "3, 0, 3, 123-, 200, 077+",
        "3, 0, 5, q23, -800, 'y23'",
        "3, 0, 5, q99, -1, 'r00'",
        "3, 0, 5, q00, 1, 'p99'",
        "3, 0, 5, q23, 200, '077'",
        "3, 0, 7, -123, 200, +077",
        "3, 0, 7, +123, -123, +000",
        "4, 2, 1, 1234, 5, 1734",
        "4, 2, 1, 1234, -20, 076v",
        "4, 2, 1, 005p, 1, 0050",
        "4, -2, 0, 23, 200, 25",
        "4, -2, 0, 23, 99, 23",
        "12, -10, 0, 23, 2147483647, 23",
        "2, 0, 1, 50, -100, 5p",
        "2, 0, 0, 05, -7, 02",
    })
    void addIntAddsWithinTheSizeOfTheField(
            int digits, int scale, int flags, String content, int n, String expected) {
        CobolNumericField field = display(digits, scale, flags, content);
        assertEquals(0, field.addInt(n));
        assertEquals(expected, text(field));
        assertEquals(0, CobolRuntimeException.getExceptionCode());
    }

    @ParameterizedTest
    @CsvSource({
        "3, 0, 1, 123, 23, 100",
        "3, 0, 1, 123, 0, 123",
        "3, 0, 1, 123, 200, 07w",
        "3, 0, 1, 12s, -200, 077",
        "10, 0, 1, 0000000000, -2147483648, 2147483648",
    })
    void subIntSubtracts(int digits, int scale, int flags, String content, int n, String expected) {
        CobolNumericField field = display(digits, scale, flags, content);
        assertEquals(0, field.subInt(n));
        assertEquals(expected, text(field));
    }

    // ADD and SUBTRACT without ON SIZE ERROR (tests/misc.src/add-subtract-truncate.at)
    @ParameterizedTest
    @CsvSource({
        // content, addend, result without binary-truncate
        "999, 1, 000",
        "999, 1000, 999",
        "998, 5, 003",
        "99y, -1, 000",
        "99y, -5, 00t",
        "001, -1002, 00q",
        "001, -2000, 99y",
        "000, -1000, 000",
    })
    void overflowOfAddIntKeepsTheValueOrTruncatesIt(String content, int n, String truncated) {
        CobolNumericField kept = display(3, 0, SIGN, content);
        assertEquals(SIZE_ERROR, kept.addInt(n));
        assertEquals(content, text(kept));

        pushModule(false);
        CobolRuntimeException.clearExceptionCode();
        CobolNumericField field = display(3, 0, SIGN, content);
        assertEquals(0, field.addInt(n));
        assertEquals(truncated, text(field));
        assertEquals(SIZE_ERROR, CobolRuntimeException.getExceptionCode());
    }

    @Test
    void overflowOfAnUnsignedFieldKeepsTheValue() {
        CobolNumericField field = display("99");
        assertEquals(SIZE_ERROR, field.addInt(1));
        assertEquals("99", text(field));
    }

    @Test
    void addOfIntegersHandlesTheSizeError() throws CobolStopRunException {
        CobolNumericField field = display(3, 0, SIGN, "998");
        assertEquals(0, field.add(display("1"), KEEP));
        assertEquals("999", text(field));
        assertEquals(SIZE_ERROR, field.add(packed(3, 0, SIGN, "001c"), KEEP));
        assertEquals("999", text(field));
        assertEquals(0, field.sub(binary(4, 9, 0, SIGN, 1000), KEEP));
        assertEquals("00q", text(field));
        assertEquals(SIZE_ERROR, field.sub(display("999"), KEEP));
        assertEquals("00q", text(field));
    }

    @Test
    void addOfFractionsAlignsTheDecimalPoint() throws CobolStopRunException {
        CobolNumericField field = display(5, 2, SIGN, "00150");
        assertEquals(0, field.add(display(3, 1, 0, "025"), 0));
        assertEquals("00400", text(field));
        assertEquals(0, field.sub(display(4, 3, 0, "9999"), 0));
        assertEquals("0059y", text(field));
        assertEquals(0, field.add(display("0000000001"), CobolDecimal.COB_STORE_ROUND));
        assertEquals("0049y", text(field));
        CobolNumericField integer = display("10");
        assertEquals(0, integer.sub(display("0000000003"), 0));
        assertEquals("07", text(integer));
    }

    @ParameterizedTest
    @CsvSource({
        // digits, scale, flags, content of each field, sign of the result
        "3, 0, 0, 123, 3, 0, 0, 123, 0",
        "3, 0, 0, 123, 3, 0, 0, 124, -1",
        "3, 0, 0, 123, 2, 0, 0, 99, 1",
        "3, 0, 0, 012, 2, 0, 0, 12, 0",
        "3, 1, 0, 120, 2, 0, 0, 12, 0",
        "3, 1, 0, 121, 2, 0, 0, 12, 1",
        "2, 0, 0, 12, 4, 2, 0, 1201, -1",
        "4, -2, 0, 12, 4, 0, 0, 1200, 0",
        "4, 4, 0, 12, 4, 4, 0, 0012, 0",
        "2, 0, 1, 1r, 2, 0, 1, 12, -1",
        "2, 0, 1, 12, 2, 0, 1, 1r, 1",
        "2, 0, 1, 1r, 2, 0, 1, 1s, 1",
        "2, 0, 1, 1r, 2, 0, 3, 12-, 0",
        "2, 0, 3, 12-, 2, 0, 5, q2, 0",
        "2, 0, 5, q2, 2, 0, 7, -12, 0",
        "2, 0, 7, -12, 2, 0, 1, 1r, 0",
        "2, 0, 7, +12, 2, 0, 3, 13+, -1",
        "2, 0, 3, 13+, 2, 0, 7, +12, 1",
        "2, 0, 1, 0q, 2, 0, 0, 00, -1",
        // minus zero is equal to zero, whatever the scale and the position of the sign
        "2, 0, 1, 0p, 2, 0, 0, 00, 0",
        "2, 0, 1, 0p, 2, 0, 1, 00, 0",
        "2, 0, 1, 0p, 2, 0, 1, 0p, 0",
        "4, 2, 1, 000p, 3, 1, 1, 000, 0",
        "2, 0, 3, 00-, 2, 0, 3, 00+, 0",
        "2, 0, 5, p0, 2, 0, 0, 00, 0",
        "2, 0, 7, -00, 2, 0, 7, +00, 0",
        "2, 0, 1, 0p, 2, 0, 0, 01, -1",
        "2, 0, 1, 0p, 2, 0, 1, 0q, 1",
    })
    void displayFieldsAreComparedByTheirNumericValues(
            int digits1,
            int scale1,
            int flags1,
            String content1,
            int digits2,
            int scale2,
            int flags2,
            String content2,
            int expected) {
        CobolNumericField x = display(digits1, scale1, flags1, content1);
        CobolNumericField y = display(digits2, scale2, flags2, content2);
        assertEquals(expected, Integer.signum(x.numericCompareTo(y)));
        assertEquals(-expected, Integer.signum(y.numericCompareTo(x)));
    }

    @Test
    void displayFieldIsComparedWithOtherUsages() {
        CobolNumericField field = display(4, 1, SIGN, "012u");
        assertEquals(0, field.numericCompareTo(packed(3, 1, SIGN, "125d")));
        assertTrue(field.numericCompareTo(binary(4, 9, 0, SIGN, -12)) < 0);
        assertTrue(field.numericCompareTo(binary(4, 9, 0, SIGN, -13)) > 0);
        assertEquals(0, field.cmpInt(-12) + 1);
    }

    @Test
    void getNumericFieldReturnsTheFieldItself() {
        CobolNumericField field = display("12");
        assertSame(field, field.getNumericField());
    }

    @Test
    void setDecimalStoresTheDigitsRightAligned() {
        CobolNumericField field = display("00000");
        field.setDecimal(new BigDecimal(123));
        assertEquals("00123", text(field));
        field.setDecimal(new BigDecimal(7654321));
        assertEquals("54321", text(field));
    }

    @Test
    void addPackedIntIsRejected() {
        assertThrows(CobolRuntimeException.class, () -> display("12").addPackedInt(1));
    }
}
