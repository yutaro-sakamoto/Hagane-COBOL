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
package org.haganecobol.libcobj.file;

import org.haganecobol.libcobj.data.CobolDataStorage;

/**
 * {@code SORT}文の整列処理で、メモリ上の待ち行列や一時ファイルとの間でやり取りするレコード1件。libcobの{@code struct cobitem}に相当する。<br>
 * 現在は{@link CobolFileSort}がJavaの標準ライブラリで整列するため使用していない。
 */
class CobolItem {
    private CobolItem next;
    private int endOfBlock;
    private int recordSize;
    private byte blockByte = 0;
    private CobolDataStorage unique = new CobolDataStorage(new byte[8]);
    private CobolDataStorage item;

    /** 後続の要素が無く、ブロックの最後の要素でもない状態で構築する。 */
    CobolItem() {
        this.next = null;
        this.endOfBlock = 0;
    }

    /**
     * 待ち行列（または再利用を待つ空きリスト）で次に続く要素を取得する。
     *
     * @return 次の要素。無い場合はnull
     */
    CobolItem getNext() {
        return next;
    }

    /**
     * 待ち行列（または再利用を待つ空きリスト）で次に続く要素を設定する。
     *
     * @param next 次の要素。無い場合はnull
     */
    void setNext(CobolItem next) {
        this.next = next;
    }

    /**
     * 整列済みのブロックの最後の要素であるかを表すフラグを取得する。
     *
     * @return ブロックの最後の要素であれば0以外
     */
    int getEndOfBlock() {
        return endOfBlock;
    }

    /**
     * 整列済みのブロックの最後の要素であるかを表すフラグを設定する。
     *
     * @param endOfBlock ブロックの最後の要素であれば0以外
     */
    void setEndOfBlock(int endOfBlock) {
        this.endOfBlock = endOfBlock;
    }

    /**
     * このレコードの長さを取得する。
     *
     * @return レコード長
     */
    int getRecordSize() {
        return recordSize;
    }

    /**
     * このレコードの長さを設定する。
     *
     * @param recordSize レコード長
     */
    void setRecordSize(int recordSize) {
        this.recordSize = recordSize;
    }

    /**
     * 一時ファイルに書き出すときに各レコードの前に置く1バイトの値を取得する。読み込み時にこの値が{@code 0}以外であれば、ブロックの終端とみなす。
     *
     * @return 各レコードの前に置く1バイトの値
     */
    byte getBlockByte() {
        return blockByte;
    }

    /**
     * 一時ファイルに書き出すときに各レコードの前に置く1バイトの値を設定する。
     *
     * @param blockByte 各レコードの前に置く1バイトの値
     */
    void setBlockByte(byte blockByte) {
        this.blockByte = blockByte;
    }

    /**
     * 整列対象に加えた順にレコードへ振る通し番号を取得する。整列キーが等しいレコードの順序を保つために使う。
     *
     * @return 通し番号を格納する8バイトの領域
     */
    CobolDataStorage getUnique() {
        return unique;
    }

    /**
     * 整列対象に加えた順にレコードへ振る通し番号を設定する。
     *
     * @param unique 通し番号を格納する8バイトの領域
     */
    void setUnique(CobolDataStorage unique) {
        this.unique = unique;
    }

    /**
     * レコードのデータを取得する。
     *
     * @return レコードのデータ
     */
    CobolDataStorage getItem() {
        return item;
    }

    /**
     * レコードのデータを設定する。
     *
     * @param item レコードのデータ
     */
    void setItem(CobolDataStorage item) {
        this.item = item;
    }
}
