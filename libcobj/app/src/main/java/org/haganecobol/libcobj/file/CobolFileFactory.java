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

/**
 * 生成されたJavaコードが{@link CobolFile}のインスタンスを作るためのファクトリ。
 */
public class CobolFileFactory {

    /**
     * ファイル編成に応じた{@link CobolFile}のサブクラスのインスタンスを生成する。順編成は{@link
     * CobolSequentialFile}、行順編成は{@link CobolLineSequentialFile}、相対編成は{@link
     * CobolRelativeFile}、索引編成は{@link CobolIndexedFile}を生成し、それ以外（整列併合用ファイル）は{@link
     * CobolFile}を生成する。引数はそのままコンストラクタに渡す。
     *
     * @param selectName {@code SELECT}句で指定された名前
     * @param fileStatus COBOLの{@code FILE STATUS}用ストレージ（2バイトのバッファ）
     * @param assign 割り当て名（ファイルパス）を保持するフィールド。特殊ファイルではnull
     * @param record レコード領域を表すフィールド
     * @param recordSize 可変長レコードの長さを保持するフィールド（{@code DEPENDING ON}の指定が無い場合はnull）
     * @param recordMin 最小レコード長
     * @param recordMax 最大レコード長
     * @param nkeys キーの数（相対編成と索引編成以外では{@code 0}）
     * @param keys キー記述子の配列（相対編成では要素{@code 0}が相対キー、索引編成では要素{@code 0}が主キー）。キーが無い場合はnull
     * @param organization ファイル編成（{@code COB_ORG_*}）。生成するクラスの選択に使う
     * @param accessMode アクセスモード（{@code COB_ACCESS_*}）
     * @param lockMode ロックモード（{@code COB_LOCK_*}）
     * @param openMode 初期オープンモード（生成コードは{@code COB_OPEN_CLOSED}を渡す）
     * @param flagOptional ファイルが{@code OPTIONAL}と宣言されているか
     * @param lastOpenMode 直近のオープンモード（{@link CobolFile}のコンストラクタでは使用しない）
     * @param special 特殊ファイルの種類（{@code COB_SPECIAL_*}）
     * @param flagNonexistent ファイルが現在存在しないと判明しているか
     * @param flagEndOfFile ファイル終端に達しているか
     * @param flagBeginOfFile ファイル先頭に位置しているか
     * @param flagFirstRead 次の読み込みが最初の読み込みか
     * @param flagReadDone 直前の読み込みが成功したか
     * @param flagSelectFeatures {@code SELECT}句の機能フラグの論理和（{@code COB_SELECT_*}）
     * @param flagNeedsNl 末尾の改行の出力が必要か
     * @param flagNeedsTop {@code LINAGE}の上部余白の出力が必要か
     * @param fileVersion ファイル形式のバージョン（生成コードは{@code COB_FILE_VERSION}を渡す）
     * @return 生成したファイルのインスタンス
     */
    public static CobolFile makeCobolFileInstance(
            String selectName,
            byte[] fileStatus,
            AbstractCobolField assign,
            AbstractCobolField record,
            AbstractCobolField recordSize,
            int recordMin,
            int recordMax,
            int nkeys,
            CobolFileKey[] keys,
            char organization,
            char accessMode,
            char lockMode,
            char openMode,
            boolean flagOptional,
            char lastOpenMode,
            char special,
            boolean flagNonexistent,
            boolean flagEndOfFile,
            boolean flagBeginOfFile,
            char flagFirstRead,
            boolean flagReadDone,
            char flagSelectFeatures,
            boolean flagNeedsNl,
            boolean flagNeedsTop,
            char fileVersion) {
        switch (organization) {
            case CobolFile.COB_ORG_SEQUENTIAL:
                return new CobolSequentialFile(
                        selectName,
                        fileStatus,
                        assign,
                        record,
                        recordSize,
                        recordMin,
                        recordMax,
                        nkeys,
                        keys,
                        organization,
                        accessMode,
                        lockMode,
                        openMode,
                        flagOptional,
                        lastOpenMode,
                        special,
                        flagNonexistent,
                        flagEndOfFile,
                        flagBeginOfFile,
                        flagFirstRead,
                        flagReadDone,
                        flagSelectFeatures,
                        flagNeedsNl,
                        flagNeedsTop,
                        fileVersion);
            case CobolFile.COB_ORG_LINE_SEQUENTIAL:
                return new CobolLineSequentialFile(
                        selectName,
                        fileStatus,
                        assign,
                        record,
                        recordSize,
                        recordMin,
                        recordMax,
                        nkeys,
                        keys,
                        organization,
                        accessMode,
                        lockMode,
                        openMode,
                        flagOptional,
                        lastOpenMode,
                        special,
                        flagNonexistent,
                        flagEndOfFile,
                        flagBeginOfFile,
                        flagFirstRead,
                        flagReadDone,
                        flagSelectFeatures,
                        flagNeedsNl,
                        flagNeedsTop,
                        fileVersion);
            case CobolFile.COB_ORG_RELATIVE:
                return new CobolRelativeFile(
                        selectName,
                        fileStatus,
                        assign,
                        record,
                        recordSize,
                        recordMin,
                        recordMax,
                        nkeys,
                        keys,
                        organization,
                        accessMode,
                        lockMode,
                        openMode,
                        flagOptional,
                        lastOpenMode,
                        special,
                        flagNonexistent,
                        flagEndOfFile,
                        flagBeginOfFile,
                        flagFirstRead,
                        flagReadDone,
                        flagSelectFeatures,
                        flagNeedsNl,
                        flagNeedsTop,
                        fileVersion);
            case CobolFile.COB_ORG_INDEXED:
                return new CobolIndexedFile(
                        selectName,
                        fileStatus,
                        assign,
                        record,
                        recordSize,
                        recordMin,
                        recordMax,
                        nkeys,
                        keys,
                        organization,
                        accessMode,
                        lockMode,
                        openMode,
                        flagOptional,
                        lastOpenMode,
                        special,
                        flagNonexistent,
                        flagEndOfFile,
                        flagBeginOfFile,
                        flagFirstRead,
                        flagReadDone,
                        flagSelectFeatures,
                        flagNeedsNl,
                        flagNeedsTop,
                        fileVersion);
            default:
                return new CobolFile(
                        selectName,
                        fileStatus,
                        assign,
                        record,
                        recordSize,
                        recordMin,
                        recordMax,
                        nkeys,
                        keys,
                        organization,
                        accessMode,
                        lockMode,
                        openMode,
                        flagOptional,
                        lastOpenMode,
                        special,
                        flagNonexistent,
                        flagEndOfFile,
                        flagBeginOfFile,
                        flagFirstRead,
                        flagReadDone,
                        flagSelectFeatures,
                        flagNeedsNl,
                        flagNeedsTop,
                        fileVersion);
        }
    }
}
