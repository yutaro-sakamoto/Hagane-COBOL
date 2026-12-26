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

import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.charset.Charset;
import org.haganecobol.libcobj.common.CobolModule;

/** Builders of the fields and the modules used by the tests of the character fields. */
final class TextFieldFixtures {
    static final Charset SJIS = Charset.forName("Windows-31J");

    static final int SIGN = CobolFieldAttribute.COB_FLAG_HAVE_SIGN;
    static final int SEPARATE = CobolFieldAttribute.COB_FLAG_SIGN_SEPARATE;
    static final int LEADING = CobolFieldAttribute.COB_FLAG_SIGN_LEADING;
    static final int JUSTIFIED = CobolFieldAttribute.COB_FLAG_JUSTIFIED;

    private TextFieldFixtures() {}

    static byte[] sjis(String s) {
        return s.getBytes(SJIS);
    }

    static byte[] bytes(int... values) {
        byte[] result = new byte[values.length];
        for (int i = 0; i < values.length; ++i) {
            result[i] = (byte) values[i];
        }
        return result;
    }

    static AbstractCobolField field(int type, byte[] data, int digits, int scale, int flags) {
        return CobolFieldFactory.makeCobolField(
                data, new CobolFieldAttribute(type, digits, scale, flags, null));
    }

    static AbstractCobolField text(int type, String s) {
        return field(type, sjis(s), 0, 0, 0);
    }

    static AbstractCobolField alnum(String s) {
        return text(CobolFieldAttribute.COB_TYPE_ALPHANUMERIC, s);
    }

    static AbstractCobolField all(String s) {
        return text(CobolFieldAttribute.COB_TYPE_ALPHANUMERIC_ALL, s);
    }

    static AbstractCobolField national(String s) {
        return text(CobolFieldAttribute.COB_TYPE_NATIONAL, s);
    }

    static AbstractCobolField nationalAll(String s) {
        return text(CobolFieldAttribute.COB_TYPE_NATIONAL_ALL, s);
    }

    static AbstractCobolField group(String s) {
        return text(CobolFieldAttribute.COB_TYPE_GROUP, s);
    }

    /** A DISPLAY item whose storage is given as it is, including the sign. */
    static AbstractCobolField display(String s, int scale, int flags) {
        int digits = s.length() - ((flags & SEPARATE) != 0 ? 1 : 0);
        return field(CobolFieldAttribute.COB_TYPE_NUMERIC_DISPLAY, sjis(s), digits, scale, flags);
    }

    static AbstractCobolField packed(int digits, int scale, int flags, int... data) {
        return field(
                CobolFieldAttribute.COB_TYPE_NUMERIC_PACKED, bytes(data), digits, scale, flags);
    }

    /** A signed 4-byte COMP item. */
    static AbstractCobolField binary(int digits, int scale, int value) {
        byte[] data = ByteBuffer.allocate(4).putInt(value).array();
        return field(CobolFieldAttribute.COB_TYPE_NUMERIC_BINARY, data, digits, scale, SIGN);
    }

    /** An edited item filled with '#'. The PICTURE is given as pairs of a symbol and a count. */
    static AbstractCobolField edited(int type, int size, Object... symbolsAndCounts) {
        ByteBuffer pic = ByteBuffer.allocate(symbolsAndCounts.length / 2 * 5);
        pic.order(ByteOrder.LITTLE_ENDIAN);
        for (int i = 0; i < symbolsAndCounts.length; i += 2) {
            pic.put((byte) (char) (Character) symbolsAndCounts[i]);
            pic.putInt((Integer) symbolsAndCounts[i + 1]);
        }
        byte[] data = new byte[size];
        java.util.Arrays.fill(data, (byte) '#');
        return CobolFieldFactory.makeCobolField(
                data, new CobolFieldAttribute(type, size, 0, 0, new String(pic.array(), SJIS)));
    }

    static byte[] raw(AbstractCobolField f) {
        return f.getDataStorage().getByteArray(0, f.getSize());
    }

    static String str(AbstractCobolField f) {
        return new String(raw(f), SJIS);
    }

    /** Makes a module current. {@link #resetModule()} has to be called after the test. */
    static void useModule(int displaySign, CobolDataStorage collatingSequence) {
        CobolModule.resetThreadState();
        CobolModule.push(
                new CobolModule(
                        null,
                        collatingSequence,
                        null,
                        null,
                        displaySign,
                        '.',
                        '$',
                        ',',
                        1,
                        1,
                        1,
                        0,
                        "TEXT-FIELD-TEST"));
    }

    static void resetModule() {
        CobolModule.resetThreadState();
    }
}
