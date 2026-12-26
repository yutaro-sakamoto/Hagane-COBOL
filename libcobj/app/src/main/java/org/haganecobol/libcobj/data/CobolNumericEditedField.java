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

import java.math.BigDecimal;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import org.haganecobol.libcobj.common.CobolModule;

/** PIC 文字列に編集記号を含む編集数字項目の変数を表現するクラス. */
public class CobolNumericEditedField extends AbstractCobolField {
    /**
     * コンストラクタ
     *
     * @param size データを格納するバイト配列の長さ
     * @param dataStorage データを格納するバイト配列を扱うオブジェクト
     * @param attribute 変数に関する様々な情報を保持するオブジェクト
     */
    public CobolNumericEditedField(
            int size, CobolDataStorage dataStorage, CobolFieldAttribute attribute) {
        super(size, dataStorage, attribute);
    }

    @Override
    public byte[] getBytes() {
        return new byte[0];
    }

    @Override
    public String getString() {
        return null;
    }

    @Override
    public CobolDecimal getDecimal() {
        return null;
    }

    @Override
    public void setDecimal(BigDecimal decimal) {}

    @Override
    public int addPackedInt(int n) {
        return 0;
    }

    @Override
    public void moveFrom(AbstractCobolField src) {
        AbstractCobolField src1 = this.preprocessOfMoving(src);
        if (src1 == null) {
            return;
        }

        switch (src1.getAttribute().getType()) {
            case CobolFieldAttribute.COB_TYPE_NUMERIC_DISPLAY:
                moveDisplayToEdited(this, src1);
                break;
            case CobolFieldAttribute.COB_TYPE_NUMERIC_PACKED:
            case CobolFieldAttribute.COB_TYPE_NUMERIC_BINARY:
            case CobolFieldAttribute.COB_TYPE_NUMERIC_EDITED:
            case CobolFieldAttribute.COB_TYPE_NUMERIC_FLOAT:
            case CobolFieldAttribute.COB_TYPE_NUMERIC_DOUBLE:
                this.moveFrom(src1.getNumericField());
                break;
            case CobolFieldAttribute.COB_TYPE_GROUP:
                CobolAlphanumericField.moveAlphanumToAlphanum(this, src1);
                break;
            default:
                this.moveFrom(src1.getNumericField());
                break;
        }
    }

