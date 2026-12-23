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

/** 整列処理でメモリ上に保持するレコードのキュー（{@link CobolItem}の連結リスト）。<br>
 * 現在は{@link CobolFileSort}がJavaの標準ライブラリで整列するため使用していない。
 */
class MemoryStruct {
    private CobolItem first;
    private CobolItem last;
    private int count;

    /** 空のキューを作成する。 */
    MemoryStruct() {
        this.first = null;
        this.last = null;
    }

    /**
     * キューの先頭の要素を取得する。
     *
     * @return 先頭の要素。キューが空の場合はnull
     */
    CobolItem getFirst() {
        return first;
    }

    /**
     * キューの先頭の要素を設定する。
     *
     * @param first 先頭の要素
     */
    void setFirst(CobolItem first) {
        this.first = first;
    }

    /**
     * キューの末尾の要素を取得する。
     *
     * @return 末尾の要素
     */
    CobolItem getLast() {
        return last;
    }

    /**
     * キューの末尾の要素を設定する。
     *
     * @param last 末尾の要素
     */
    void setLast(CobolItem last) {
        this.last = last;
    }

    /**
     * キューに含まれる要素の数を取得する。
     *
     * @return 要素の数
     */
    int getCount() {
        return count;
    }

    /**
     * キューに含まれる要素の数を設定する。
     *
     * @param count 要素の数
     */
    void setCount(int count) {
        this.count = count;
    }
}
