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
import java.util.Locale;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;

/** Editing of numbers by the PICTURE clause of the receiving field. */
class CobolNumericEditedFieldTest {
    private final Locale defaultLocale = Locale.getDefault();

    @BeforeEach
    void setUp() {
        // CobolNumericDoubleField formats numbers with the default locale.
        Locale.setDefault(Locale.ROOT);
        pushModule(true);
    }

    @AfterEach
    void tearDown() {
        Locale.setDefault(defaultLocale);
        resetThreadState();
    }

    @ParameterizedTest
    @CsvSource({
        // picture, value in cents, result
        "999, 012300, 123",
        "99, 012300, 23",
        "99999, 012300, 00123",
        "999V99, 012345, 12345",
        "999.99, 012345, 123.45",
        "999.9999, 012345, 123.4500",
        "ZZ9, 000000, '  0'",
        "ZZ9, 000500, '  5'",
        "ZZZ, 000000, '   '",
        "ZZZ9, 012300, ' 123'",
        "ZZ9.99, 000005, '  0.05'",
        "ZZZ.99, 000005, '   .05'",
        "ZZ.ZZ, 000005, '  .05'",
        "ZZ.ZZ, 000000, '     '",
        "'Z,ZZ9', 123400, '1,234'",
        "'Z,ZZ9', 002500, '   25'",
        "**9, 000500, **5",
        "**.**, 000000, **.**",
        "**.99, 000005, **.05",
        "'*,**9.99', 002500, '***25.00'",
        "'*,**9.99', 123456, '1,234.56'",
    })
    void digitsAreEditedAndLeadingZerosAreSuppressed(
            String picture, String cents, String expected) {
        assertEquals(expected, text(move(display(6, 2, 0, cents), edited(picture))));
    }

    @ParameterizedTest
    @CsvSource({
        "99/99/99, 241225, 24/12/25",
        "99B99B99, 241225, 24 12 25",
        "990099, 241225, 120025",
        "ZBZB99, 000025, '    25'",
        "**B99, 000025, '***25'",
        "**B99, 001225, '12 25'",
    })
    void insertionCharactersAreInserted(String picture, String value, String expected) {
        assertEquals(expected, text(move(display(value), edited(picture))));
    }

    @ParameterizedTest
    @CsvSource({
        // picture, positive, negative
        "-999, ' 123', -123",
        "+999, +123, -123",
        "999-, '123 ', 123-",
        "999+, 123+, 123-",
        "ZZZ9-, ' 123 ', ' 123-'",
        "ZZZ9+, ' 123+', ' 123-'",
        "----9, '  123', ' -123'",
        "++++9, ' +123', ' -123'",
        "---, ' 23', -23",
        "999CR, '123  ', 123CR",
        "999DB, '123  ', 123DB",
        "ZZZ9.99CR, ' 123.00  ', ' 123.00CR'",
        "$$$$9.99-, ' $123.00 ', ' $123.00-'",
        "$$$$9.99CR, ' $123.00  ', ' $123.00CR'",
    })
    void signIsShownAccordingToThePicture(String picture, String positive, String negative) {
        assertEquals(positive, text(move(display(3, 0, SIGN, "123"), edited(picture))));
        CobolNumericField source = display(3, 0, SIGN, "12s");
        assertEquals(negative, text(move(source, edited(picture))));
        assertEquals("12s", text(source));
    }

    @ParameterizedTest
    @CsvSource({
        // picture, value in cents, positive, negative
        "'+$99,999.99', 00000500, '+$00,005.00', '-$00,005.00'",
        "'+$$$,$$9.99', 00000500, '+     $5.00', '-     $5.00'",
        "'$++,++9.99', 00000500, '$    +5.00', '$    -5.00'",
        "'$ZZ,ZZ9.99', 00000500, '$     5.00', '$     5.00'",
        "'+ZZ,ZZ9.99', 00000500, '+     5.00', '-     5.00'",
        "'-ZZ,ZZ9.99', 00000500, '      5.00', '-     5.00'",
        "'+$ZZ,ZZ9.99', 00000500, '+$     5.00', '-$     5.00'",
        "'+$**,**9.99', 00000500, '+$*****5.00', '-$*****5.00'",
        "'$ZZ,ZZZ.ZZ', 00000005, '$      .05', '$      .05'",
        "'$ZZ,ZZZ.ZZ', 00000000, '          ', '          '",
        "$B99.99, 00000500, '$ 05.00', '$ 05.00'",
        "'$ZZ,ZZ9.99-', 00000500, '$     5.00 ', '$     5.00-'",
        "'$$$,$$$.$$-', 00000500, '     $5.00 ', '     $5.00-'",
        "'$$$,$$$-', 00123400, ' $1,234 ', ' $1,234-'",
        "'$ZZ,ZZ9.99CR', 00000500, '$     5.00  ', '$     5.00CR'",
        // The digits that do not fit are truncated
        "'+$99,999.99', 12345678, '+$23,456.78', '-$23,456.78'",
        "'+$$$,$$9.99', 12345678, '+$23,456.78', '-$23,456.78'",
        "'$ZZ,ZZ9.99', 10000000, '$     0.00', '$     0.00'",
        "'$$$,$$9.99', 10000000, '     $0.00', '     $0.00'",
    })
    void singleSymbolsAreFixedAndRepeatedSymbolsFloat(
            String picture, String cents, String positive, String negative) {
        int separate = TRAILING_SEPARATE;
        assertEquals(positive, text(move(display(8, 2, separate, cents + "+"), edited(picture))));
        assertEquals(negative, text(move(display(8, 2, separate, cents + "-"), edited(picture))));
    }

