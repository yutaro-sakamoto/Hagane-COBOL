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

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.nio.charset.StandardCharsets;
import java.util.Arrays;
import org.haganecobol.libcobj.common.CobolModule;
import org.haganecobol.libcobj.exceptions.CobolExceptionInfo;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;

/**
 * Builders and readers of the fields used by the tests of the numeric fields.
 *
 * <p>Every field lies in the middle of a larger array, and the readers check that the bytes around
 * the field are untouched.
 */
final class NumericTestFields {
    static final int SIGN = CobolFieldAttribute.COB_FLAG_HAVE_SIGN;
    static final int TRAILING_SEPARATE = SIGN | CobolFieldAttribute.COB_FLAG_SIGN_SEPARATE;
    static final int LEADING = SIGN | CobolFieldAttribute.COB_FLAG_SIGN_LEADING;
    static final int LEADING_SEPARATE = LEADING | CobolFieldAttribute.COB_FLAG_SIGN_SEPARATE;

    /** The code of EC-SIZE-OVERFLOW, which the generated code compares with ON SIZE ERROR. */
    static final int SIZE_ERROR = 0x1004;

    private static final int GUARD_SIZE = 3;
    private static final byte GUARD = (byte) 0xEE;

    private NumericTestFields() {}

    /** Makes a module without DECIMAL-POINT IS COMMA current. */
    static void pushModule(boolean binaryTruncate) {
        pushModule(binaryTruncate, '.', '$');
    }

    static void pushModule(boolean binaryTruncate, char decimalPoint, char currency) {
        CobolModule.push(
                new CobolModule(
                        null,
                        null,
                        null,
                        null,
                        0,
                        decimalPoint,
                        currency,
                        decimalPoint == '.' ? ',' : '.',
                        1,
                        binaryTruncate ? 1 : 0,
                        1,
                        0,
                        "numeric-test"));
    }

    static void resetThreadState() {
        CobolModule.resetThreadState();
        CobolRuntimeException.resetThreadState();
        CobolExceptionInfo.resetThreadState();
        CobolDecimal.resetThreadState();
    }

    static AbstractCobolField field(
            int type, int digits, int scale, int flags, String pic, byte[] content) {
        byte[] data = new byte[content.length + 2 * GUARD_SIZE];
        Arrays.fill(data, GUARD);
        System.arraycopy(content, 0, data, GUARD_SIZE, content.length);
        return CobolFieldFactory.makeCobolField(
                content.length,
                new CobolDataStorage(data, GUARD_SIZE),
                new CobolFieldAttribute(type, digits, scale, flags, pic));
    }

    /** USAGE DISPLAY. The last (or the leading) digit of a negative number is 'p' to 'y'. */
    static CobolNumericField display(int digits, int scale, int flags, String content) {
        return (CobolNumericField)
                field(
                        CobolFieldAttribute.COB_TYPE_NUMERIC_DISPLAY,
                        digits,
                        scale,
                        flags,
                        null,
                        content.getBytes(StandardCharsets.ISO_8859_1));
    }

    /** An unsigned integer. */
    static CobolNumericField display(String content) {
        return display(content.length(), 0, 0, content);
    }

    /** USAGE COMP-3. */
    static CobolNumericPackedField packed(int digits, int scale, int flags, String hex) {
        return (CobolNumericPackedField)
                field(
                        CobolFieldAttribute.COB_TYPE_NUMERIC_PACKED,
                        digits,
                        scale,
                        flags,
                        null,
                        fromHex(hex));
    }

    /** USAGE COMP. */
    static CobolNumericBinaryField binary(int size, int digits, int scale, int flags, long value) {
        CobolNumericBinaryField field =
                (CobolNumericBinaryField)
                        field(
                                CobolFieldAttribute.COB_TYPE_NUMERIC_BINARY,
                                digits,
                                scale,
                                flags,
                                null,
                                new byte[size]);
        field.setLongValue(value);
        return field;
    }

