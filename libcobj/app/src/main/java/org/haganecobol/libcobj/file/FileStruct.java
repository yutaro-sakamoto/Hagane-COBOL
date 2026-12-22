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

/**
 * 整列処理がメモリに収まらないときに使う作業ファイルと、そこに書き出した整列済みブロックの数を保持するクラス。<br>
 * 現在は{@link CobolFileSort}がJavaの標準ライブラリで整列するため使用していない。
 */
class FileStruct {
    private FileIO fp;
    private int count;

    /**
     * 作業ファイルを取得する。
     *
     * @return 作業ファイル。まだ作成していない場合はnull
     */
    FileIO getFp() {
        return fp;
    }

    /**
     * 作業ファイルを設定する。
     *
     * @param fp 作業ファイル
     */
    void setFp(FileIO fp) {
        this.fp = fp;
    }

    /**
     * 作業ファイルに書き出した整列済みブロックの数を取得する。
     *
     * @return 整列済みブロックの数
     */
    int getCount() {
        return count;
    }

    /**
     * 作業ファイルに書き出した整列済みブロックの数を設定する。
     *
     * @param count 整列済みブロックの数
     */
    void setCount(int count) {
        this.count = count;
    }
}