    @Test
    void fixedSymbolsFollowTheSpecialNamesAndBlankWhenZero() {
        int blankZero = CobolFieldAttribute.COB_FLAG_BLANK_ZERO;
        assertEquals("      ", text(move(display(2, 0, 0, "00"), edited("+$99.9", blankZero))));
        assertEquals("+$05.0", text(move(display(2, 0, 0, "05"), edited("+$99.9", blankZero))));
        pushModule(true, ',', '\\');
        assertEquals("\\    5,00", text(move(display(6, 2, 0, "000500"), edited("\\Z.ZZ9,99"))));
    }

    @Test
    void currencySignIsFixedOrFloating() {
        assertEquals("$123", text(move(display("123"), edited("$999"))));
        assertEquals("  $12", text(move(display("012"), edited("$$$$9"))));
        assertEquals("123$", text(move(display("123"), edited("999$"))));
        assertEquals("$1,234", text(move(display("1234"), edited("$$,$$9"))));
        pushModule(true, '.', '\\');
        assertEquals("  \\12", text(move(display("012"), edited("\\\\\\\\9"))));
    }

    @Test
    void decimalPointIsComma() {
        pushModule(true, ',', '$');
        assertEquals("1.234,56", text(move(display(6, 2, 0, "123456"), edited("Z.ZZ9,99"))));
        assertEquals("   25,00", text(move(display(6, 2, 0, "002500"), edited("Z.ZZ9,99"))));
    }

    @Test
    void blankWhenZeroBlanksOnlyZero() {
        int blankZero = CobolFieldAttribute.COB_FLAG_BLANK_ZERO;
        assertEquals("     ", text(move(display(4, 2, 0, "0000"), edited("99.99", blankZero))));
        assertEquals("00.05", text(move(display(4, 2, 0, "0005"), edited("99.99", blankZero))));
        assertEquals("00.00", text(move(display(4, 2, 0, "0000"), edited("99.99"))));
    }

    @Test
    void trailingScalingPositionsAreNotStored() {
        assertEquals("23", text(move(display("2300"), edited("99PP"))));
        assertEquals(" 5", text(move(display("0599"), edited("ZZPP"))));
    }

    @Test
    void separateSignsOfTheSourceAreNotEdited() {
        CobolNumericField leading = display(3, 0, LEADING_SEPARATE, "-012");
        assertEquals(" -12", text(move(leading, edited("---9"))));
        assertEquals("-012", text(leading));
        CobolNumericField trailing = display(3, 0, TRAILING_SEPARATE, "012-");
        assertEquals(" -12", text(move(trailing, edited("---9"))));
        assertEquals("012-", text(trailing));
        CobolNumericField overpunched = display(3, 0, LEADING, "q23");
        assertEquals("-123", text(move(overpunched, edited("---9"))));
    }

    @Test
    void otherTypesAreConverted() {
        assertEquals("-12.50", text(move(packed(4, 2, SIGN, "01250d"), edited("--9.99"))));
        assertEquals("-12.50", text(move(binary(4, 9, 1, SIGN, -125), edited("--9.99"))));
        assertEquals("-12.50", text(move(doubleField(-12.5), edited("--9.99"))));
        assertEquals("-12.50", text(move(alphanumeric("-12.5"), edited("--9.99"))));
        CobolNumericEditedField source = move(display(4, 2, SIGN, "125p"), edited("99.99-"));
        assertEquals("-12.50", text(move(source, edited("--9.99"))));
        assertEquals("AB    ", text(move(group("AB"), edited("--9.99"))));
        assertEquals("33.00", text(move(all("3"), edited("99.99"))));
    }

    @Test
    void moveToAnEmptyFieldDoesNothing() {
        CobolNumericEditedField target = edited("ZZ9");
        target.setSize(0);
        target.moveFrom(display("12"));
        assertEquals("###", text(target));
    }

    @Test
    void getNumericFieldReturnsTheDeEditedValue() {
        CobolNumericEditedField field = edited("ZZ9.99-");
        field.getDataStorage().memcpy(" 12.50-".getBytes(StandardCharsets.US_ASCII));
        CobolNumericField numeric = field.getNumericField();
        assertEquals(0, numeric.numericCompareTo(display(4, 2, SIGN, "125p")));
        assertEquals(-1, numeric.getSign());
    }
}
