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
package org.haganecobol.libcobj.common;

import java.io.ByteArrayOutputStream;
import java.io.PrintStream;
import java.math.BigDecimal;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.data.CobolDecimal;
import org.haganecobol.libcobj.data.CobolFieldAttribute;
import org.haganecobol.libcobj.data.CobolFieldFactory;

/** Fields and captured streams shared by the tests of the common, call and termio packages. */
public final class RuntimeTestSupport {

    private RuntimeTestSupport() {}

    /** A body that may throw a checked exception such as CobolStopRunException. */
    public interface Body {
        void run() throws Exception;
    }

    public static byte[] sjis(String value) {
        return value.getBytes(AbstractCobolField.charSetSJIS);
    }

    public static AbstractCobolField field(int type, byte[] bytes) {
        return CobolFieldFactory.makeCobolField(
                bytes.length,
                new CobolDataStorage(bytes),
                new CobolFieldAttribute(type, 0, 0, 0, null));
    }

    /** PIC X(n) holding exactly the Shift_JIS bytes of the value. */
    public static AbstractCobolField alnum(String value) {
        return field(CobolFieldAttribute.COB_TYPE_ALPHANUMERIC, sjis(value));
    }

    /** PIC X(size) padded with spaces. */
    public static AbstractCobolField alnum(String value, int size) {
        return field(CobolFieldAttribute.COB_TYPE_ALPHANUMERIC, padded(value, size));
    }

    /** A group item padded with spaces. */
    public static AbstractCobolField group(String value, int size) {
        return field(CobolFieldAttribute.COB_TYPE_GROUP, padded(value, size));
    }

    private static byte[] padded(String value, int size) {
        CobolDataStorage storage = new CobolDataStorage(size);
        storage.memset((byte) ' ', size);
        storage.memcpy(sjis(value));
        return storage.getData();
    }

    /** PIC N(n) holding exactly the Shift_JIS bytes of the full-width value. */
    public static AbstractCobolField national(String value) {
        return field(CobolFieldAttribute.COB_TYPE_NATIONAL, sjis(value));
    }

    /** Unsigned zoned decimal without decimal places: PIC 9(digits). */
    public static AbstractCobolField unsigned(int value, int digits) {
        return zoned(BigDecimal.valueOf(value), digits, false);
    }

    /** Signed zoned decimal just large enough to hold the literal, such as "-12.50". */
    public static AbstractCobolField num(String literal) {
        BigDecimal value = new BigDecimal(literal);
        return zoned(value, value.unscaledValue().abs().toString().length(), true);
    }

    private static AbstractCobolField zoned(BigDecimal value, int minDigits, boolean signed) {
        StringBuilder digits = new StringBuilder(value.unscaledValue().abs().toString());
        while (digits.length() < Math.max(minDigits, value.scale())) {
            digits.insert(0, '0');
        }
        byte[] bytes = sjis(digits.toString());
        if (value.signum() < 0) {
            // The sign of a trailing overpunched item is bit 0x40 of the last digit.
            int last = bytes.length - 1;
            bytes[last] = (byte) (bytes[last] | 0x40);
        }
        return CobolFieldFactory.makeCobolField(
                bytes.length,
                new CobolDataStorage(bytes),
                new CobolFieldAttribute(
                        CobolFieldAttribute.COB_TYPE_NUMERIC_DISPLAY,
                        bytes.length,
                        value.scale(),
                        signed ? CobolFieldAttribute.COB_FLAG_HAVE_SIGN : 0,
                        null));
    }

    /** The numeric value of the field, without trailing zeros. */
    public static BigDecimal valueOf(AbstractCobolField field) {
        CobolDecimal decimal = field.getDecimal();
        BigDecimal value = decimal.getValue().scaleByPowerOfTen(-decimal.getScale());
        return value.signum() == 0 ? BigDecimal.ZERO : value.stripTrailingZeros();
    }

    public static BigDecimal dec(String literal) {
        BigDecimal value = new BigDecimal(literal);
        return value.signum() == 0 ? BigDecimal.ZERO : value.stripTrailingZeros();
    }

    public static byte[] bytesOf(AbstractCobolField field) {
        return field.getDataStorage().getByteArray(0, field.getSize());
    }

    /** The contents of the field decoded as Shift_JIS, including trailing spaces. */
    public static String textOf(AbstractCobolField field) {
        return new String(bytesOf(field), AbstractCobolField.charSetSJIS);
    }

    /** Makes a module with the usual settings of a generated program current. */
    public static CobolModule pushModule(String programId) {
        return pushModule(programId, '.', '$');
    }

    public static CobolModule pushModule(String programId, char decimalPoint, char currency) {
        CobolModule module =
                new CobolModule(
                        null,
                        null,
                        null,
                        null,
                        0,
                        decimalPoint,
                        currency,
                        ',',
                        1,
                        1,
                        1,
                        0,
                        programId);
        CobolModule.push(module);
        return module;
    }

    public static byte[] captureOut(Body body) throws Exception {
        PrintStream original = System.out;
        ByteArrayOutputStream buffer = new ByteArrayOutputStream();
        System.setOut(new PrintStream(buffer, true));
        try {
            body.run();
        } finally {
            System.out.flush();
            System.setOut(original);
        }
        return buffer.toByteArray();
    }

    /** Runs the body and returns what it wrote to stderr, decoded as Shift_JIS. */
    public static String captureErr(Body body) throws Exception {
        PrintStream original = System.err;
        ByteArrayOutputStream buffer = new ByteArrayOutputStream();
        System.setErr(new PrintStream(buffer, true));
        try {
            body.run();
        } finally {
            System.err.flush();
            System.setErr(original);
        }
        return new String(buffer.toByteArray(), AbstractCobolField.charSetSJIS);
    }
}
