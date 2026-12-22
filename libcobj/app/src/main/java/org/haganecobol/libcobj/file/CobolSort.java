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

import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;

/** {@code SORT}/{@code MERGE}文で使用する整列ファイル1つ分の作業状態を保持するクラス。 */
class CobolSort {
    private CobolFile pointer;
    private CobolItem empty;
    private CobolDataStorage sortReturn;
    private AbstractCobolField fnstatus;
    private int unique;
    private int retrieving;
    private int filesUsed;
    private int size;
    private int rSize;
    private int wSize;
    private int memory;
    private int destinationFile;
    private int retrievalQueue;
    private MemoryStruct[] queue = new MemoryStruct[4];
    private FileStruct[] file = new FileStruct[4];

    /** 4本のメモリ上のキューと4つの一時ファイルの管理領域を確保して、作業状態を初期化する。 */
    CobolSort() {
        for (int i = 0; i < 4; ++i) {
            this.queue[i] = new MemoryStruct();
            this.file[i] = new FileStruct();
        }
    }

    /**
     * この作業状態を使う整列ファイルを取得する。
     *
     * @return 整列ファイル
     */
    CobolFile getPointer() {
        return pointer;
    }

    /**
     * この作業状態を使う整列ファイルを設定する。
     *
     * @param pointer 整列ファイル
     */
    void setPointer(CobolFile pointer) {
        this.pointer = pointer;
    }

    /**
     * 再利用できる空きレコード要素のリストの先頭を取得する。
     *
     * @return 空きレコード要素のリストの先頭。無ければnull
     */
    CobolItem getEmpty() {
        return empty;
    }

    /**
     * 再利用できる空きレコード要素のリストの先頭を設定する。
     *
     * @param empty 空きレコード要素のリストの先頭。無ければnull
     */
    void setEmpty(CobolItem empty) {
        this.empty = empty;
    }

    /**
     * 特殊レジスタ{@code SORT-RETURN}の格納領域を取得する。
     *
     * @return {@code SORT-RETURN}の格納領域
     */
    CobolDataStorage getSortReturn() {
        return sortReturn;
    }

    /**
     * 特殊レジスタ{@code SORT-RETURN}の格納領域を設定する。
     *
     * @param sortReturn {@code SORT-RETURN}の格納領域
     */
    void setSortReturn(CobolDataStorage sortReturn) {
        this.sortReturn = sortReturn;
    }

    /**
     * 整列ファイルのファイル状態を格納するデータ項目を取得する。
     *
     * @return ファイル状態を格納するデータ項目
     */
    AbstractCobolField getFnstatus() {
        return fnstatus;
    }

    /**
     * 整列ファイルのファイル状態を格納するデータ項目を設定する。
     *
     * @param fnstatus ファイル状態を格納するデータ項目
     */
    void setFnstatus(AbstractCobolField fnstatus) {
        this.fnstatus = fnstatus;
    }

    /**
     * 次に投入するレコードに付ける通し番号を取得する。<br>
     * 通し番号は、キーが等しいレコードを投入順に並べるために使う。
     *
     * @return 次に付ける通し番号
     */
    int getUnique() {
        return unique;
    }

    /**
     * 次に投入するレコードに付ける通し番号を設定する。<br>
     * 通し番号は、キーが等しいレコードを投入順に並べるために使う。
     *
     * @param unique 次に付ける通し番号
     */
    void setUnique(int unique) {
        this.unique = unique;
    }

    /**
     * レコードの取り出しを始めたかどうかを取得する。
     *
     * @return 取り出しを始めていれば0以外
     */
    int getRetrieving() {
        return retrieving;
    }

    /**
     * レコードの取り出しを始めたかどうかを設定する。
     *
     * @param retrieving 取り出しを始めていれば0以外
     */
    void setRetrieving(int retrieving) {
        this.retrieving = retrieving;
    }

