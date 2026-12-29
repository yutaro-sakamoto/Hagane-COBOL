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

import java.util.stream.Stream;
import org.haganecobol.libcobj.common.CobolConstant;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.MethodSource;

/** Tests of MOVE to alphanumeric, alphanumeric edited and group items. */
class CobolAlphanumericMoveTest {
    private static final int X = CobolFieldAttribute.COB_TYPE_ALPHANUMERIC;
    private static final int EDITED = CobolFieldAttribute.COB_TYPE_ALPHANUMERIC_EDITED;

    @BeforeEach
    void useModule() {
        TextFieldFixtures.useModule(0, null);
    }

    @AfterEach
    void resetModule() {
        TextFieldFixtures.resetModule();
    }

    private static AbstractCobolField target(int type, int size, int flags) {
        return field(type, sjis("##########".substring(0, size)), 0, 0, flags);
    }

    @ParameterizedTest
    @CsvSource({"ABC,5,'ABC  ','  ABC'", "ABC,3,ABC,ABC", "ABC,2,AB,BC"})
    void textIsPaddedOrTruncatedAccordingToTheJustification(
            String source, int size, String left, String right) {
        AbstractCobolField dst = target(X, size, 0);
        dst.moveFrom(alnum(source));
        assertEquals(left, str(dst));
        dst = target(X, size, JUSTIFIED);
        dst.moveFrom(alnum(source));
        assertEquals(right, str(dst));
    }

