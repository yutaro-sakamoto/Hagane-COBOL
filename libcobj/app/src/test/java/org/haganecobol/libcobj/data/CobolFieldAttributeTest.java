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

import java.util.LinkedHashMap;
import java.util.Map;
import java.util.function.Predicate;
import org.junit.jupiter.api.Test;

class CobolFieldAttributeTest {

    private static CobolFieldAttribute attribute(int type, int flags) {
        return new CobolFieldAttribute(type, 4, 2, flags, null);
    }

    @Test
    void eachTypeIsRecognizedByItsOwnPredicateOnly() {
        Map<Integer, Predicate<CobolFieldAttribute>> predicates = new LinkedHashMap<>();
        predicates.put(0x00, CobolFieldAttribute::isTypeUnknown);
        predicates.put(0x01, CobolFieldAttribute::isTypeGroup);
        predicates.put(0x02, CobolFieldAttribute::isTypeBoolean);
        predicates.put(0x10, CobolFieldAttribute::isTypeNumericDisplay);
        predicates.put(0x11, CobolFieldAttribute::isTypeNumericBinary);
        predicates.put(0x12, CobolFieldAttribute::isTypeNumericPacked);
        predicates.put(0x13, CobolFieldAttribute::isTypeNumericFloat);
        predicates.put(0x14, CobolFieldAttribute::isTypeNumericDouble);
        predicates.put(0x21, CobolFieldAttribute::isTypeAlphanum);
        predicates.put(0x22, CobolFieldAttribute::isTypeAlphanumAll);
        predicates.put(0x23, CobolFieldAttribute::isTypeAlphanumEdited);
        predicates.put(0x24, CobolFieldAttribute::isTypeNumericEdited);
        predicates.put(0x40, CobolFieldAttribute::isTypeNational);
        predicates.put(0x41, CobolFieldAttribute::isTypeNationalEdited);
        predicates.put(0x42, CobolFieldAttribute::isTypeNationalAll);

        for (int type : predicates.keySet()) {
            CobolFieldAttribute attribute = attribute(type, 0);
            predicates.forEach(
                    (expected, predicate) ->
                            assertEquals(
                                    expected == type,
                                    predicate.test(attribute),
                                    () -> "type " + type + ", predicate of " + expected));
            assertEquals(0x10 <= type && type <= 0x14, attribute.isTypeNumeric());
        }
    }

    @Test
    void eachFlagIsRecognizedByItsOwnPredicateOnly() {
        Map<Integer, Predicate<CobolFieldAttribute>> predicates = new LinkedHashMap<>();
        predicates.put(0x01, CobolFieldAttribute::isFlagHaveSign);
        predicates.put(0x02, CobolFieldAttribute::isFlagSignSeparate);
        predicates.put(0x04, CobolFieldAttribute::isFlagSignLeading);
        predicates.put(0x08, CobolFieldAttribute::isFlagBlankZero);
        predicates.put(0x10, CobolFieldAttribute::isFlagJustified);
        predicates.put(0x20, CobolFieldAttribute::isFlagBinarySwap);
        predicates.put(0x40, CobolFieldAttribute::isFlagRealBinary);
        predicates.put(0x80, CobolFieldAttribute::isFlagIsPointer);
        predicates.put(0x100, CobolFieldAttribute::isFlagVarying);

        predicates.forEach(
                (flag, predicate) -> {
                    assertTrue(predicate.test(attribute(0x10, flag)), () -> "flag " + flag);
                    assertFalse(predicate.test(attribute(0x10, ~flag)), () -> "flag " + flag);
                });
    }

    @Test
    void copyIsIndependentOfTheOriginal() {
        CobolFieldAttribute original = new CobolFieldAttribute(0x10, 4, 2, 1, "9");
        CobolFieldAttribute copy = new CobolFieldAttribute(original);
        original.setType(0x12);
        original.setDigits(5);
        original.setScale(-1);
        original.setFlags(0);
        original.setPic("Z");

        assertEquals(0x10, copy.getType());
        assertEquals(4, copy.getDigits());
        assertEquals(2, copy.getScale());
        assertEquals(1, copy.getFlags());
        assertEquals("9", copy.getPic());
        assertEquals(0x12, original.getType());
        assertEquals(5, original.getDigits());
        assertEquals(-1, original.getScale());
        assertEquals(0, original.getFlags());
        assertEquals("Z", original.getPic());
    }
}
