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

import java.io.IOException;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;

/**
 * 順編成のファイル（{@code ORGANIZATION SEQUENTIAL}）を扱う{@link CobolFile}の具象実装。
 *
 * <p>レコード領域をそのままファイルに書き込む。最小レコード長と最大レコード長が異なる場合は、各レコードの前にレコード長を書き込む。その形式は環境変数{@code COB_VARSEQ_FORMAT}で選び、デフォルトは4バイトのビッグエンディアンの整数である。
 */
public class CobolSequentialFile extends CobolFile {

    /** 2バイトのレコード長で表せる最大のレコード長 */
    private static final int MAX_BE16_RECORD_SIZE = 0xFFFF;

    /**
     * 順編成のファイルのインスタンスを構築する。通常このコンストラクタは、生成されたJavaコードから{@link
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
     * @param organization ファイル編成（このクラスでは{@code COB_ORG_SEQUENTIAL}）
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
    public CobolSequentialFile(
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

    /** レコード長を2バイトで格納する形式かを返す。 */
    private static boolean isBe16Header() {
        return cob_varseq_format == VARSEQ_FORMAT_BE16_NUL
                || cob_varseq_format == VARSEQ_FORMAT_BE16;
    }

    /** 各レコードの前に置くレコード長の領域のバイト数を返す。 */
    private static int headerSize() {
        return cob_varseq_format == VARSEQ_FORMAT_BE16 ? 2 : 4;
    }

    /** 4バイトのレコード長のバイトオーダーを返す。 */
    private static ByteOrder headerByteOrder() {
        return cob_varseq_format == VARSEQ_FORMAT_NATIVE32
                ? ByteOrder.nativeOrder()
                : ByteOrder.BIG_ENDIAN;
    }

    /** 設定された形式のレコード長の領域から、レコード長を取り出す。 */
    private static int decodeRecordSize(byte[] header) {
        ByteBuffer buffer = ByteBuffer.wrap(header);
        if (isBe16Header()) {
            return Short.toUnsignedInt(buffer.getShort());
        }
        return buffer.order(headerByteOrder()).getInt();
    }

    /** レコード長を、設定された形式のレコード長の領域に変換する。 */
    private static byte[] encodeRecordSize(int size) {
        byte[] header = new byte[headerSize()];
        ByteBuffer buffer = ByteBuffer.wrap(header);
        if (isBe16Header()) {
            buffer.putShort((short) size);
        } else {
            buffer.order(headerByteOrder()).putInt(size);
        }
        return header;
    }

    @Override
    public int start_(int cond, AbstractCobolField key) {
        System.out.println("Seq.start");
        return 0;
    }

    @Override
    public int read_(AbstractCobolField key, int readOpts) {
        System.out.println("Seq.read");
        return 0;
    }

    @Override
    public int readNext(int readOpts) {
        this.file.seekInit();

        if (this.record_min != this.record_max) {
            byte[] header = new byte[headerSize()];
            if (this.file.read(header, header.length) != 1) {
                if (this.file.isAtEnd()) {
                    return COB_STATUS_10_END_OF_FILE;
                } else {
                    return COB_STATUS_30_PERMANENT_ERROR;
                }
            }
            int size = decodeRecordSize(header);
            size = Math.max(size, this.record_min);
            size = Math.min(size, this.record_max);
            this.record.setSize(size);
        }

        try {
            int bytesread = this.file.read(this.record.getDataStorage(), this.record.getSize());
            if (bytesread != this.record.getSize()) {
                if (bytesread == 0) {
                    return COB_STATUS_10_END_OF_FILE;
                } else {
                    return COB_STATUS_04_SUCCESS_INCOMPLETE;
                }
            }
        } catch (IOException e) {
            return COB_STATUS_30_PERMANENT_ERROR;
        }
        return COB_STATUS_00_SUCCESS;
    }

    @Override
    public int write_(int opt) throws CobolStopRunException {
        int ret;
        boolean isVariable = this.record_min != this.record_max;

        // 2バイトに収まらないレコード長を切り捨てて書くと、以降のレコードが読めなくなる
        if (isVariable && isBe16Header() && this.record.getSize() > MAX_BE16_RECORD_SIZE) {
            return COB_STATUS_44_RECORD_OVERFLOW;
        }

        this.file.seekInit();

        /* WRITE AFTER */
        if ((opt & COB_WRITE_AFTER) != 0) {
            ret = file_write_opt(opt);
            if (ret != 0) {
                return ret;
            }
        }

        if (isVariable) {
            byte[] header = encodeRecordSize(this.record.getSize());
            if (!this.file.write(header, header.length)) {
                return COB_STATUS_30_PERMANENT_ERROR;
            }
        }

        /* write the record */
        if (!this.file.write(this.record.getDataStorage(), this.record.getSize())) {
            return COB_STATUS_30_PERMANENT_ERROR;
        }

        /* WRITE BEFORE */
        if ((opt & COB_WRITE_BEFORE) != 0) {
            ret = this.file_write_opt(opt);
            if (ret != 0) {
                return ret;
            }
            this.flag_needs_nl = false;
        }
        return 0;
    }

    @Override
    public int rewrite_(int opt) {
        if (!this.file.seek(-this.record.getSize(), FileIO.SEEK_CUR)) {
            return COB_STATUS_30_PERMANENT_ERROR;
        }
        if (!this.file.write(this.record.getDataStorage(), this.record.getSize())) {
            return COB_STATUS_30_PERMANENT_ERROR;
        }
        return COB_STATUS_00_SUCCESS;
    }

    @Override
    public int delete_() {
        System.out.println("Seq.delete");
        return 0;
    }
}
