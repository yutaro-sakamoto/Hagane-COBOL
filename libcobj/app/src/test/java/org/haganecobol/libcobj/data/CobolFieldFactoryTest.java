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

import static org.junit.jupiter.api.Assertions.*;

import java.util.stream.Stream;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.MethodSource;
import org.junit.jupiter.params.provider.ValueSource;

class CobolFieldFactoryTest {

    @BeforeEach
    void setUp() {
        NumericTestFields.pushModule(true);
    }

    @AfterEach
    void tearDown() {
        NumericTestFields.resetThreadState();
    }

    private static CobolFieldAttribute attribute(int type) {
        return new CobolFieldAttribute(type, 8, 0, 0, null);
    }

    static Stream<Arguments> classes() {
        return Stream.of(
                Arguments.of(0x01, CobolGroupField.class),
                Arguments.of(0x10, CobolNumericField.class),
                Arguments.of(0x11, CobolNumericBinaryField.class),
                Arguments.of(0x12, CobolNumericPackedField.class),
                Arguments.of(0x14, CobolNumericDoubleField.class),
                Arguments.of(0x21, CobolAlphanumericField.class),
                Arguments.of(0x22, CobolAlphanumericAllField.class),
                Arguments.of(0x23, CobolAlphanumericEditedField.class),
                Arguments.of(0x24, CobolNumericEditedField.class),
                Arguments.of(0x40, CobolNationalField.class),
                Arguments.of(0x41, CobolNationalEditedField.class),
                Arguments.of(0x42, CobolNationalAllField.class));
    }

    @ParameterizedTest
    @MethodSource("classes")
    void classIsChosenByTheType(int type, Class<?> expected) {
        CobolDataStorage storage = new CobolDataStorage(8);
        CobolFieldAttribute attribute = attribute(type);
        AbstractCobolField field = CobolFieldFactory.makeCobolField(8, storage, attribute);
        assertSame(expected, field.getClass());
        assertEquals(8, field.getSize());
        assertSame(storage, field.getDataStorage());
        assertSame(attribute, field.getAttribute());
    }

    @ParameterizedTest
    @ValueSource(ints = {0x00, 0x02, 0x13})
    void unsupportedTypesAreRejected(int type) {
        assertThrows(
                CobolRuntimeException.class,
                () -> CobolFieldFactory.makeCobolField(8, "12345678", attribute(type)));
    }

    @Test
    void contentIsGivenAsStringOrBytes() {
        CobolFieldAttribute attribute = attribute(CobolFieldAttribute.COB_TYPE_ALPHANUMERIC);
        byte[] bytes = "日本".getBytes(AbstractCobolField.charSetSJIS);
        AbstractCobolField[] fields = {
            CobolFieldFactory.makeCobolField(4, "日本", attribute),
            CobolFieldFactory.makeCobolField(4, bytes, attribute),
            CobolFieldFactory.makeCobolField(bytes, attribute),
            CobolFieldFactory.makeCobolField(4L, new CobolDataStorage(bytes), attribute),
            CobolFieldFactory.makeCobolField("日本"),
        };
        for (AbstractCobolField field : fields) {
            assertEquals(4, field.getSize());
            assertTrue(field.getAttribute().isTypeAlphanum());
            assertArrayEquals(bytes, field.getDataStorage().getByteArray(0, 4));
        }
    }

    @ParameterizedTest
    @ValueSource(ints = {1, 9, 10, 1000, Integer.MAX_VALUE})
    void positiveIntBecomesANumericFieldOfItsDigits(int n) {
        AbstractCobolField field = CobolFieldFactory.makeCobolField(n);
        assertTrue(field.getAttribute().isTypeNumericDisplay());
        assertEquals(String.valueOf(n), field.getString());
        assertEquals(String.valueOf(n).length(), field.getSize());
    }
}