    private static void moveDisplayToEdited(AbstractCobolField dst, AbstractCobolField src) {
        int decimalPoint = 0;
        int sign = src.getSign();
        src.putSign(+1);
        boolean neg = sign < 0;
        byte[] picBytes = dst.getAttribute().getPic().getBytes(charSetSJIS);
        int count = 0;
        boolean pIsLeft = false;

        // A sign or a currency symbol floats only if it is repeated. A single one is a fixed
        // insertion character: it stays at its position and does not represent a digit.
        // In a valid PICTURE, at most one of them floats.
        final byte currencySymbol = (byte) CobolModule.getCurrentModule().currency_symbol;
        final boolean floatingSign = countLeadingSymbols(picBytes, (byte) '+', (byte) '-') > 1;
        final boolean floatingCurr =
                countLeadingSymbols(picBytes, currencySymbol, currencySymbol) > 1;

        // Count the digit positions of the integer part
        final int sizeOfInt = 4;
        for (int p = 0; p < picBytes.length; p += 5) {
            byte c = picBytes[p];
            ByteBuffer buf = ByteBuffer.wrap(picBytes, p + 1, sizeOfInt);
            buf.order(ByteOrder.LITTLE_ENDIAN);
            int repeat = buf.getInt();
            if (c == '9' || c == 'Z' || c == '*') {
                count += repeat;
            } else if (c == currencySymbol) {
                if (floatingCurr) {
                    count += repeat;
                }
            } else if (c == '+' || c == '-') {
                if (floatingSign) {
                    count += repeat;
                }
            } else if (c == 'P') {
                if (count == 0) {
                    pIsLeft = true;
                    break;
                } else {
                    count += repeat;
                }
            } else if (c == 'V' || c == CobolModule.getCurrentModule().decimal_point) {
                break;
            }
        }
        if (floatingSign || floatingCurr) {
            // The first floating symbol does not represent a digit
            --count;
        }

        // index
        int min;
        if (src.getAttribute().isFlagSignSeparate() && src.getAttribute().isFlagSignLeading()) {
            min = src.getDataStorage().getIndex() + 1;
        } else {
            min = src.getDataStorage().getIndex();
        }
        int max = min + src.getFieldSize();
        int srcp = max - src.getAttribute().getScale() - count;

        int dstp = dst.getDataStorage().getIndex();
        int end = dstp + dst.getSize();

        // byte array
        byte[] srcBytes = src.getDataStorage().getRefOfData();
        byte[] dstBytes = dst.getDataStorage().getRefOfData();

        // flag
        boolean suppressZero = true;
        boolean isZero = true;
        boolean digitSeen = false;

        // characters
        byte pad = ' ';
        byte floatingSymbol = 0; // inserted after the loop, 0 if no symbol floats

        for (int p = 0; p < picBytes.length; ) {
            byte c = picBytes[p++];
            ByteBuffer buf = ByteBuffer.wrap(picBytes, p, sizeOfInt);
            buf.order(ByteOrder.LITTLE_ENDIAN);
            int n = buf.getInt();
            p += sizeOfInt;

            byte symbol = 0;
            boolean floating = false;
            if (c == '+' || c == '-') {
                symbol = (byte) (neg ? '-' : (c == '+') ? '+' : ' ');
                floating = floatingSign;
            } else if (c == currencySymbol) {
                symbol = currencySymbol;
                floating = floatingCurr;
            }

            for (; n > 0; n--, ++dstp) {
                if (symbol != 0 && !floating) {
                    dstBytes[dstp] = symbol;
                    if (digitSeen) {
                        // Exclude the trailing symbol from the number
                        --end;
                    }
                    continue;
                }
                if (floating && floatingSymbol == 0) {
                    // The first floating symbol only reserves a place for the symbol
                    floatingSymbol = symbol;
                    dstBytes[dstp] = pad;
                    continue;
                }
                // The other floating symbols represent digits in the same way as Z
                switch (floating ? 'Z' : c) {
                    case '0':
                    case '/':
                        dstBytes[dstp] = c;
                        break;

                    case 'B':
                        dstBytes[dstp] = suppressZero ? pad : (byte) 'B';
                        break;

                    case 'P':
                        if (pIsLeft) {
                            ++srcp;
                            ++dstp;
                        }
                        break;

                    case '9':
                        if (min <= srcp && srcp < max) {
                            byte val = srcBytes[srcp++];
                            dstBytes[dstp] = (byte) (val >= 0x70 ? val - 0x40 : val);
                        } else {
                            srcp++;
                            dstBytes[dstp] = '0';
                        }
                        if (dstBytes[dstp] != '0') {
                            isZero = false;
                        }
                        suppressZero = false;
                        digitSeen = true;
                        break;

                    case 'V':
                        --dstp;
                        decimalPoint = dstp;
                        break;

                    case '.':
                    case ',':
                        if (c == CobolModule.getCurrentModule().decimal_point) {
                            dstBytes[dstp] = (byte) CobolModule.getCurrentModule().decimal_point;
                            decimalPoint = dstp;
                        } else {
                            dstBytes[dstp] = suppressZero ? pad : c;
                        }
                        break;

                    case 'C':
                    case 'D':
                        end = dstp;
                        if (neg) {
                            if (c == 'C') {
                                dstBytes[dstp] = 'C';
                                dstBytes[dstp + 1] = 'R';
                            } else {
                                dstBytes[dstp] = 'D';
                                dstBytes[dstp + 1] = 'B';
                            }
                        } else {
                            dstBytes[dstp] = ' ';
                            dstBytes[dstp + 1] = ' ';
                        }
                        dstp++;
                        break;

                    case 'Z':
                    case '*':
                        byte x = (min <= srcp && srcp < max) ? srcBytes[srcp] : (byte) '0';
                        srcp++;
                        if (x != '0') {
                            isZero = false;
                            suppressZero = false;
                        }
                        pad = (byte) ((c == '*') ? '*' : ' ');
                        dstBytes[dstp] = suppressZero ? pad : x;
                        digitSeen = true;
                        break;

                    default:
                        dstBytes[dstp] = '?';
                }
            }
        }

        if (suppressZero || (isZero && dst.getAttribute().isFlagBlankZero())) {
            if (pad == ' ' || dst.getAttribute().isFlagBlankZero()) {
                dst.getDataStorage().memset((byte) ' ', dst.getSize());
            } else {
                int firstIndex = dst.getDataStorage().getIndex();
                for (dstp = firstIndex; dstp < firstIndex + dst.getSize(); ++dstp) {
                    if (dstBytes[dstp] != CobolModule.getCurrentModule().decimal_point) {
                        dstBytes[dstp] = pad;
                    }
                }
            }
        } else {
            if (decimalPoint != 0) {
                for (dstp = decimalPoint + 1; dstp < end; ++dstp) {
                    if (!Character.isDigit(dstBytes[dstp])
                            && ",+/B".lastIndexOf(dstBytes[dstp]) < 0) {
                        dstBytes[dstp] = '0';
                    }
                }
            }

            if (floatingSymbol != 0) {
                for (dstp = end - 1; dstp > dst.getDataStorage().getIndex(); --dstp) {
                    if (dstBytes[dstp] == ' ') {
                        break;
                    }
                }
                dstBytes[dstp] = floatingSymbol;
            }

            count = 0;
            for (dstp = dst.getDataStorage().getIndex(); dstp < end; ++dstp) {
                if (dstBytes[dstp] == 'B') {
                    dstBytes[dstp] = count == 0 ? pad : (byte) ' ';
                } else {
                    ++count;
                }
            }
        }

        src.putSign(sign);
    }

    // Counts the symbols (symbol1 or symbol2) that precede the first 9, Z or * of the PICTURE.
    private static int countLeadingSymbols(byte[] picBytes, byte symbol1, byte symbol2) {
        int count = 0;
        for (int p = 0; p < picBytes.length; p += 5) {
            byte c = picBytes[p];
            if (c == '9' || c == 'Z' || c == '*') {
                break;
            }
            if (c == symbol1 || c == symbol2) {
                count +=
                        ByteBuffer.wrap(picBytes, p + 1, 4).order(ByteOrder.LITTLE_ENDIAN).getInt();
            }
        }
        return count;
    }

    @Override
    public void moveFrom(CobolDataStorage dataStrage) {}

    @Override
    public void moveFrom(byte[] bytes) {}

    @Override
    public void moveFrom(String string) {}

    @Override
    public void moveFrom(int number) {}

    @Override
    public void moveFrom(double number) {}

    @Override
    public void moveFrom(BigDecimal number) {}

    @Override
    public CobolNumericField getNumericField() {
        int size = 36;
        int scale = 18;
        CobolFieldAttribute attr =
                new CobolFieldAttribute(
                        CobolFieldAttribute.COB_TYPE_NUMERIC_DISPLAY,
                        size,
                        scale,
                        CobolFieldAttribute.COB_FLAG_HAVE_SIGN,
                        null);
        CobolDataStorage data = new CobolDataStorage(64);
        CobolNumericField field = new CobolNumericField(size, data, attr);
        field.moveFrom(this);
        return field;
    }
}
