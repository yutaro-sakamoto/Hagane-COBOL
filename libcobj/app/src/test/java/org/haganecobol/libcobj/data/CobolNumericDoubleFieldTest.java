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
import java.util.Locale;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;

/** Double precision fields, which hold the results of the intrinsic functions. */
class CobolNumericDoubleFieldTest {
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
        "1.5, 1, 1.500000000000000000",
        "-0.25, -1, -0.250000000000000000",
        "0, 0, 0.000000000000000000"
    })
    void valueIsReadAsNumberAndString(double value, int sign, String string) {
        CobolNumericDoubleField field = doubleField(value);
        assertEquals(value, field.getDouble());
        assertEquals(sign, field.getSign());
        assertEquals(string, field.getString());
        assertEquals(0, BigDecimal.valueOf(value).compareTo(field.getDecimal().getValue()));
    }

    @ParameterizedTest
    @CsvSource({
        "4, 2, 0, 1234, 12.34",
        "4, 2, 1, 123t, -12.34",
        "4, 2, 7, -1234, -12.34",
        "4, 2, 3, 1234-, -12.34",
        "4, -2, 0, 12, 1200",
        "3, 0, 0, 000, 0",
    })
    void displayIsConverted(int digits, int scale, int flags, String content, double expected) {
        CobolNumericDoubleField target =
                move(display(digits, scale, flags, content), doubleField(9));
        assertEquals(expected, target.getDouble(), 1e-12);
    }

    @Test
    void otherTypesAreConverted() {
        assertEquals(-1.5, moveToDouble(packed(3, 1, SIGN, "015d")), 1e-12);
        assertEquals(-1.5, moveToDouble(binary(2, 4, 1, SIGN, -15)), 1e-12);
        assertEquals(-1.5, moveToDouble(doubleField(-1.5)), 1e-12);
        assertEquals(-15, moveToDouble(alphanumeric("-15")), 1e-12);
        CobolNumericEditedField edited = move(display(3, 1, SIGN, "01u"), edited("Z9.9-"));
        assertEquals(-1.5, moveToDouble(edited), 1e-12);
        byte[] bits = {0x3f, (byte) 0xf8, 0, 0, 0, 0, 0, 0};
        AbstractCobolField group = field(CobolFieldAttribute.COB_TYPE_GROUP, 0, 0, 0, null, bits);
        assertEquals(1.5, moveToDouble(group));
    }

    private static double moveToDouble(AbstractCobolField source) {
        return move(source, doubleField(9)).getDouble();
    }

    @Test
    void moveOfAnUnsupportedTypeIsRejected() {
        AbstractCobolField source = display("1");
        source.getAttribute().setType(CobolFieldAttribute.COB_TYPE_BOOLEAN);
        assertThrows(CobolRuntimeException.class, () -> moveToDouble(source));
    }

    @Test
    void moveToAnEmptyFieldDoesNothing() {
        CobolNumericDoubleField target = doubleField(1.5);
        target.setSize(0);
        target.moveFrom(display("34"));
        assertEquals(1.5, target.getDouble());
    }

    @ParameterizedTest
    @ValueSource(doubles = {1.5, -1.5, 0, 123456.0625})
    void getNumericFieldHasTwentyDecimalPlaces(double value) {
        CobolNumericField field = doubleField(value).getNumericField();
        assertEquals(40, field.getSize());
        assertEquals(20, field.getAttribute().getScale());
        assertEquals(0, BigDecimal.valueOf(value).compareTo(new BigDecimal(field.getString())));
    }

    @Test
    void addPackedIntIsRejected() {
        assertThrows(CobolRuntimeException.class, () -> doubleField(1).addPackedInt(1));
    }
}