    /** The field returned by the intrinsic functions such as FUNCTION SIN. */
    static CobolNumericDoubleField doubleField(double value) {
        CobolNumericDoubleField field =
                (CobolNumericDoubleField)
                        field(
                                CobolFieldAttribute.COB_TYPE_NUMERIC_DOUBLE,
                                18,
                                9,
                                SIGN,
                                null,
                                new byte[8]);
        field.getDataStorage().set(value);
        return field;
    }

    static AbstractCobolField alphanumeric(String content) {
        return field(
                CobolFieldAttribute.COB_TYPE_ALPHANUMERIC,
                0,
                0,
                0,
                null,
                content.getBytes(StandardCharsets.ISO_8859_1));
    }

    static AbstractCobolField group(String content) {
        return field(
                CobolFieldAttribute.COB_TYPE_GROUP,
                0,
                0,
                0,
                null,
                content.getBytes(StandardCharsets.ISO_8859_1));
    }

    /** MOVE ALL "...". */
    static AbstractCobolField all(String content) {
        return field(
                CobolFieldAttribute.COB_TYPE_ALPHANUMERIC_ALL,
                0,
                0,
                0,
                null,
                content.getBytes(StandardCharsets.ISO_8859_1));
    }

    /**
     * A numeric-edited field filled with '#'.
     *
     * @param picture the picture without repetition counts such as "ZZ9.99"
     */
    static CobolNumericEditedField edited(String picture, int flags) {
        StringBuilder pic = new StringBuilder();
        int size = 0;
        int digits = 0;
        int scale = 0;
        for (int i = 0; i < picture.length(); ) {
            char c = picture.charAt(i);
            int n = 1;
            while (i + n < picture.length() && picture.charAt(i + n) == c) {
                ++n;
            }
            i += n;
            // cobj stores a symbol and its number of repetitions as a little endian integer
            pic.append(c).append((char) n).append("\0\0\0");
            if (c == 'C' || c == 'D') {
                ++i;
                size += 2;
            } else if (c != 'V' && c != 'P') {
                size += n;
            }
            if ("9Z*P".indexOf(c) >= 0) {
                digits += n;
                scale += picture.substring(0, i).matches(".*[V.].*") ? n : 0;
            }
        }
        byte[] content = new byte[size];
        Arrays.fill(content, (byte) '#');
        return (CobolNumericEditedField)
                field(
                        CobolFieldAttribute.COB_TYPE_NUMERIC_EDITED,
                        digits,
                        scale,
                        flags,
                        pic.toString(),
                        content);
    }

    static CobolNumericEditedField edited(String picture) {
        return edited(picture, 0);
    }

    static <T extends AbstractCobolField> T move(AbstractCobolField from, T to) {
        to.moveFrom(from);
        return to;
    }

    /** The content of the field as characters. */
    static String text(AbstractCobolField field) {
        return new String(bytes(field), StandardCharsets.ISO_8859_1);
    }

    /** The content of the field in hexadecimal. */
    static String hex(AbstractCobolField field) {
        StringBuilder sb = new StringBuilder();
        for (byte b : bytes(field)) {
            sb.append(String.format("%02x", b));
        }
        return sb.toString();
    }

    private static byte[] bytes(AbstractCobolField field) {
        byte[] data = field.getDataStorage().getRefOfData();
        for (int i = 0; i < GUARD_SIZE; ++i) {
            assertEquals(GUARD, data[i], "a byte before the field was overwritten");
            assertEquals(
                    GUARD, data[data.length - 1 - i], "a byte after the field was overwritten");
        }
        return Arrays.copyOfRange(data, GUARD_SIZE, data.length - GUARD_SIZE);
    }

    private static byte[] fromHex(String hex) {
        byte[] bytes = new byte[hex.length() / 2];
        for (int i = 0; i < bytes.length; ++i) {
            bytes[i] = (byte) Integer.parseInt(hex.substring(2 * i, 2 * i + 2), 16);
        }
        return bytes;
    }
}
