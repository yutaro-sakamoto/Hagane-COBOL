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
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;

/**
 * 行順編成のファイル（{@code ORGANIZATION LINE SEQUENTIAL}）を扱う{@link CobolFile}の具象実装。
 *
 * <p>1レコードを1行として読み書きする。書き込み時はレコード末尾の空白を取り除く（環境変数{@code COB_LS_FIXED}を設定した場合は取り除かない）。読み込み時は{@code CR}を無視して改行までをレコード領域に格納し、残りを空白で埋める。
 */
public class CobolLineSequentialFile extends CobolFile {

    /**
     * 行順編成のファイルのインスタンスを構築する。通常このコンストラクタは、生成されたJavaコードから{@link
     * CobolFileFactory#makeCobolFileInstance}を介して呼び出される。
     *
     * @param selectName {@code SELECT}句で指定された名前
     * @param fileStatus COBOLの{@code FILE STATUS}用ストレージ（2バイトのバッファ）
     * @param assign 割り当て名（ファイルパス）を保持するフィールド。特殊ファイルではnull
     * @param record レコード領域を表すフィールド
     * @param recordSize 可変長レコードの長さを保持するフィールド（{@code DEPENDING ON}の指定が無い場合はnull）
     * @param recordMin 最小レコード長
     * @param recordMax 最大レコード長
     * @param nkeys キーの数（このクラスでは{@code 0}）
     * @param keys キー記述子の配列（このクラスではnull）
     * @param organization ファイル編成（このクラスでは{@code COB_ORG_LINE_SEQUENTIAL}）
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
     */
    public CobolLineSequentialFile(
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
        super(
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

    @Override
    public int start_(int cond, AbstractCobolField key) {
        System.out.println("LineSeq.start");
        return 0;
    }

    @Override
    public int read_(AbstractCobolField key, int readOpts) {
        System.out.println("LineSeq.read");
        return 0;
    }

    @Override
    public int readNext(int readOpts) {
        int dataptr = 0;
        int n;
        int i = 0;
        CobolDataStorage data = this.record.getDataStorage();

        for (; ; ) {
            n = this.file.getc();
            if (n == -1) {
                if (i == 0) {
                    return COB_STATUS_10_END_OF_FILE;
                } else {
                    break;
                }
            }
            if (n == 0 && cob_ls_nulls != null) {
                n = this.file.getc();
                if (n == -1) {
                    return COB_STATUS_30_PERMANENT_ERROR;
                }
            } else {
                if (n == '\r') {
                    continue;
                }
                if (n == '\n') {
                    break;
                }
            }
            if (i < this.record.getSize()) {
                data.setByte(dataptr++, (byte) n);
                i++;
            }
        }
        if (i < this.record.getSize()) {
            for (int j = 0; i + j < this.record.getSize(); ++j) {
                data.setByte(i + j, (byte) ' ');
            }
        }
        if (this.record_size != null) {
            this.record_size.setInt(i);
        }
        return COB_STATUS_00_SUCCESS;
    }

    @Override
    public int write_(int opt) throws CobolStopRunException {
        int size;
        int i;

        /* determine the size to be written */
        if (cob_ls_fixed != null) {
            size = this.record.getSize();
        } else {
            CobolDataStorage data = this.record.getDataStorage();
            for (i = this.record.getSize() - 1; i >= 0; i--) {
                if (data.getByte(i) != ' ') {
                    break;
                }
            }
            size = i + 1;
        }

        if ((this.flag_select_features & COB_SELECT_LINAGE) != 0) {
            if (this.flag_needs_top) {
                this.flag_needs_top = false;
                Linage lingptr = this.linorkeyptr;
                for (i = 0; i < lingptr.getLinTop(); i++) {
                    this.file.putc((byte) '\n');
                }
            }
        }

        if ((opt & COB_WRITE_AFTER) != 0) {
            int ret = file_write_opt(opt);
            if (ret != 0) {
                return ret;
            }
            this.flag_needs_nl = true;
        }

        if (size != 0) {
            if (cob_ls_nulls != null) {
                int p = 0;
                CobolDataStorage data = this.record.getDataStorage();
                for (i = 0; i < size; ++i, ++p) {
                    if (data.getByte(p) < ' ') {
                        this.file.putc((byte) 0);
                    }
                    this.file.putc(data.getByte(p));
                }
            } else {
                if (!this.file.write(this.record.getDataStorage(), size)) {
                    return COB_STATUS_30_PERMANENT_ERROR;
                }
            }
        }

        if ((this.flag_select_features & COB_SELECT_LINAGE) != 0) {
            this.file.putc((byte) '\n');
        }

        if ((opt & COB_WRITE_BEFORE) != 0) {
            int ret = file_write_opt(opt);
            if (ret != 0) {
                return ret;
            }
            this.flag_needs_nl = false;
        }

        if (this.flag_needs_nl && (this.flag_select_features & COB_SELECT_LINAGE) == 0) {
            this.file.putc((byte) '\n');
            this.flag_needs_nl = false;
        }

        if (getEopStatus() != 0) {
            setEopStatus(0);
            CobolRuntimeException.setExceptionCode(0x0502);
            return COB_STATUS_52_EOP;
        }
        return COB_STATUS_00_SUCCESS;
    }

    @Override
    public int rewrite_(int opt) {
        System.out.println("LineSeq.rewrite");
        return 0;
    }

    @Override
    public int delete_() {
        System.out.println("LineSeq.delete");
        return 0;
    }
}