    static Stream<Arguments> sources() {
        return Stream.of(
                Arguments.of("group", group("ABC"), "ABC   "),
                Arguments.of("national", national("\u65e5\u672c"), "\u65e5\u672c  "),
                Arguments.of(
                        "edited",
                        text(CobolFieldAttribute.COB_TYPE_NUMERIC_EDITED, "1,2"),
                        "1,2   "),
                Arguments.of("9(3)", display("123", 0, 0), "123   "),
                Arguments.of("9(7)", display("1234567", 0, 0), "123456"),
                Arguments.of("S9(3) negative", display("12s", 0, SIGN), "123   "),
                Arguments.of("S9(7) positive", display("1234567", 0, SIGN), "123456"),
                Arguments.of("S9(6) negative", display("12345v", 0, SIGN), "123456"),
                Arguments.of("trailing separate", display("123-", 0, SIGN | SEPARATE), "123   "),
                Arguments.of(
                        "leading separate",
                        display("-123", 0, SIGN | SEPARATE | LEADING),
                        "123   "),
                Arguments.of(
                        "99PP",
                        field(CobolFieldAttribute.COB_TYPE_NUMERIC_DISPLAY, sjis("12"), 4, -2, 0),
                        "1200  "),
                Arguments.of("packed", packed(3, 0, SIGN, 0x12, 0x3D), "123   "),
                Arguments.of("binary", binary(4, 0, 12), "0012  "),
                Arguments.of("SPACE", CobolConstant.space, "      "),
                Arguments.of("ZERO", CobolConstant.zero, "000000"),
                Arguments.of("ALL", all("ABCD"), "ABCDAB"),
                Arguments.of("ALL longer than the target", all("ABCDEFGH"), "ABCDEF"));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("sources")
    void valueIsMovedToAlphanumeric(String name, AbstractCobolField src, String expected) {
        byte[] before = raw(src);
        AbstractCobolField dst = target(X, 6, 0);
        dst.moveFrom(src);
        assertEquals(expected, str(dst));
        assertArrayEquals(before, raw(src));
    }

    @Test
    void doubleByteCharacterIsNotCutInTheMiddleByAll() {
        AbstractCobolField dst = target(X, 5, 0);
        dst.moveFrom(all("\u3042"));
        assertEquals("\u3042\u3042 ", str(dst));
    }

    @Test
    void emptyItemsAreAccepted() {
        AbstractCobolField empty = alnum("");
        empty.moveFrom(alnum("ABC"));
        assertEquals("", str(empty));
        AbstractCobolField dst = target(X, 3, 0);
        dst.moveFrom(empty);
        assertEquals("   ", str(dst));
    }

    @Test
    void unsupportedTypeIsRejected() {
        AbstractCobolField src =
                new CobolAlphanumericField(
                        1,
                        new CobolDataStorage(1),
                        new CobolFieldAttribute(
                                CobolFieldAttribute.COB_TYPE_BOOLEAN, 0, 0, 0, null));
        AbstractCobolField dst = target(X, 3, 0);
        assertThrows(CobolRuntimeException.class, () -> dst.moveFrom(src));
        assertThrows(CobolRuntimeException.class, () -> dst.addPackedInt(1));
    }

    @Test
    void stringIsEncodedInShiftJisAndPadded() {
        AbstractCobolField dst = target(X, 6, 0);
        dst.moveFrom("\u65e5A");
        assertArrayEquals(bytes(0x93, 0xFA, 'A', ' ', ' ', ' '), raw(dst));
        assertEquals("\u65e5A   ", dst.getString());
        dst.moveFrom("ABCDEFGH");
        assertEquals("ABCDEF", dst.toString());
        dst.moveFrom(sjis("xyz"));
        assertArrayEquals(sjis("xyzDEF"), dst.getBytes());
    }

    @ParameterizedTest
    @CsvSource({"0123,123", "' 12 ',12", "12.75,12.75", "-3,-3"})
    void textIsConvertedToANumber(String source, double expected) {
        assertEquals(expected, alnum(source).getNumericField().getDouble());
    }

    @Test
    void editingSymbolsAreInserted() {
        // PIC XXXX/XXXXBXXXX0
        AbstractCobolField dst = edited(EDITED, 15, 'X', 4, '/', 1, 'X', 4, 'B', 1, 'X', 4, '0', 1);
        dst.moveFrom(alnum("\u65e5\u672c\u4e2d\u56fd\u6587\u5b57"));
        assertEquals("\u65e5\u672c/\u4e2d\u56fd \u6587\u5b570", str(dst));
        dst.moveFrom(alnum("AB"));
        assertEquals("AB  /         0", str(dst));
    }

    static Stream<Arguments> editedSources() {
        return Stream.of(
                Arguments.of("9(4)", display("1234", 0, 0), "12/34"),
                Arguments.of("9(2)V99", display("1234", 2, 0), "12/34"),
                Arguments.of("S9(4)", display("1234", 0, SIGN), "12/34"),
                Arguments.of(
                        "99PP",
                        field(CobolFieldAttribute.COB_TYPE_NUMERIC_DISPLAY, sjis("12"), 4, -2, 0),
                        "12/00"),
                Arguments.of("packed", packed(3, 0, 0, 0x12, 0x3F), "12/3 "),
                Arguments.of("binary", binary(4, 0, 123), "01/23"),
                Arguments.of("ALL", all("ABC"), "AB/CA"),
                Arguments.of("group is not edited", group("ABC"), "ABC  "));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("editedSources")
    void valueIsMovedToAlphanumericEdited(String name, AbstractCobolField src, String expected) {
        AbstractCobolField dst = edited(EDITED, 5, 'A', 1, '9', 1, '/', 1, 'X', 2);
        dst.moveFrom(src);
        assertEquals(expected, str(dst));
    }

    @Test
    void unknownEditingSymbolIsShownAsAQuestionMark() {
        AbstractCobolField dst = edited(EDITED, 3, 'X', 1, '!', 1, 'X', 1);
        dst.moveFrom(alnum("AB"));
        assertEquals("A?B", str(dst));
    }

    static Stream<Arguments> groupSources() {
        return Stream.of(
                Arguments.of("text", alnum("ABC"), sjis("ABC  ")),
                Arguments.of("truncated text", alnum("ABCDEFG"), sjis("ABCDE")),
                Arguments.of("display keeps the sign", display("12s", 0, SIGN), sjis("12s  ")),
                Arguments.of("binary", binary(4, 0, 1), bytes(0, 0, 0, 1, ' ')),
                Arguments.of("packed", packed(3, 0, 0, 0x12, 0x3F), bytes(0x12, 0x3F, 32, 32, 32)),
                Arguments.of("SPACE", CobolConstant.space, sjis("     ")),
                Arguments.of("LOW-VALUE", CobolConstant.low, new byte[5]));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("groupSources")
    void valueIsMovedToGroupWithoutConversion(
            String name, AbstractCobolField src, byte[] expected) {
        AbstractCobolField dst = target(CobolFieldAttribute.COB_TYPE_GROUP, 5, 0);
        dst.moveFrom(src);
        assertArrayEquals(expected, raw(dst));
    }

    @Test
    void bytesAndStringsAreMovedToGroup() {
        AbstractCobolField dst = target(CobolFieldAttribute.COB_TYPE_GROUP, 5, 0);
        dst.moveFrom(sjis("ABCDEFG"));
        assertArrayEquals(sjis("ABCDE"), raw(dst));
        dst.moveFrom("\u65e5A");
        assertEquals("\u65e5A  ", dst.getString());
        assertThrows(CobolRuntimeException.class, () -> dst.addPackedInt(1));
        AbstractCobolField empty = group("");
        empty.moveFrom(alnum("A"));
        assertEquals("", str(empty));
    }
}