    /**
     * 一時ファイルを使用しているかどうかを取得する。
     *
     * @return 一時ファイルを使用していれば0以外
     */
    int getFilesUsed() {
        return filesUsed;
    }

    /**
     * 一時ファイルを使用しているかどうかを設定する。
     *
     * @param filesUsed 一時ファイルを使用していれば0以外
     */
    void setFilesUsed(int filesUsed) {
        this.filesUsed = filesUsed;
    }

    /**
     * レコードの長さ（バイト数）を取得する。
     *
     * @return レコードの長さ
     */
    int getSize() {
        return size;
    }

    /**
     * レコードの長さ（バイト数）を設定する。
     *
     * @param size レコードの長さ
     */
    void setSize(int size) {
        this.size = size;
    }

    /**
     * レコードの長さに通し番号の8バイトを加えた長さを取得する。
     *
     * @return レコードと通し番号の長さ
     */
    int getrSize() {
        return rSize;
    }

    /**
     * レコードの長さに通し番号の8バイトを加えた長さを設定する。
     *
     * @param rSize レコードと通し番号の長さ
     */
    void setrSize(int rSize) {
        this.rSize = rSize;
    }

    /**
     * 一時ファイルに書き出す1件の長さ（区切りの1バイト、通し番号の8バイト、レコードの合計）を取得する。
     *
     * @return 一時ファイルに書き出す1件の長さ
     */
    int getwSize() {
        return wSize;
    }

    /**
     * 一時ファイルに書き出す1件の長さ（区切りの1バイト、通し番号の8バイト、レコードの合計）を設定する。
     *
     * @param wSize 一時ファイルに書き出す1件の長さ
     */
    void setwSize(int wSize) {
        this.wSize = wSize;
    }

    /**
     * メモリ上のキューに保持するレコード数の上限を取得する。
     *
     * @return 保持するレコード数の上限
     */
    int getMemory() {
        return memory;
    }

    /**
     * メモリ上のキューに保持するレコード数の上限を設定する。
     *
     * @param memory 保持するレコード数の上限
     */
    void setMemory(int memory) {
        this.memory = memory;
    }

    /**
     * 次にレコードのブロックを書き出す一時ファイルの番号を取得する。
     *
     * @return 書き出し先の一時ファイルの番号
     */
    int getDestinationFile() {
        return destinationFile;
    }

    /**
     * 次にレコードのブロックを書き出す一時ファイルの番号を設定する。
     *
     * @param destinationFile 書き出し先の一時ファイルの番号
     */
    void setDestinationFile(int destinationFile) {
        this.destinationFile = destinationFile;
    }

    /**
     * レコードを取り出すキュー（一時ファイルを使う場合はその番号）を取得する。
     *
     * @return 取り出し元のキューの番号
     */
    int getRetrievalQueue() {
        return retrievalQueue;
    }

    /**
     * レコードを取り出すキュー（一時ファイルを使う場合はその番号）を設定する。
     *
     * @param retrievalQueue 取り出し元のキューの番号
     */
    void setRetrievalQueue(int retrievalQueue) {
        this.retrievalQueue = retrievalQueue;
    }

    /**
     * メモリ上でレコードを併合する4本のキューを取得する。
     *
     * @return 4本のキューの配列
     */
    MemoryStruct[] getQueue() {
        return queue;
    }

    /**
     * メモリ上でレコードを併合する4本のキューを設定する。
     *
     * @param queue 4本のキューの配列
     */
    void setQueue(MemoryStruct[] queue) {
        this.queue = queue;
    }

    /**
     * レコードのブロックを書き出す4つの一時ファイルを取得する。
     *
     * @return 4つの一時ファイルの配列
     */
    FileStruct[] getFile() {
        return file;
    }

    /**
     * レコードのブロックを書き出す4つの一時ファイルを設定する。
     *
     * @param file 4つの一時ファイルの配列
     */
    void setFile(FileStruct[] file) {
        this.file = file;
    }
}
