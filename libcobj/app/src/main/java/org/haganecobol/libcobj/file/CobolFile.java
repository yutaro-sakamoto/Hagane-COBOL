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

import java.io.Closeable;
import java.io.IOException;
import java.nio.channels.FileChannel;
import java.nio.channels.NonWritableChannelException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.nio.file.StandardOpenOption;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.LinkedHashSet;
import java.util.Map;
import java.util.Set;
import org.haganecobol.libcobj.common.CobolModule;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.exceptions.CobolExceptionId;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;
import org.haganecobol.libcobj.telemetry.CobolTelemetry;

/** INDEXED, RELATIVE, SEQUENTIAL, LINE SEQUENTIAL等のCOBOLの ファイルを実装するための基底クラス */
public class CobolFile {
    /** 編成：順編成（{@code ORGANIZATION SEQUENTIAL}）。 */
    public static final int COB_ORG_SEQUENTIAL = 0;

    /** 編成：行順編成（{@code ORGANIZATION LINE SEQUENTIAL}）。 */
    public static final int COB_ORG_LINE_SEQUENTIAL = 1;

    /** 編成：相対編成（{@code ORGANIZATION RELATIVE}）。 */
    public static final int COB_ORG_RELATIVE = 2;

    /** 編成：索引編成（{@code ORGANIZATION INDEXED}）。 */
    public static final int COB_ORG_INDEXED = 3;

    /** 編成：整列併合用ファイル（{@code SD}で定義したファイル）。 */
    public static final int COB_ORG_SORT = 4;

    /** ファイル編成の種類の数（{@code COB_ORG_*}の値の上限）。 */
    protected static final int COB_ORG_MAX = 5;

    /** アクセスモード：順次アクセス（{@code ACCESS MODE SEQUENTIAL}）。 */
    public static final int COB_ACCESS_SEQUENTIAL = 1;

    /** アクセスモード：動的アクセス（{@code ACCESS MODE DYNAMIC}）。 */
    public static final int COB_ACCESS_DYNAMIC = 2;

    /** アクセスモード：乱アクセス（{@code ACCESS MODE RANDOM}）。 */
    public static final int COB_ACCESS_RANDOM = 3;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code OPEN}。 */
    protected static final int COB_IO_OPEN = 0;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code READ}。 */
    protected static final int COB_IO_READ = 1;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code WRITE}。 */
    protected static final int COB_IO_WRITE = 2;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code CLOSE}。 */
    protected static final int COB_IO_CLOSE = 3;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code DELETE}。 */
    protected static final int COB_IO_DELETE = 4;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code REWRITE}。 */
    protected static final int COB_IO_REWRITE = 5;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code START}。 */
    protected static final int COB_IO_START = 6;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code COMMIT}。 */
    protected static final int COB_IO_COMMIT = 7;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code ROLLBACK}。 */
    protected static final int COB_IO_ROLLBACK = 8;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code UNLOCK}。 */
    protected static final int COB_IO_UNLOCK = 9;

    /** 外部ファイルハンドラ（{@link #invokeFun}）に渡す操作の種類：{@code DELETE FILE}。 */
    protected static final int COB_IO_DELETE_FILE = 10;

    /** オープンモード：クローズしている。 */
    public static final int COB_OPEN_CLOSED = 0;

    /** オープンモード：入力（{@code OPEN INPUT}）。 */
    public static final int COB_OPEN_INPUT = 1;

    /** オープンモード：出力（{@code OPEN OUTPUT}）。 */
    public static final int COB_OPEN_OUTPUT = 2;

    /** オープンモード：入出力（{@code OPEN I-O}）。 */
    public static final int COB_OPEN_I_O = 3;

    /** オープンモード：拡張（{@code OPEN EXTEND}）。 */
    public static final int COB_OPEN_EXTEND = 4;

    /** オープンモード：{@code CLOSE WITH LOCK}でクローズしたため、再びオープンできない。 */
    public static final int COB_OPEN_LOCKED = 5;

    /** {@code CLOSE}のオプション：指定なし。 */
    public static final int COB_CLOSE_NORMAL = 0;

    /** {@code CLOSE}のオプション：{@code WITH LOCK}。 */
    public static final int COB_CLOSE_LOCK = 1;

    /** {@code CLOSE}のオプション：{@code WITH NO REWIND}。 */
    public static final int COB_CLOSE_NO_REWIND = 2;

    /** {@code CLOSE}のオプション：{@code REEL}または{@code UNIT}。 */
    public static final int COB_CLOSE_UNIT = 3;

    /** {@code CLOSE}のオプション：{@code REEL}または{@code UNIT}と{@code FOR REMOVAL}。 */
    public static final int COB_CLOSE_UNIT_REMOVAL = 4;

    /** {@code WRITE}のオプションのうち、行数またはチャネル番号を保持する下位ビットのマスク。 */
    public static final int COB_WRITE_MASK = 0x0000ffff;

    /** {@code WRITE}のオプション：{@code ADVANCING}で行数を指定した。 */
    public static final int COB_WRITE_LINES = 0x00010000;

    /** {@code WRITE}のオプション：改ページする（{@code ADVANCING PAGE}）。 */
    public static final int COB_WRITE_PAGE = 0x00020000;

    /** {@code WRITE}のオプション：{@code ADVANCING}でチャネル（{@code C01}〜{@code C12}）を指定した。 */
    public static final int COB_WRITE_CHANNEL = 0x00040000;

    /** {@code WRITE}のオプション：レコードの前に行送りする（{@code AFTER ADVANCING}）。 */
    public static final int COB_WRITE_AFTER = 0x00100000;

    /** {@code WRITE}のオプション：レコードの後に行送りする（{@code BEFORE ADVANCING}）。 */
    public static final int COB_WRITE_BEFORE = 0x00200000;

    /** {@code WRITE}のオプション：{@code AT END-OF-PAGE}が指定されている。 */
    public static final int COB_WRITE_EOP = 0x00400000;

    /** {@code WRITE}のオプション：レコードをロックする（{@code WITH LOCK}）。 */
    public static final int COB_WRITE_LOCK = 0x00800000;

    /** {@code READ}のオプション：次のレコードを読む（{@code NEXT}）。 */
    public static final int COB_READ_NEXT = 0x01;

    /** {@code READ}のオプション：前のレコードを読む（{@code PREVIOUS}）。 */
    public static final int COB_READ_PREVIOUS = 0x2;

    /** {@code READ}のオプション：先頭のレコードを読む。 */
    public static final int COB_READ_FIRST = 0x04;

    /** {@code READ}のオプション：末尾のレコードを読む。 */
    public static final int COB_READ_LAST = 0x08;

    /** {@code READ}のオプション：レコードをロックする（{@code WITH LOCK}）。 */
    public static final int COB_READ_LOCK = 0x10;

    /** {@code READ}のオプション：レコードをロックしない（{@code WITH NO LOCK}）。 */
    public static final int COB_READ_NO_LOCK = 0x20;

    /** {@code READ}のオプション：{@code WITH KEPT LOCK}。 */
    public static final int COB_READ_KEPT_LOCK = 0x40;

    /** {@code READ}のオプション：ロックの解除を待つ（{@code WITH WAIT}）。 */
    public static final int COB_READ_WAIT_LOCK = 0x80;

    /** {@code READ}のオプション：ロックを無視する（{@code WITH IGNORE LOCK}、{@code IGNORING LOCK}）。 */
    public static final int COB_READ_IGNORE_LOCK = 0x100;

    /** 利用者定義のファイルハンドラを指定する環境変数の名前。現在は使用していない。 */
    protected static final String TIS_DEFINE_USERFH = "OC_USERFH";

    /** 値が{@code yes}のとき、存在しないファイルを{@code OPEN I-O}で作成することを指定する環境変数の名前。 */
    protected static final String COB_IO_CREATES = "OC_IO_CREATES";

    /** 値が{@code yes}のとき、存在しないファイルを{@code OPEN EXTEND}で作成することを指定する環境変数の名前。 */
    protected static final String COB_EXTEND_CREATES = "OC_EXTEND_CREATES";

    /** ファイル状態{@code 00}：正常終了。 */
    protected static final int COB_STATUS_00_SUCCESS = 0;

    /** ファイル状態{@code 02}：正常終了（重複が許された副キーの値が重複している）。 */
    protected static final int COB_STATUS_02_SUCCESS_DUPLICATE = 2;

    /** ファイル状態{@code 04}：正常終了（読み込んだレコードの長さがレコード記述と合わない）。 */
    protected static final int COB_STATUS_04_SUCCESS_INCOMPLETE = 4;

    /** ファイル状態{@code 05}：正常終了（{@code OPTIONAL}のファイルが存在しない）。 */
    protected static final int COB_STATUS_05_SUCCESS_OPTIONAL = 5;

    /** ファイル状態{@code 07}：正常終了（{@code NO REWIND}や{@code REEL}/{@code UNIT}の指定が、リールや装置の概念が無いファイルに対して行われた）。 */
    protected static final int COB_STATUS_07_SUCCESS_NO_UNIT = 7;

    /** ファイル状態{@code 10}：ファイルの終端に達した（{@code AT END}条件）。 */
    protected static final int COB_STATUS_10_END_OF_FILE = 10;

    /** ファイル状態{@code 14}：相対レコード番号が相対キー項目に収まらない。 */
    protected static final int COB_STATUS_14_OUT_OF_KEY_RANGE = 14;

    /** ファイル状態{@code 21}：キーが不正である（順次アクセスでのキーの順序誤り、{@code REWRITE}での主キーの変更など）。 */
    protected static final int COB_STATUS_21_KEY_INVALID = 21;

    /** ファイル状態{@code 22}：同じキーのレコードが既に存在する。 */
    protected static final int COB_STATUS_22_KEY_EXISTS = 22;

    /** ファイル状態{@code 23}：指定したキーのレコードが存在しない。 */
    protected static final int COB_STATUS_23_KEY_NOT_EXISTS = 23;

    /** ファイル状態{@code 30}：永続的なエラー。 */
    protected static final int COB_STATUS_30_PERMANENT_ERROR = 30;

    /** ファイル状態{@code 31}：ファイル名が不整合である。 */
    protected static final int COB_STATUS_31_INCONSISTENT_FILENAME = 31;

    /** ファイル状態{@code 34}：ファイルの境界を越えて書き込もうとした。 */
    protected static final int COB_STATUS_34_BOUNDARY_VIOLATION = 34;

    /** ファイル状態{@code 35}：{@code OPTIONAL}でないファイルが存在しない。 */
    protected static final int COB_STATUS_35_NOT_EXISTS = 35;

    /** ファイル状態{@code 37}：ファイルへのアクセスが許可されていない。 */
    protected static final int COB_STATUS_37_PERMISSION_DENIED = 37;

    /** ファイル状態{@code 38}：{@code CLOSE WITH LOCK}でクローズしたファイルをオープンしようとした。 */
    protected static final int COB_STATUS_38_CLOSED_WITH_LOCK = 38;

    /** ファイル状態{@code 39}：ファイルの属性がプログラムの定義と一致しない。 */
    protected static final int COB_STATUS_39_CONFLICT_ATTRIBUTE = 39;

    /** ファイル状態{@code 41}：ファイルが既にオープンされている。 */
    protected static final int COB_STATUS_41_ALREADY_OPEN = 41;

    /** ファイル状態{@code 42}：ファイルがオープンされていない。 */
    protected static final int COB_STATUS_42_NOT_OPEN = 42;

    /** ファイル状態{@code 43}：{@code REWRITE}/{@code DELETE}の前に{@code READ}が成功していない。 */
    protected static final int COB_STATUS_43_READ_NOT_DONE = 43;

    /** ファイル状態{@code 44}：レコード長が許される範囲外である。 */
    protected static final int COB_STATUS_44_RECORD_OVERFLOW = 44;

    /** ファイル状態{@code 46}：読み込みに失敗した（ファイルの終端に達した後の順次{@code READ}など）。 */
    protected static final int COB_STATUS_46_READ_ERROR = 46;

    /** ファイル状態{@code 47}：入力が許されないオープンモードで{@code READ}/{@code START}を実行した。 */
    protected static final int COB_STATUS_47_INPUT_DENIED = 47;

    /** ファイル状態{@code 48}：出力が許されないオープンモードで{@code WRITE}を実行した。 */
    protected static final int COB_STATUS_48_OUTPUT_DENIED = 48;

    /** ファイル状態{@code 49}：{@code I-O}以外のオープンモードで{@code REWRITE}/{@code DELETE}を実行した。 */
    protected static final int COB_STATUS_49_I_O_DENIED = 49;

    /** ファイル状態{@code 51}：レコードが他のファイル結合子によってロックされている。 */
    protected static final int COB_STATUS_51_RECORD_LOCKED = 51;

    /** ファイル状態{@code 52}：改ページ条件（{@code END-OF-PAGE}）が発生した。 */
    protected static final int COB_STATUS_52_EOP = 52;

    /** ファイル状態{@code 57}：{@code LINAGE}句の値が不正である。 */
    protected static final int COB_STATUS_57_I_O_LINAGE = 57;

    /** ファイル状態{@code 61}：ファイルの共有で競合が発生した。 */
    protected static final int COB_STATUS_61_FILE_SHARING = 61;

    /** ファイル状態{@code 91}：実行時ライブラリがこの操作に対応するよう構成されていない。 */
    protected static final int COB_STATUS_91_NOT_AVAILABLE = 91;

    /**
     * File status 92: Version incompatibility.
     * Indicates that the file operation failed due to a version mismatch between the file and the program.
     */
    protected static final int COB_STATUS_92_VERSION_INCOMPATIBLE = 92;

    // ==============================================
    // The following constants must not be equal
    // to any of the above constants `COB_STATUS_*`

    /** {@link #open_}が返す内部エラーコード：ファイルが存在しない（{@code errno}の{@code ENOENT}に相当）。 */
    protected static final int ENOENT = 1002;

    /** {@link #open_}が返す内部エラーコード：ファイル記述子が不正である（{@code errno}の{@code EBADF}に相当）。 */
    protected static final int EBADF = 1009;

    /** {@link #open_}が返す内部エラーコード：アクセスが許可されていない（{@code errno}の{@code EACCES}に相当）。 */
    protected static final int EACCESS = 1013;

    /** 内部エラーコード：ディレクトリである（{@code errno}の{@code EISDIR}に相当）。 */
    protected static final int EISDIR = 1021;

    /** 内部エラーコード：読み取り専用のファイルシステムである（{@code errno}の{@code EROFS}に相当）。 */
    protected static final int EROFS = 1030;

    /** 内部エラーコード：資源が一時的に利用できない（{@code errno}の{@code EAGAIN}に相当）。 */
    protected static final int EAGAIN = 1011;

    // ==============================================

    /** {@link #open_}が返す内部エラーコード：{@code LINAGE}句の値が不正である。 */
    protected static final int COB_LINAGE_INVALID = 16384;

    /** 内部エラーコード：実行時ライブラリが構成されていない機能を要求された。現在は使用していない。 */
    protected static final int COB_NOT_CONFIGURED = 32768;

    /** 特殊ファイルの種類：特殊ファイルではない通常のファイル。 */
    public static final int COB_SPECIAL_NONE = 0;

    /** 特殊ファイルの種類：標準入力に割り当てたファイル（{@code ASSIGN TO KEYBOARD}）。 */
    public static final int COB_SPECIAL_KEYBOARD = 1;

    /** 特殊ファイルの種類：標準出力に割り当てたファイル（{@code ASSIGN TO DISPLAY}）。 */
    public static final int COB_SPECIAL_DISPLAY = 2;

    /** {@code START}/{@code READ}の比較条件：キーが等しい（{@code =}）。 */
    public static final int COB_EQ = 1;

    /** {@code START}/{@code READ}の比較条件：キーが小さい（{@code <}）。 */
    public static final int COB_LT = 2;

    /** {@code START}/{@code READ}の比較条件：キーが小さいか等しい（{@code <=}）。 */
    public static final int COB_LE = 3;

    /** {@code START}/{@code READ}の比較条件：キーが大きい（{@code >}）。 */
    public static final int COB_GT = 4;

    /** {@code START}/{@code READ}の比較条件：キーが大きいか等しい（{@code >=}）。 */
    public static final int COB_GE = 5;

    /** {@code START}/{@code READ}の比較条件：キーが等しくない（{@code <>}）。 */
    public static final int COB_NE = 6;

    /** {@code SELECT}句の機能フラグ：{@code FILE STATUS}句が指定されている。 */
    public static final int COB_SELECT_FILE_STATUS = 0x01;

    /** {@code SELECT}句の機能フラグ：{@code ASSIGN}句で外部名（{@code EXTERNAL}）を指定している。 */
    public static final int COB_SELECT_EXTERNAL = 0x02;

    /** {@code SELECT}句の機能フラグ：{@code FD}に{@code LINAGE}句が指定されている。 */
    public static final int COB_SELECT_LINAGE = 0x04;

    /** {@code SELECT}句の機能フラグ：分割キーを使用している。現在、生成コードはこのフラグを設定しない。 */
    public static final int COB_SELECT_SPLITKEY = 0x08;

    /** ファイル状態の文字列を格納するバッファのバイト数（2桁の状態と終端のNUL文字）。 */
    protected static final int FNSTATUSSIZE = 3;

    /** 現在のスレッドで直近にI/Oステータスが設定されたファイル。{@link #getErrorFile}で取得する。 */
    private static final ThreadLocal<CobolFile> errorFile = new ThreadLocal<>();

    /**
     * 現在のスレッドで直近にI/Oステータスが設定されたファイルを取得する。
     *
     * @return 直近にI/Oが行われたファイル。まだI/Oが行われていない場合はnull
     */
    public static CobolFile getErrorFile() {
        return errorFile.get();
    }

    /** ファイル名などを組み立てる作業バッファのバイト数。 */
    protected static final int COB_SMALL_BUFF = 1024;

    /** {@link #COB_SMALL_BUFF}の作業バッファに格納できる最大の文字数（終端の分を除く）。 */
    protected static final int COB_SMALL_MAX = COB_SMALL_BUFF - 1;

    /** ロックモード：排他（{@code LOCK MODE EXCLUSIVE}）。 */
    public static final int COB_LOCK_EXCLUSIVE = 1;

    /** ロックモード：手動ロック（{@code LOCK MODE MANUAL}）。 */
    public static final int COB_LOCK_MANUAL = 2;

    /** ロックモード：自動ロック（{@code LOCK MODE AUTOMATIC}）。 */
    public static final int COB_LOCK_AUTOMATIC = 4;

    /** ロックモード：複数レコードのロック（{@code WITH LOCK ON MULTIPLE RECORDS}）。他のロックモードと論理和で組み合わせる。 */
    public static final int COB_LOCK_MULTIPLE = 8;

    /** ロックモードから{@link #COB_LOCK_MULTIPLE}を除いた部分を取り出すためのマスク。 */
    protected static final int COB_LOCK_MASK = 0x7;

    /** 環境変数{@code COB_FILE_PATH}の値。ファイル名の対応付けで、環境変数で置き換えられなかった単純なファイル名の前に付けるディレクトリとして使用する。 */
    // 以下の設定値はcob_init_fileio(cob_initのロック内)で1回だけ設定され、以降は読み取り専用である。
    // 初期化完了はCobolUtil.ensureInitialized()のAtomicBooleanを介して公開される。
    protected static String cob_file_path = null;

    /** 環境変数{@code COB_LS_NULLS}の値。nullでなければ、行順ファイルの書き込みで制御文字の前にNUL文字を挿入し、読み込みではNUL文字の次の文字をそのまま取り込む。 */
    protected static String cob_ls_nulls = null;

    /** 環境変数{@code COB_LS_FIXED}の値。nullでなければ、行順ファイルにレコードを末尾の空白を削らずに書き込む。 */
    protected static String cob_ls_fixed = null;

    /** {@link #cob_varseq_format}の値: 2バイトのビッグエンディアンのレコード長とNUL文字2つ。 */
    static final int VARSEQ_FORMAT_BE16_NUL = 0;

    /** {@link #cob_varseq_format}の値: 4バイトのビッグエンディアンのレコード長（デフォルト）。 */
    static final int VARSEQ_FORMAT_BE32 = 1;

    /** {@link #cob_varseq_format}の値: 実行環境のバイトオーダーの4バイトのレコード長。 */
    static final int VARSEQ_FORMAT_NATIVE32 = 2;

    /** {@link #cob_varseq_format}の値: 2バイトのビッグエンディアンのレコード長。 */
    static final int VARSEQ_FORMAT_BE16 = 3;

    /** 環境変数{@code COB_VARSEQ_FORMAT}による設定。可変長レコードの順編成ファイルで、各レコードの前に置くレコード長の形式を表す。 */
    static int cob_varseq_format = VARSEQ_FORMAT_BE32;

    /** ファイル名の対応付けで、ファイル名に対応する環境変数を探すときに付ける接頭辞。 */
    protected static final String[] prefix = {"DD_", "dd_", ""};

    /** {@link #prefix}の要素数。 */
    protected static final int NUM_PREFIX = prefix.length;

    /** 改ページ(EOP)が発生したことを示すフラグ(スレッドごとに保持する) */
    private static final ThreadLocal<int[]> eopStatus = ThreadLocal.withInitial(() -> new int[1]);

    /**
     * 現在のスレッドのEOPフラグを取得する
     *
     * @return EOPが発生していれば0以外
     */
    protected static int getEopStatus() {
        return eopStatus.get()[0];
    }

    /**
     * 現在のスレッドのEOPフラグを設定する
     *
     * @param status 設定する値
     */
    protected static void setEopStatus(int status) {
        eopStatus.get()[0] = status;
    }

    /** 環境変数{@code COB_SYNC}による設定。{@code 0}は何もしない、{@code 1}（{@code Y}）と{@code 2}（{@code P}）は{@code WRITE}/{@code REWRITE}/{@code DELETE}が成功するたびにファイルをフラッシュする。 */
    protected static int cob_do_sync = 0;

    /**
     * オープン中のファイルの集合。{@code COMMIT}/{@code ROLLBACK}文とプログラム終了時に、
     * 後始末が必要なファイルを見つけるために使用する。オープン時に追加し、クローズに
     * 成功した時点で取り除く。{@link CobolFile}は{@code equals}を上書きしていないため
     * 同一性で判定される。反復順(＝オープン順)を保つためLinkedHashSetを使用する。
     */
    private static final ThreadLocal<Set<CobolFile>> file_cache =
            ThreadLocal.withInitial(LinkedHashSet::new);

    /** 現在のスレッドに紐づくファイル関連の状態を破棄する。実行単位の終了時に呼び出す。 */
    public static void resetThreadState() {
        file_cache.remove();
        errorFile.remove();
        eopStatus.remove();
        externalFileStatusTable.remove();
        externalFileTable.remove();
    }

    /** ファイル状態の上位桁から、設定する例外コード（{@link CobolExceptionId}）を引く表。 */
    protected static final int[] status_exception = {
        0,
        CobolExceptionId.COB_EC_I_O_AT_END,
        CobolExceptionId.COB_EC_I_O_INVALID_KEY,
        CobolExceptionId.COB_EC_I_O_PERMANENT_ERROR,
        CobolExceptionId.COB_EC_I_O_LOGIC_ERROR,
        CobolExceptionId.COB_EC_I_O_RECORD_OPERATION,
        CobolExceptionId.COB_EC_I_O_FILE_SHARING,
        CobolExceptionId.COB_EC_I_O,
        CobolExceptionId.COB_EC_I_O,
        CobolExceptionId.COB_EC_I_O_IMP
    };

    /** {@code SELECT}句で指定されたファイル名。 */
    public String select_name;

    /** OPENしてから正常に読み込んだレコード数(トレースでCLOSEのスパンに記録する) */
    private long recordsRead;

    /** OPENしてから正常に書き込んだレコード数(トレースでCLOSEのスパンに記録する) */
    private long recordsWritten;

    /** OPENしてから正常に書き換えたレコード数(トレースでCLOSEのスパンに記録する) */
    private long recordsRewritten;

    /** OPENしてから正常に削除したレコード数(トレースでCLOSEのスパンに記録する) */
    private long recordsDeleted;

    /** 直近の入出力のファイル状態を2バイトの数字の文字で保持するバッファ。 */
    public byte[] file_status;

    /** 割り当て名（ファイルパス）を保持するフィールド。特殊ファイルの場合はnull。 */
    protected AbstractCobolField assign;

    /** レコード領域を表すフィールド。 */
    public AbstractCobolField record;

    /** 可変長レコードの現在のレコード長を保持するフィールド（{@code RECORD VARYING DEPENDING ON}の項目）。指定が無い場合はnull。 */
    protected AbstractCobolField record_size;

    /** キー記述子の配列。相対ファイルと索引ファイル以外では構築時はnull（整列ファイルでは{@link CobolFileSort#sortInit}で整列キーを設定する）。 */
    protected CobolFileKey[] keys;

    /** ファイルへの実際の入出力を行うオブジェクト。 */
    public FileIO file;

    /** このファイルのOPENで取得したJVM内ファイルロックの票。ロックを取得していない場合はnull */
    protected JvmFileLockRegistry.Lease lockLease = null;

    /**
     * OPENで取得したJVM内ファイルロックを解放し、ファイルのチャネルを閉じる。<br>
     * 他の実行単位がまだファイルを開いている場合、チャネルはロックの解放まで台帳が預かる
     * (閉じるとOSのロックが失われる場合があるため)。
     *
     * @param channel ファイルのI/Oに使っていたチャネル。nullでもよい
     */
    protected void releaseLockLease(Closeable channel) {
        JvmFileLockRegistry.release(this.lockLease, channel);
        this.lockLease = null;
    }

    /** {@code SORT}/{@code MERGE}文で使用する整列ファイルの作業状態。 */
    protected CobolSort filex;

    /** 索引ファイルの実装（{@link CobolIndexedFile}）が使用する管理情報。 */
    protected IndexedFile filei;

    /** {@code LINAGE}句の情報。{@code LINAGE}句が無い場合はnull。 */
    protected Linage linorkeyptr;

    /** 整列で使用する照合順序。 */
    protected CobolDataStorage sort_collating;

    /** 外部ファイルハンドラ用の領域。現在は使用していない。 */
    protected Object extfh_ptr;

    /** 最小レコード長。 */
    protected int record_min;

    /** 最大レコード長。 */
    public int record_max;

    /** キーの数。 */
    protected int nkeys;

    /** ファイル編成（{@code COB_ORG_*}）。 */
    protected char organization;

    /** アクセスモード（{@code COB_ACCESS_*}）。 */
    protected char access_mode;

    /** ロックモード（{@code COB_LOCK_*}の論理和）。 */
    protected char lock_mode;

    /** 現在のオープンモード（{@code COB_OPEN_*}）。 */
    protected char open_mode;

    /** ファイルが{@code OPTIONAL}と宣言されているかどうか。 */
    protected boolean flag_optional;

    /** 直近の{@code OPEN}文で指定されたオープンモード。 */
    public char last_open_mode;

    /** 特殊ファイルの種類（{@code COB_SPECIAL_*}）。 */
    protected char special;

    /** {@code OPTIONAL}のファイルが存在しないままオープンされたことを示すフラグ。 */
    protected boolean flag_nonexistent;

    /** 順次読み込みがファイルの終端に達したことを示すフラグ。 */
    protected boolean flag_end_of_file;

    /** 逆方向の順次読み込み（{@code READ PREVIOUS}）がファイルの先頭に達したことを示すフラグ。 */
    protected boolean flag_begin_of_file;

    /** {@code OPEN}または{@code START}の後にまだ{@code READ}していないことを示すフラグ。{@code OPEN}の後は2、{@code START}の成功後は1、{@code READ}の後は0になる。 */
    protected char flag_first_read;

    /** 直前の{@code READ}が成功したことを示すフラグ。順次アクセスの{@code REWRITE}/{@code DELETE}を実行できるかの判定に使用する。 */
    protected boolean flag_read_done;

    /** {@code SELECT}句の機能フラグ（{@code COB_SELECT_*}の論理和）。 */
    public char flag_select_features;

    /** 書き込んだレコードの後にまだ改行を出力していないことを示すフラグ。{@code LINAGE}句の無い行順ファイルのクローズ時にこのフラグが立っていれば改行を出力する。 */
    protected boolean flag_needs_nl;

    /** {@code LINAGE}句の上部余白（{@code LINES AT TOP}）をまだ出力していないことを示すフラグ。 */
    protected boolean flag_needs_top;

    /** ファイル形式のバージョン（{@code COB_FILE_VERSION}）。 */
    protected char file_version;

    /**
     * {@code LINAGE}句の情報を取得する。
     *
     * @return {@code LINAGE}句の情報。{@code LINAGE}句が無い場合はnull
     */
    public Linage getLinorkeyptr() {
        return this.linorkeyptr;
    }

    /**
     * {@code LINAGE}句の情報を設定する。
     *
     * @param ptr {@code LINAGE}句の情報
     */
    public void setLinorkeyptr(Linage ptr) {
        this.linorkeyptr = ptr;
    }

    /** 属性を設定せずにインスタンスを構築する。 */
    public CobolFile() {}

    /**
     * ファイルのインスタンスを構築する。通常は生成されたJavaコードから{@link CobolFileFactory#makeCobolFileInstance}を介して呼び出され、引数はCOBOLの{@code SELECT}/{@code FD}の宣言の属性に対応する。
     *
     * @param selectName {@code SELECT}句で指定されたファイル名
     * @param fileStatus ファイル状態を保持する2バイトのバッファ
     * @param assign 割り当て名（ファイルパス）を保持するフィールド。特殊ファイルの場合はnull
     * @param record レコード領域を表すフィールド
     * @param recordSize 現在のレコード長を保持するフィールド。指定が無い場合はnull
     * @param recordMin 最小レコード長
     * @param recordMax 最大レコード長
     * @param nkeys キーの数
     * @param keys キー記述子の配列。キーが無い場合はnull
     * @param organization ファイル編成（{@code COB_ORG_*}）
     * @param accessMode アクセスモード（{@code COB_ACCESS_*}）
     * @param lockMode ロックモード（{@code COB_LOCK_*}の論理和）
     * @param openMode 初期のオープンモード
     * @param flagOptional ファイルが{@code OPTIONAL}と宣言されているかどうか
     * @param lastOpenMode 直近のオープンモードの初期値（コンストラクタでは使用しない）
     * @param special 特殊ファイルの種類（{@code COB_SPECIAL_*}）
     * @param flagNonexistent ファイルが存在しないままオープンされたかどうかの初期値
     * @param flagEndOfFile ファイルの終端に達したかどうかの初期値
     * @param flagBeginOfFile ファイルの先頭に達したかどうかの初期値
     * @param flagFirstRead まだ{@code READ}していないことを示すフラグの初期値
     * @param flagReadDone {@code READ}が成功したかどうかの初期値
     * @param flagSelectFeatures {@code SELECT}句の機能フラグ（{@code COB_SELECT_*}の論理和）
     * @param flagNeedsNl 改行の出力が必要かどうかの初期値
     * @param flagNeedsTop {@code LINAGE}の上部余白の出力が必要かどうかの初期値
     * @param fileVersion ファイル形式のバージョン（{@code COB_FILE_VERSION}）
     */
    public CobolFile(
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

        this.select_name = selectName;
        this.file_status = fileStatus;
        this.assign = assign;
        this.record = record;
        this.record_size = recordSize;
        this.record_min = recordMin;
        this.record_max = recordMax;
        this.nkeys = nkeys;
        this.keys = keys;
        this.file = new FileIO();
        this.organization = organization;
        this.access_mode = accessMode;
        this.lock_mode = lockMode;
        this.open_mode = openMode;
        this.flag_optional = flagOptional;
        this.special = special;
        this.flag_nonexistent = flagNonexistent;
        this.flag_end_of_file = flagEndOfFile;
        this.flag_begin_of_file = flagBeginOfFile;
        this.flag_first_read = flagFirstRead;
        this.flag_read_done = flagReadDone;
        this.flag_select_features = flagSelectFeatures;
        this.flag_needs_nl = flagNeedsNl;
        this.flag_needs_top = flagNeedsTop;
        this.file_version = fileVersion;
    }

    // libcob/fileio.cのsave_statusの実装 RETURN_STATUSマクロは実装できないため,本メソッドの呼び出し後の次の文はreturn;を書くこと.
    /**
     * 入出力の結果のファイル状態を保存する。このファイルを直近に入出力を行ったファイルとして記録し、ファイル状態を{@link #file_status}と{@code fnstatus}に設定する。状態が0以外（{@code 52}を除く）の場合は、上位桁に対応する例外を設定する。
     *
     * @param status ファイル状態を表す2桁の数値（{@code COB_STATUS_*}）
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     */
    protected void saveStatus(int status, AbstractCobolField fnstatus) {
        errorFile.set(this);
        if (status == 0) {
            this.file_status[0] = '0';
            this.file_status[1] = '0';
            if (fnstatus != null) {
                fnstatus.getDataStorage().setByte(0, (byte) '0');
                fnstatus.getDataStorage().setByte(1, (byte) '0');
            }
            CobolRuntimeException.clearExceptionCode();
            return;
        }

        if (status != COB_STATUS_52_EOP) {
            CobolRuntimeException.setException(status_exception[status / 10]);
        }
        this.file_status[0] = (byte) (status / 10 + '0');
        this.file_status[1] = (byte) (status % 10 + '0');
        if (fnstatus != null) {
            fnstatus.getDataStorage().setByte(0, this.file_status[0]);
            fnstatus.getDataStorage().setByte(1, this.file_status[1]);
        }
    }

    // libcob/fileio.のcob_invoke_funの実装
    /**
     * 外部ファイルハンドラを呼び出すためのフック。現在は何もせず常に0を返す。
     *
     * @param operate 操作の種類（{@code COB_IO_*}）
     * @param f 操作の対象のファイル
     * @param key キー
     * @param rec レコードの領域
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     * @param openMode オープンモードを2桁の数字で表した文字列
     * @param startCond {@code START}の比較条件を表す文字列
     * @param readOpts {@code READ}のオプションを2桁以上の10進数で表した文字列
     * @return 外部ファイルハンドラが処理した場合は0以外。現在は常に0
     */
    public static int invokeFun(
            int operate,
            Object f,
            AbstractCobolField key,
            CobolDataStorage rec,
            AbstractCobolField fnstatus,
            String openMode,
            String startCond,
            String readOpts) {
        return 0;
    }

    // libcob/cob_cache_fileのj実装
    /**
     * オープンしたファイルを、オープン中のファイルの集合に追加する。
     *
     * @param f 追加するファイル
     */
    protected static void cacheFile(CobolFile f) {
        file_cache.get().add(f);
    }

    /**
     * クローズが完了したファイルをキャッシュから取り除く。<br>
     * クローズに失敗した場合は呼び出してはならない。プログラム終了時の暗黙クローズで
     * 再試行する機会が失われ、遅延中の書き込みが確定しなくなるためである。
     *
     * @param f 取り除くファイル
     */
    private static void uncacheFile(CobolFile f) {
        file_cache.get().remove(f);
    }

    // libcob/fileio.cのcob_file_linage_checkの実装 TODO 実装
    /**
     * {@code LINAGE}句の各項目の値を読み取って{@code LINAGE}の情報に設定し、値が正しいかを検査する。値が不正な場合は{@code LINAGE-COUNTER}を0にする。
     *
     * @return 値が不正であればtrue、正しければfalse
     */
    protected boolean file_linage_check() {
        Linage lingptr = getLinorkeyptr();
        lingptr.setLinLines(lingptr.getLinage().getInt());

        outer:
        {
            if (lingptr.getLinLines() < 1) {
                break outer;
            }
            if (lingptr.getLatfoot() != null) {
                lingptr.setLinFoot(lingptr.getLatfoot().getInt());
                if (lingptr.getLinFoot() < 1 || lingptr.getLinFoot() > lingptr.getLinLines()) {
                    break outer;
                }
            } else {
                lingptr.setLinFoot(0);
            }
            if (lingptr.getLattop() != null) {
                lingptr.setLinTop(lingptr.getLattop().getInt());
                if (lingptr.getLinTop() < 0) {
                    break outer;
                }
            } else {
                lingptr.setLinTop(0);
            }
            if (lingptr.getLatbot() != null) {
                lingptr.setLinBot(lingptr.getLatbot().getInt());
                if (lingptr.getLinBot() < 0) {
                    break outer;
                }
            } else {
                lingptr.setLinBot(0);
            }
            return false;
        }

        lingptr.getLinageCtr().setInt(0);
        return true;
    }

    // libcob/fileio.cのcob_linage_write_optの実装 TODO 実装
    /**
     * {@code LINAGE}句を持つファイルについて、{@code WRITE}の{@code ADVANCING}の指定に従って改行を出力し、{@code LINAGE-COUNTER}を更新する。ページの終わりを越えた場合は下部余白と次のページの上部余白を出力し、{@code END-OF-PAGE}の条件を満たせばEOPフラグを設定する。
     *
     * @param opt {@code WRITE}のオプション（{@code COB_WRITE_*}の論理和と行数）
     * @return 成功した場合は0、{@code LINAGE}の値が不正な場合は{@link #COB_STATUS_57_I_O_LINAGE}
     * @throws CobolStopRunException 出力中に実行が停止された場合
     */
    protected int linage_write_opt(int opt) throws CobolStopRunException {
        int i, n;
        Linage lingptr = this.getLinorkeyptr();

        if ((opt & COB_WRITE_PAGE) != 0) {
            i = lingptr.getLinageCtr().getInt();
            if (i == 0) {
                return COB_STATUS_57_I_O_LINAGE;
            }
            n = lingptr.getLinLines();
            for (; i < n; ++i) {
                this.file.putc((byte) '\n');
            }
            for (i = 0; i < lingptr.getLinBot(); i++) {
                this.file.putc((byte) '\n');
            }
            if (this.file_linage_check()) {
                return COB_STATUS_57_I_O_LINAGE;
            }
            for (i = 0; i < lingptr.getLinTop(); i++) {
                this.file.putc((byte) '\n');
            }
            lingptr.getLinageCtr().setInt(1);
        } else if ((opt & COB_WRITE_LINES) != 0) {
            n = lingptr.getLinageCtr().getInt();
            if (n == 0) {
                return COB_STATUS_57_I_O_LINAGE;
            }
            lingptr.getLinageCtr().addInt(opt & COB_WRITE_MASK);
            i = lingptr.getLinageCtr().getInt();
            if ((opt & COB_WRITE_EOP) != 0 && lingptr.getLinFoot() != 0) {
                if (i >= lingptr.getLinFoot()) {
                    setEopStatus(1);
                }
            }
            if (i > lingptr.getLinLines()) {
                if ((opt & COB_WRITE_EOP) != 0) {
                    setEopStatus(1);
                }
                for (; n < lingptr.getLinLines(); n++) {
                    this.file.putc((byte) '\n');
                }
                for (i = 0; i < lingptr.getLinBot(); i++) {
                    this.file.putc((byte) '\n');
                }
                if (this.file_linage_check()) {
                    return COB_STATUS_57_I_O_LINAGE;
                }
                lingptr.getLinageCtr().setInt(1);
                for (i = 0; i < lingptr.getLinTop(); i++) {
                    this.file.putc((byte) '\n');
                }
            } else {
                for (i = (opt & COB_WRITE_MASK) - 1; i > 0; i--) {
                    this.file.putc((byte) '\n');
                }
            }
        }
        return 0;
    }

    /**
     * 16進数の文字で表された名前をバイト列に復号する（opensource COBOLの{@code cb_get_jisword_buff}の移植）。前後の引用符を除いた名前が6文字以上の場合は前後3文字ずつを除いた部分を2文字ずつ1バイトに復号し、それ以外の場合は名前の複製を返す。{@code jbuf}がnullの場合の処理は実装されていない。
     *
     * @param name 復号する名前のバイト列
     * @param jbuf 結果を格納するバッファ。現在はnullかどうかの判定にのみ使用する
     * @param n {@code jbuf}のバイト数
     * @return 復号したバイト列
     */
    protected byte[] cb_get_jisword_buff(byte[] name, byte[] jbuf, int n) {
        int cs = 0;
        int ce = name.length - 1;
        int cp;
        boolean flagQuoted = false;
        int siz = 0;
        byte[] rt = null;
        int c;
        int p = 0;

        if (name[cs] == '\'' && name[ce] == '\'') {
            cs++;
            --ce;
            flagQuoted = true;
        }

        if (ce - cs >= 5
                && !(name[cs] == '_' && name[cs + 1] == '_' && name[cs + 2] == '_')
                && !(name[ce - 2] == '_' && name[ce - 1] == '_' && name[ce] == '_')) {
            cs += 3;
            ce -= 3;
            if (!flagQuoted) {
                siz = (ce - cs + 1) / 2 + 1;
            } else {
                siz = (ce - cs + 1) / 2 + 3;
            }
            if (jbuf != null) {
                rt = new byte[siz];
            } else {
                if (siz > n) {
                    c = siz - n;
                    siz -= c;
                    ce -= c * 2;
                }
                /*
                 * TODO fix
                 * for (int i = 0; i < n; ++i) {
                 * jbuf[i] = 0;
                 * }
                 */
                // TODO
                rt = null;
            }
            if (flagQuoted && siz > 2) {
                rt[0] = (byte) '\'';
                rt[siz - 2] = (byte) '\'';
                p = 1;
            } else {
                p = 0;
            }
            for (c = 0, cp = cs; cp <= ce; cp++, p += (c == 0 ? 1 : 0)) {
                if (name[cp] >= '0' && name[cp] <= '9') {
                    rt[p] |= (name[cp] - '0') << (c << 2);
                } else if (name[cp] >= 'A' && name[cp] <= 'F') {
                    rt[p] |= (name[cp] - 'A' + 10) << (c << 2);
                } else {
                    name[p] = '?';
                    cp += c;
                    c = 0;
                }
            }
        } else {
            if (jbuf != null) {
                rt = name.clone();
            } else {
                /*
                 * TODO fix
                 * for (int i = 0; i < n; ++i) {
                 * jbuf[i] = 0;
                 * }
                 * for (int i = 0; i < n - 1; ++i) {
                 * jbuf[i] = name[i];
                 * }
                 */
                // TODO fix
                rt = null;
            }
        }
        return rt;
    }

    // assert 0 <= openMode < 10
    private static String openModeToString(int openMode) {
        StringBuilder sb = new StringBuilder();
        return sb.append("0").append(openMode).toString();
    }

    private static String readOptsToString(int readOpts) {
        StringBuilder sb = new StringBuilder();
        if (readOpts < 10) {
            sb.append("0");
        }
        return sb.append(readOpts).toString();
    }

    private static String concatString(String... strs) {
        StringBuilder sb = new StringBuilder();
        for (String s : strs) {
            sb.append(s);
        }
        return sb.toString();
    }

    /**
     * This method is mainly for unlocking the indexed files.
     *
     * @return true if post-processing is successful, false otherwise.
     */
    protected boolean postProcess() {
        return true;
    }

    private void runPostProcess(AbstractCobolField fnstatus) {
        postProcess();
        // TODO: Implement error handling
        // boolean postProcessSucceeded = postProcess();
        // if(!postProcessSucceeded) {
        //    this.saveStatus(COB_STATUS_30_PERMANENT_ERROR, fnstatus);
        // }
    }

    /**
     * OPEN文を実行する。トレースが有効であれば、操作をOpenTelemetryのスパンとして記録する。
     *
     * @param mode オープンモード
     * @param sharing 共有モード
     * @param fnstatus FILE STATUSに指定したデータ項目(無ければnull)
     */
    public void open(int mode, int sharing, AbstractCobolField fnstatus) {
        Object span = CobolTelemetry.fileStart("OPEN", false, this.select_name);
        if (span == null) {
            openImpl(mode, sharing, fnstatus);
        } else {
            try {
                openImpl(mode, sharing, fnstatus);
            } catch (RuntimeException | Error e) {
                CobolTelemetry.fileEnd(span, null, e);
                throw e;
            }
        }
        if (this.file_status[0] == '0') {
            this.recordsRead = 0;
            this.recordsWritten = 0;
            this.recordsRewritten = 0;
            this.recordsDeleted = 0;
        }
        CobolTelemetry.fileEnd(span, this.file_status, null);
    }

    /**
     * COBOLの{@code OPEN}文を実行する。オープンモードと状態を検査し、ファイル名の対応付けを行ってから{@link #open_}でファイルを開き、結果のファイル状態を設定する。
     *
     * @param mode オープンモード（{@code COB_OPEN_*}）
     * @param sharing 共有の指定。0の場合は{@code OUTPUT}以外のオープンモードで共有ロックを、それ以外は排他ロックを取得する（{@code /dev/}以下のファイルはロックしない）
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     */
    private void openImpl(int mode, int sharing, AbstractCobolField fnstatus) {
        String openMode = openModeToString(mode);
        if (invokeFun(COB_IO_OPEN, this, null, null, fnstatus, openMode, null, null) != 0) {
            this.last_open_mode = (char) Integer.parseInt(openMode);
            return;
        }
        this.last_open_mode = (char) Integer.parseInt(openMode);

        /* file was previously closed with lock */
        if (this.open_mode == COB_OPEN_LOCKED) {
            saveStatus(COB_STATUS_38_CLOSED_WITH_LOCK, fnstatus);
            return;
        }

        /* file is already open */
        if (((int) this.open_mode) != COB_OPEN_CLOSED) {
            saveStatus(COB_STATUS_41_ALREADY_OPEN, fnstatus);
            return;
        }

        this.last_open_mode = (char) mode;
        this.flag_nonexistent = false;
        this.flag_end_of_file = false;
        this.flag_begin_of_file = false;
        this.flag_first_read = 2;

        if (this.special != 0) {
            if (this.special == COB_SPECIAL_KEYBOARD) {
                if (mode != COB_OPEN_INPUT) {
                    saveStatus(COB_STATUS_30_PERMANENT_ERROR, fnstatus);
                    return;
                }
                this.file.setIn(System.in);
                this.open_mode = (char) mode;
                this.saveStatus(COB_STATUS_00_SUCCESS, fnstatus);
                return;
            } else {
                if (mode != COB_OPEN_OUTPUT) {
                    this.saveStatus(COB_STATUS_30_PERMANENT_ERROR, fnstatus);
                    return;
                }
                this.file.setOut(System.out);
                this.open_mode = (char) mode;
                saveStatus(COB_STATUS_00_SUCCESS, fnstatus);
                return;
            }
        }

        /* obtain the file name */
        String openName;
        byte[] openBuff = new byte[COB_SMALL_BUFF];
        byte[] openEnv = new byte[COB_SMALL_BUFF];
        if (this.assign == null) {
            openName = this.select_name;
        } else {
            openName = this.assign.fieldToString();
        }

        /* Reject file paths containing null bytes to prevent null byte injection */
        if (openName.contains("\0")) {
            saveStatus(COB_STATUS_30_PERMANENT_ERROR, fnstatus);
            return;
        }

        byte[] src;
        byte[] dst;
        boolean simple;
        if (CobolModule.getCurrentModule().flag_filename_mapping != 0) {
            src = openName.getBytes(AbstractCobolField.charSetSJIS);
            dst = openBuff;
            simple = true;
            int srcI = 0;
            int dstI = 0;
            while (srcI < src.length) {
                char c = (char) src[srcI];
                if (!Character.isLetterOrDigit(c) && c != '_' && c != '-') {
                    simple = false;
                }
                if (c == '$') {
                    int i;
                    for (i = 1; srcI + i < src.length; i++) {
                        char d = (char) src[srcI + i];
                        if (!Character.isLetterOrDigit(d) && d != '_' && c != '-') {
                            break;
                        }
                    }
                    for (int j = 0; j < i - 1; ++j) {
                        openEnv[j] = src[srcI + 1 + j];
                    }
                    openEnv[i - 1] = 0;
                    String p =
                            CobolUtil.getEnv(
                                    new String(
                                            Arrays.copyOfRange(openEnv, 0, i - 1),
                                            AbstractCobolField.charSetSJIS));
                    if (p != null) {
                        byte[] pbytes = p.getBytes(AbstractCobolField.charSetSJIS);
                        for (int j = 0; j < pbytes.length; ++j) {
                            dst[dstI + j] = pbytes[j];
                        }
                        dstI += pbytes.length;
                    }
                    srcI += i;
                } else {
                    dst[dstI++] = src[srcI++];
                }
            }

            openName = new String(Arrays.copyOfRange(dst, 0, dstI), AbstractCobolField.charSetSJIS);

            byte[] fileOpenNameBytes = openName.getBytes(AbstractCobolField.charSetSJIS);
            cb_get_jisword_buff(openBuff, fileOpenNameBytes, COB_SMALL_BUFF);

            if (simple) {
                int i;
                for (i = 0; i < NUM_PREFIX; i++) {
                    byte[] prefixedName =
                            concatString(prefix[i], openName)
                                    .getBytes(AbstractCobolField.charSetSJIS);
                    String p =
                            CobolUtil.getEnv(
                                    new String(prefixedName, AbstractCobolField.charSetSJIS));
                    if (p != null) {
                        fileOpenNameBytes = p.getBytes(AbstractCobolField.charSetSJIS);
                        break;
                    }
                }

                if (i == NUM_PREFIX && cob_file_path != null) {
                    byte[] pathName =
                            concatString(cob_file_path, "/", openName)
                                    .getBytes(AbstractCobolField.charSetSJIS);
                    fileOpenNameBytes = pathName;
                }
            }

            openName = new String(fileOpenNameBytes, AbstractCobolField.charSetSJIS);
        }

        boolean wasNotExist = false;
        if (this.organization == COB_ORG_INDEXED) {
            if (!Files.exists(Paths.get(openName))) {
                wasNotExist = true;
                if (mode != COB_OPEN_OUTPUT
                        && !this.flag_optional
                        && (mode != COB_OPEN_I_O || !"yes".equals(CobolUtil.getEnv(COB_IO_CREATES)))
                        && (mode != COB_OPEN_EXTEND
                                || !"yes".equals(CobolUtil.getEnv(COB_EXTEND_CREATES)))) {
                    saveStatus(COB_STATUS_35_NOT_EXISTS, fnstatus);
                    return;
                }
            }
        } else if (Files.notExists(Paths.get(openName))) {
            wasNotExist = true;
            if (mode != COB_OPEN_OUTPUT
                    && !this.flag_optional
                    && (mode != COB_OPEN_I_O || CobolUtil.checkEnv(COB_IO_CREATES, "yes") == 0)
                    && (mode != COB_OPEN_EXTEND
                            || CobolUtil.checkEnv(COB_EXTEND_CREATES, "yes") == 0)) {
                saveStatus(COB_STATUS_35_NOT_EXISTS, fnstatus);
                return;
            }
        }
        cacheFile(this);

        try {
            int openResult = this.open_(openName, mode, sharing);
            if (openResult != 0) {
                this.releaseLockLease(this.file.detachChannel());
            }
            switch (openResult) {
                case 0:
                    this.open_mode = (char) mode;
                    if (this.flag_optional && wasNotExist) {
                        saveStatus(COB_STATUS_05_SUCCESS_OPTIONAL, fnstatus);
                        return;
                    } else {
                        saveStatus(COB_STATUS_00_SUCCESS, fnstatus);
                        return;
                    }
                case ENOENT:
                    if (mode == COB_OPEN_EXTEND || mode == COB_OPEN_OUTPUT) {
                        saveStatus(COB_STATUS_30_PERMANENT_ERROR, fnstatus);
                        return;
                    }
                    if (this.flag_optional) {
                        this.open_mode = (char) mode;
                        this.flag_nonexistent = true;
                        this.flag_end_of_file = true;
                        this.flag_begin_of_file = true;
                        saveStatus(COB_STATUS_05_SUCCESS_OPTIONAL, fnstatus);
                        return;
                    } else {
                        saveStatus(COB_STATUS_35_NOT_EXISTS, fnstatus);
                        return;
                    }
                case EACCESS:
                case EISDIR:
                case EROFS:
                    saveStatus(COB_STATUS_37_PERMISSION_DENIED, fnstatus);
                    return;
                case COB_STATUS_61_FILE_SHARING:
                    saveStatus(COB_STATUS_61_FILE_SHARING, fnstatus);
                    return;
                case COB_STATUS_91_NOT_AVAILABLE:
                    saveStatus(COB_STATUS_91_NOT_AVAILABLE, fnstatus);
                    return;
                case COB_STATUS_92_VERSION_INCOMPATIBLE:
                    saveStatus(COB_STATUS_92_VERSION_INCOMPATIBLE, fnstatus);
                    return;
                case COB_LINAGE_INVALID:
                    saveStatus(COB_STATUS_57_I_O_LINAGE, fnstatus);
                    return;
                default:
                    saveStatus(COB_STATUS_30_PERMANENT_ERROR, fnstatus);
                    break;
            }
        } catch (IOException e) {
            this.releaseLockLease(this.file.detachChannel());
            saveStatus(COB_STATUS_30_PERMANENT_ERROR, fnstatus);
        }
    }

    // protected long start;
    // protected long end;

    /**
     * {@code OPEN}の処理を行うためのメソッド。現在は何もしない。
     *
     * @param mode オープンモード（{@code COB_OPEN_*}）
     * @param sharing 共有の指定
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     */
    public void openEx(int mode, int sharing, AbstractCobolField fnstatus) {
        // this.open_("", mode, sharing);
    }

    /** 順編成ファイルの入出力バッファに割り当てるバイト数の上限。 */
    private static final int MAX_SEQ_BUFFER_SIZE = 64 * 1024 * 1024;

    /**
     * 順編成ファイルの入出力バッファのバイト数を求める。<br>
     * 環境変数で指定されたレコード数と最大レコード長の積が大きすぎる場合は、{@link #MAX_SEQ_BUFFER_SIZE}に切り詰める。
     *
     * @param recordCount 一度に入出力するレコード数
     * @return バッファのバイト数。バッファを使用しない場合は0
     */
    private int seqBufferSize(int recordCount) {
        if (recordCount <= 0 || this.record_max <= 0) {
            return 0;
        }
        long size = (long) recordCount * (long) this.record_max;
        return (int) Math.min(size, MAX_SEQ_BUFFER_SIZE);
    }

    /**
     * ファイルを指定したモードで開き、ロックを取得する。{@code LINAGE}句がある場合はその値を検査し、順編成と行順編成のファイルでは入出力バッファを準備する。
     *
     * @param filename 開くファイルのパス
     * @param mode オープンモード（{@code COB_OPEN_*}）
     * @param sharing 共有の指定。0の場合は{@code OUTPUT}以外のオープンモードで共有ロックを、それ以外は排他ロックを取得する（{@code /dev/}以下のファイルはロックしない）
     * @return 成功した場合は0、失敗した場合はエラーコード（{@link #ENOENT}、{@link #EACCESS}、{@link #COB_STATUS_61_FILE_SHARING}など）
     * @throws IOException ファイルの切り詰めに失敗した場合など、入出力エラーが発生した場合
     */
    public int open_(String filename, int mode, int sharing) throws IOException {
        FileChannel fp = null;
        try {
            switch (mode) {
                case COB_OPEN_INPUT:
                    fp = JvmFileLockRegistry.openChannel(filename, StandardOpenOption.READ);
                    break;
                case COB_OPEN_OUTPUT:
                    // 切り詰めはロックを取得してから行う(他の実行単位がオープン中で
                    // FILE STATUS 61となる場合にその内容を消さないように)
                    fp =
                            JvmFileLockRegistry.openChannel(
                                    filename, StandardOpenOption.WRITE, StandardOpenOption.CREATE);
                    break;
                case COB_OPEN_I_O:
                    fp =
                            JvmFileLockRegistry.openChannel(
                                    filename,
                                    StandardOpenOption.READ,
                                    StandardOpenOption.WRITE,
                                    StandardOpenOption.CREATE);
                    break;
                case COB_OPEN_EXTEND:
                    fp =
                            JvmFileLockRegistry.openChannel(
                                    filename, StandardOpenOption.APPEND, StandardOpenOption.CREATE);
                    break;
                default:
                    break;
            }
        } catch (IOException e) {
            if (Files.notExists(Paths.get(filename))) {
                return ENOENT;
            } else {
                return EACCESS;
            }
        }

        if (!filename.startsWith("/dev/")) {
            boolean isSharedLock = sharing == 0 && mode != COB_OPEN_OUTPUT;
            try {
                this.lockLease = JvmFileLockRegistry.acquire(filename, isSharedLock);
            } catch (NonWritableChannelException e) {
                JvmFileLockRegistry.closeFor(filename, fp);
                return EBADF;
            } catch (IOException e) {
                JvmFileLockRegistry.closeFor(filename, fp);
                return COB_STATUS_61_FILE_SHARING;
            }
            if (this.lockLease == null) {
                JvmFileLockRegistry.closeFor(filename, fp);
                return COB_STATUS_61_FILE_SHARING;
            }
        }

        // 以降で例外が発生しても呼び出し元がロックの解放とチャネルのクローズを行えるよう、先に設定する
        this.file.setChannel(fp);
        if (mode == COB_OPEN_OUTPUT) {
            fp.truncate(0);
        }

        if ((this.flag_select_features & COB_SELECT_LINAGE) != 0) {
            if (this.file_linage_check()) {
                return COB_LINAGE_INVALID;
            }
            this.flag_needs_top = true;
            Linage lingptr = this.getLinorkeyptr();
            lingptr.getLinageCtr().setInt(1);
        }
        if (this.organization == COB_ORG_SEQUENTIAL
                || this.organization == COB_ORG_LINE_SEQUENTIAL) {
            if (mode == COB_OPEN_OUTPUT || mode == COB_OPEN_EXTEND) {
                this.file.prepareWriteBuffer(this.seqBufferSize(CobolUtil.fileSeqWriteBufferSize));
            }
            // /dev/stdinなどは同じファイル記述子をACCEPTや後続のプロセスと共有しうる。
            // 先読みするとそれらが読むはずの入力を消費してしまうためバッファを使用しない
            if (mode == COB_OPEN_INPUT && !filename.startsWith("/dev/")) {
                this.file.prepareReadBuffer(this.seqBufferSize(CobolUtil.fileSeqReadBufferSize));
            }
        }
        return 0;
    }

    /**
     * CLOSE文を実行する。トレースが有効であれば、操作をOpenTelemetryのスパンとして記録する。
     *
     * @param opt CLOSEのオプション
     * @param fnstatus FILE STATUSに指定したデータ項目(無ければnull)
     */
    public void close(int opt, AbstractCobolField fnstatus) {
        Object span = CobolTelemetry.fileStart("CLOSE", false, this.select_name);
        if (span == null) {
            closeImpl(opt, fnstatus);
        } else {
            try {
                closeImpl(opt, fnstatus);
            } catch (RuntimeException | Error e) {
                CobolTelemetry.fileEnd(span, null, e);
                throw e;
            }
        }
        if (this.file_status[0] == '0') {
            CobolTelemetry.fileRecordCounts(
                    span,
                    this.recordsRead,
                    this.recordsWritten,
                    this.recordsRewritten,
                    this.recordsDeleted);
            this.recordsRead = 0;
            this.recordsWritten = 0;
            this.recordsRewritten = 0;
            this.recordsDeleted = 0;
        }
        CobolTelemetry.fileEnd(span, this.file_status, null);
    }

    /**
     * COBOLの{@code CLOSE}文を実行する。オープンしていなければファイル状態{@code 42}を設定し、それ以外は{@link #close_}でファイルを閉じて結果のファイル状態を設定する。
     *
     * @param opt {@code CLOSE}のオプション（{@code COB_CLOSE_*}）
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     */
    private void closeImpl(int opt, AbstractCobolField fnstatus) {
        String openMode = openModeToString(this.last_open_mode);
        if (invokeFun(COB_IO_CLOSE, this, null, null, fnstatus, openMode, null, null) != 0) {
            this.last_open_mode = (char) Integer.parseInt(openMode);
            return;
        }

        this.flag_read_done = false;
        if (this.special != 0) {
            this.open_mode = COB_OPEN_CLOSED;
            uncacheFile(this);
            saveStatus(COB_STATUS_00_SUCCESS, fnstatus);
            return;
        }
        if (this.open_mode == COB_OPEN_CLOSED) {
            saveStatus(COB_STATUS_42_NOT_OPEN, fnstatus);
            return;
        }

        int ret;
        if (this.flag_nonexistent) {
            ret = COB_STATUS_00_SUCCESS;
        } else {
            ret = this.close_(opt);
        }

        if (ret == COB_STATUS_00_SUCCESS) {
            switch (opt) {
                case COB_CLOSE_LOCK:
                    this.open_mode = COB_OPEN_LOCKED;
                    break;
                default:
                    this.open_mode = COB_OPEN_CLOSED;
                    break;
            }
            uncacheFile(this);
        }
        saveStatus(ret, fnstatus);
    }

    // public void closeEx(int opt, AbstractCobolField fnstatus) {
    // this.close_(opt);
    // }

    /**
     * ファイルを閉じる。行順ファイルで改行の出力が残っていれば出力し、ロックを解放してチャネルを閉じる。{@code REEL}/{@code UNIT}の指定ではフラッシュだけを行う。
     *
     * @param opt {@code CLOSE}のオプション（{@code COB_CLOSE_*}）
     * @return ファイル状態（{@code COB_STATUS_*}）
     */
    public int close_(int opt) {
        switch (opt) {
            case COB_CLOSE_NORMAL:
            case COB_CLOSE_LOCK:
            case COB_CLOSE_NO_REWIND:
                if (this.organization == COB_ORG_LINE_SEQUENTIAL) {
                    if (this.flag_needs_nl
                            && ((this.flag_select_features & COB_SELECT_LINAGE) == 0)) {
                        this.flag_needs_nl = false;
                        this.file.putc((byte) '\n');
                    }
                }

                this.releaseLockLease(this.file.detachChannel());

                if (opt == COB_CLOSE_NO_REWIND) {
                    this.open_mode = COB_OPEN_CLOSED;
                    return COB_STATUS_07_SUCCESS_NO_UNIT;
                }
                return COB_STATUS_00_SUCCESS;
            default:
                this.file.flush();
                return COB_STATUS_07_SUCCESS_NO_UNIT;
        }
    }

    /**
     * START文を実行する。トレースが有効であれば、操作をOpenTelemetryのスパンとして記録する。
     *
     * @param cond 位置付けの条件
     * @param key キー項目
     * @param fnstatus FILE STATUSに指定したデータ項目(無ければnull)
     */
    public void start(int cond, AbstractCobolField key, AbstractCobolField fnstatus) {
        Object span = CobolTelemetry.fileStart("START", true, this.select_name);
        if (span == null) {
            startImpl(cond, key, fnstatus);
        } else {
            try {
                startImpl(cond, key, fnstatus);
            } catch (RuntimeException | Error e) {
                CobolTelemetry.fileEnd(span, null, e);
                throw e;
            }
        }
        CobolTelemetry.fileEnd(span, this.file_status, null);
    }

    /**
     * COBOLの{@code START}文を実行する。オープンモードとアクセスモードを検査してから{@link #start_}を呼び出し、結果のファイル状態を設定する。
     *
     * @param cond 比較条件（{@code COB_EQ}などの{@code START}/{@code READ}の比較条件）
     * @param key 比較に使用するキー
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     */
    private void startImpl(int cond, AbstractCobolField key, AbstractCobolField fnstatus) {
        String openMode = openModeToString(this.last_open_mode);
        String startCond = String.format("%01d", cond);
        if (invokeFun(COB_IO_START, this, null, null, fnstatus, openMode, startCond, null) != 0) {
            return;
        }

        this.flag_read_done = false;
        this.flag_first_read = 0;

        if (this.flag_nonexistent) {
            saveStatus(COB_STATUS_23_KEY_NOT_EXISTS, fnstatus);
            return;
        }

        if (this.open_mode == COB_OPEN_CLOSED
                || this.open_mode == COB_OPEN_OUTPUT
                || this.open_mode == COB_OPEN_EXTEND
                || this.access_mode == COB_ACCESS_RANDOM) {
            saveStatus(COB_STATUS_47_INPUT_DENIED, fnstatus);
            return;
        }

        int ret = this.start_(cond, key);
        if (ret == COB_STATUS_00_SUCCESS) {
            this.flag_end_of_file = false;
            this.flag_begin_of_file = false;
            this.flag_first_read = 1;
        }

        saveStatus(ret, fnstatus);
    }

    /**
     * 状態の検査とファイル状態の設定を行わずに{@link #start_}を呼び出す。
     *
     * @param cond 比較条件（{@code COB_EQ}などの{@code START}/{@code READ}の比較条件）
     * @param key 比較に使用するキー
     * @param fnstatus 使用しない
     */
    public void startEx(int cond, AbstractCobolField key, AbstractCobolField fnstatus) {
        this.start_(cond, key);
    }

    /**
     * {@code START}文のファイル編成ごとの処理。サブクラスでオーバーライドする。基底クラスでは何もせず0を返す。
     *
     * @param cond 比較条件（{@code COB_EQ}などの{@code START}/{@code READ}の比較条件）
     * @param key 比較に使用するキー
     * @return ファイル状態（{@code COB_STATUS_*}）
     */
    public int start_(int cond, AbstractCobolField key) {
        System.out.println("super.start");
        return 0;
    }

    /**
     * READ文を実行する。トレースが有効であれば、操作をOpenTelemetryのスパンとして記録する。
     *
     * @param key キー項目(無ければnull)
     * @param fnstatus FILE STATUSに指定したデータ項目(無ければnull)
     * @param readOpts READのオプション
     */
    public void read(AbstractCobolField key, AbstractCobolField fnstatus, int readOpts) {
        Object span = CobolTelemetry.fileStart("READ", true, this.select_name);
        if (span == null) {
            readImpl(key, fnstatus, readOpts);
        } else {
            try {
                readImpl(key, fnstatus, readOpts);
            } catch (RuntimeException | Error e) {
                CobolTelemetry.fileEnd(span, null, e);
                throw e;
            }
        }
        if (this.file_status[0] == '0') {
            this.recordsRead++;
        }
        CobolTelemetry.fileEnd(span, this.file_status, null);
    }

    /**
     * COBOLの{@code READ}文を実行する。ファイルの状態とオープンモードを検査し、ロックの指定を調整してから、キーがあれば{@link #read_}を、無ければ{@link #readNext}を呼び出し、結果のファイル状態を設定する。
     *
     * @param key 読み込むレコードのキー。順次読み込みの場合はnull
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     * @param readOpts {@code READ}のオプション（{@code COB_READ_*}の論理和）
     */
    private void readImpl(AbstractCobolField key, AbstractCobolField fnstatus, int readOpts) {
        byte[] sbuff = new byte[3];
        String openMode = openModeToString(this.last_open_mode);
        String readOptStr = readOptsToString(readOpts);
        if (invokeFun(COB_IO_READ, this, key, null, fnstatus, openMode, null, readOptStr) != 0) {
            for (int i = 0; i < 3; ++i) {
                sbuff[i] = 0;
            }

            if (fnstatus == null) {
                return;
            }

            for (int i = 0; i < 2; ++i) {
                sbuff[i] = fnstatus.getDataStorage().getByte(i);
            }
            int status = Integer.parseInt(new String(sbuff, AbstractCobolField.charSetSJIS));
            saveStatus(status, fnstatus);
            return;
        }

        this.flag_read_done = false;
        if (this.flag_nonexistent) {
            if (this.flag_first_read == 0) {
                saveStatus(COB_STATUS_23_KEY_NOT_EXISTS, fnstatus);
                runPostProcess(fnstatus);
                return;
            }
            this.flag_first_read = 0;
            saveStatus(COB_STATUS_10_END_OF_FILE, fnstatus);
            runPostProcess(fnstatus);
            return;
        }

        /* sequential read at the end of file is an error */
        if (key == null) {
            if (this.flag_end_of_file && (readOpts & COB_READ_PREVIOUS) == 0) {
                saveStatus(COB_STATUS_46_READ_ERROR, fnstatus);
                runPostProcess(fnstatus);
                return;
            }
            if (this.flag_begin_of_file && (readOpts & COB_READ_PREVIOUS) != 0) {
                saveStatus(COB_STATUS_46_READ_ERROR, fnstatus);
                runPostProcess(fnstatus);
                return;
            }
        }

        if (this.open_mode == COB_OPEN_CLOSED
                || this.open_mode == COB_OPEN_OUTPUT
                || this.open_mode == COB_OPEN_EXTEND) {
            saveStatus(COB_STATUS_47_INPUT_DENIED, fnstatus);
            runPostProcess(fnstatus);
            return;
        }

        if (this.organization == COB_ORG_INDEXED) {
            if (this.open_mode != COB_OPEN_I_O || (this.lock_mode & COB_LOCK_EXCLUSIVE) != 0) {
                readOpts &= ~COB_READ_LOCK;
            } else if ((this.lock_mode & COB_LOCK_AUTOMATIC) != 0
                    && (readOpts & COB_READ_NO_LOCK) == 0) {
                readOpts |= COB_READ_LOCK;
            }
        } else {
            readOpts &= ~COB_READ_LOCK;
        }

        int ret;
        if (key != null) {
            ret = this.read_(key, readOpts);
        } else {
            ret = this.readNext(readOpts);
        }

        switch (ret) {
            case COB_STATUS_00_SUCCESS:
                this.flag_first_read = 0;
                this.flag_read_done = true;
                this.flag_end_of_file = false;
                this.flag_begin_of_file = false;
                if (this.record_size != null && this.organization != COB_ORG_LINE_SEQUENTIAL) {
                    this.record_size.setInt(record.getSize());
                }
                break;
            case COB_STATUS_10_END_OF_FILE:
                if ((readOpts & COB_READ_PREVIOUS) != 0) {
                    this.flag_begin_of_file = true;
                } else {
                    this.flag_end_of_file = true;
                }
                break;
            default:
                break;
        }

        saveStatus(ret, fnstatus);
    }

    /**
     * キーを指定せずに順次読み込みで{@code READ}文を実行する。
     *
     * @param key 使用しない
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     * @param readOpts {@code READ}のオプション（{@code COB_READ_*}の論理和）
     */
    public void read(int key, AbstractCobolField fnstatus, int readOpts) {
        this.read(null, fnstatus, readOpts);
    }

    /**
     * 状態の検査とファイル状態の設定を行わずに{@link #read_}を呼び出す。
     *
     * @param key 読み込むレコードのキー
     * @param fnstatus 使用しない
     * @param readOpts {@code READ}のオプション（{@code COB_READ_*}の論理和）
     */
    public void readEx(AbstractCobolField key, AbstractCobolField fnstatus, int readOpts) {
        this.read_(key, readOpts);
    }

    /**
     * キーを指定した{@code READ}文のファイル編成ごとの処理。サブクラスでオーバーライドする。基底クラスでは何もせず0を返す。
     *
     * @param key 読み込むレコードのキー
     * @param readOpts {@code READ}のオプション（{@code COB_READ_*}の論理和）
     * @return ファイル状態（{@code COB_STATUS_*}）
     */
    public int read_(AbstractCobolField key, int readOpts) {
        System.out.println("super.read");
        return 0;
    }

    /**
     * 順次読み込みの{@code READ}文のファイル編成ごとの処理。サブクラスでオーバーライドする。基底クラスでは何もせず0を返す。
     *
     * @param readOpts {@code READ}のオプション（{@code COB_READ_*}の論理和）
     * @return ファイル状態（{@code COB_STATUS_*}）
     */
    public int readNext(int readOpts) {
        System.out.println("super.readNext");
        return 0;
    }

    /**
     * WRITE文を実行する。トレースが有効であれば、操作をOpenTelemetryのスパンとして記録する。
     *
     * @param rec レコード
     * @param opt WRITEのオプション
     * @param fnstatus FILE STATUSに指定したデータ項目(無ければnull)
     * @throws CobolStopRunException STOP RUNが発生した場合
     */
    public void write(AbstractCobolField rec, int opt, AbstractCobolField fnstatus)
            throws CobolStopRunException {
        Object span = CobolTelemetry.fileStart("WRITE", true, this.select_name);
        if (span == null) {
            writeImpl(rec, opt, fnstatus);
        } else {
            try {
                writeImpl(rec, opt, fnstatus);
            } catch (CobolStopRunException | RuntimeException | Error e) {
                // WRITE中のCobolStopRunExceptionはランタイムエラーによる異常終了なので、エラーとする
                CobolTelemetry.fileEnd(span, null, e);
                throw e;
            }
        }
        if (this.file_status[0] == '0') {
            this.recordsWritten++;
        }
        CobolTelemetry.fileEnd(span, this.file_status, null);
    }

    /**
     * COBOLの{@code WRITE}文を実行する。オープンモードとレコード長を検査してから{@link #write_}を呼び出し、結果のファイル状態を設定する。順次アクセスで{@code I-O}モードのファイルに対し、{@code WRITE}を{@code REWRITE}とみなす設定が有効な場合は{@link #rewrite}を実行する。
     *
     * @param rec 書き込むレコード
     * @param opt {@code WRITE}のオプション（{@code COB_WRITE_*}の論理和と行数）
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     * @throws CobolStopRunException 書き込み中に実行が停止された場合
     */
    private void writeImpl(AbstractCobolField rec, int opt, AbstractCobolField fnstatus)
            throws CobolStopRunException {
        if (this.access_mode == COB_ACCESS_SEQUENTIAL
                && this.last_open_mode == COB_OPEN_I_O
                && CobolUtil.cob_io_rewwrite_assumed()) {
            // 公開メソッドのrewriteを呼ぶと、トレースのスパンとレコード数が二重になる
            this.rewriteImpl(rec, opt, fnstatus);
            return;
        }

        String openMode = openModeToString(this.last_open_mode);
        if (invokeFun(
                        COB_IO_WRITE,
                        this,
                        null,
                        rec.getDataStorage(),
                        fnstatus,
                        openMode,
                        null,
                        null)
                != 0) {
            return;
        }

        this.flag_read_done = false;
        if (this.access_mode == COB_ACCESS_SEQUENTIAL) {
            if (this.open_mode == COB_OPEN_CLOSED
                    || this.open_mode == COB_OPEN_INPUT
                    || this.open_mode == COB_OPEN_I_O) {
                saveStatus(COB_STATUS_48_OUTPUT_DENIED, fnstatus);
                runPostProcess(fnstatus);
                return;
            }
        } else {
            if (this.open_mode == COB_OPEN_CLOSED
                    || this.open_mode == COB_OPEN_INPUT
                    || this.open_mode == COB_OPEN_EXTEND) {
                saveStatus(COB_STATUS_48_OUTPUT_DENIED, fnstatus);
                runPostProcess(fnstatus);
                return;
            }
        }

        int tmpsize = this.record.getSize();
        if (this.record_size != null) {
            this.record.setSize(this.record_size.getInt());
        } else {
            this.record.setSize(rec.getSize());
        }

        if (this.record.getSize() < this.record_min || this.record_max < this.record.getSize()) {
            saveStatus(COB_STATUS_44_RECORD_OVERFLOW, fnstatus);
            runPostProcess(fnstatus);
            return;
        }

        int ret = this.write_(opt);

        if (cob_do_sync != 0 && ret == 0) {
            cob_sync(this, cob_do_sync);
        }

        this.record.setSize(tmpsize);
        saveStatus(ret, fnstatus);
    }

    /**
     * 状態の検査とファイル状態の設定を行わずに{@link #write_}を呼び出す。
     *
     * @param rec 使用しない
     * @param opt {@code WRITE}のオプション（{@code COB_WRITE_*}の論理和と行数）
     * @param fnstatus 使用しない
     * @throws CobolStopRunException 書き込み中に実行が停止された場合
     */
    public void writeEx(AbstractCobolField rec, int opt, AbstractCobolField fnstatus)
            throws CobolStopRunException {
        this.write_(opt);
    }

    /**
     * {@code WRITE}文のファイル編成ごとの処理。サブクラスでオーバーライドする。基底クラスでは何もせず0を返す。
     *
     * @param opt {@code WRITE}のオプション（{@code COB_WRITE_*}の論理和と行数）
     * @return ファイル状態（{@code COB_STATUS_*}）
     * @throws CobolStopRunException 書き込み中に実行が停止された場合
     */
    public int write_(int opt) throws CobolStopRunException {
        System.out.println("super.write");
        return 0;
    }

    // libcob/fileio.cのcob_file_write_optの実装
    /**
     * {@code WRITE}の{@code ADVANCING}の指定に従って、指定した行数の改行または改ページ文字を出力する。{@code LINAGE}句を持つファイルでは{@link #linage_write_opt}に処理を任せる。
     *
     * @param opt {@code WRITE}のオプション（{@code COB_WRITE_*}の論理和と行数）
     * @return 成功した場合は0、失敗した場合はファイル状態（{@code COB_STATUS_*}）
     * @throws CobolStopRunException 出力中に実行が停止された場合
     */
    protected int file_write_opt(int opt) throws CobolStopRunException {
        if ((this.flag_select_features & COB_SELECT_LINAGE) != 0) {
            return linage_write_opt(opt);
        }
        if ((opt & COB_WRITE_LINES) != 0) {
            for (int i = opt & COB_WRITE_MASK; i > 0; i--) {
                this.file.putc((byte) '\n');
            }
        } else if ((opt & COB_WRITE_PAGE) != 0) {
            this.file.putc((byte) '\f');
        }
        return 0;
    }

    /**
     * REWRITE文を実行する。トレースが有効であれば、操作をOpenTelemetryのスパンとして記録する。
     *
     * @param rec レコード
     * @param opt REWRITEのオプション
     * @param fnstatus FILE STATUSに指定したデータ項目(無ければnull)
     */
    public void rewrite(AbstractCobolField rec, int opt, AbstractCobolField fnstatus) {
        Object span = CobolTelemetry.fileStart("REWRITE", true, this.select_name);
        if (span == null) {
            rewriteImpl(rec, opt, fnstatus);
        } else {
            try {
                rewriteImpl(rec, opt, fnstatus);
            } catch (RuntimeException | Error e) {
                CobolTelemetry.fileEnd(span, null, e);
                throw e;
            }
        }
        if (this.file_status[0] == '0') {
            this.recordsRewritten++;
        }
        CobolTelemetry.fileEnd(span, this.file_status, null);
    }

    /**
     * COBOLの{@code REWRITE}文を実行する。オープンモード、直前の{@code READ}、レコード長を検査してから{@link #rewrite_}を呼び出し、結果のファイル状態を設定する。
     *
     * @param rec 書き換えるレコード
     * @param opt {@code REWRITE}のオプション（{@code COB_WRITE_LOCK}など）
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     */
    private void rewriteImpl(AbstractCobolField rec, int opt, AbstractCobolField fnstatus) {
        String openMode = openModeToString(this.last_open_mode);
        if (invokeFun(COB_IO_REWRITE, this, null, null, fnstatus, openMode, null, null) != 0) {
            this.last_open_mode = (char) Integer.parseInt(openMode);
            return;
        }

        boolean readDone = this.flag_read_done;
        this.flag_read_done = false;

        if (this.open_mode == COB_OPEN_CLOSED || this.open_mode != COB_OPEN_I_O) {
            saveStatus(COB_STATUS_49_I_O_DENIED, fnstatus);
            runPostProcess(fnstatus);
            return;
        }
        if (this.access_mode == COB_ACCESS_SEQUENTIAL && !readDone) {
            saveStatus(COB_STATUS_43_READ_NOT_DONE, fnstatus);
            runPostProcess(fnstatus);
            return;
        }
        if (this.organization == COB_ORG_SEQUENTIAL) {
            if (this.record.getSize() != rec.getSize()) {
                saveStatus(COB_STATUS_44_RECORD_OVERFLOW, fnstatus);
                runPostProcess(fnstatus);
                return;
            }
            if (this.record_size != null) {
                if (this.record.getSize() != this.record_size.getInt()) {
                    saveStatus(COB_STATUS_44_RECORD_OVERFLOW, fnstatus);
                    runPostProcess(fnstatus);
                    return;
                }
            }
        }
        int ret = this.rewrite_(opt);
        if (cob_do_sync != 0 && ret == 0) {
            cob_sync(this, cob_do_sync);
        }

        saveStatus(ret, fnstatus);
    }

    /**
     * 状態の検査とファイル状態の設定を行わずに{@link #rewrite_}を呼び出す。
     *
     * @param rec 使用しない
     * @param opt {@code REWRITE}のオプション（{@code COB_WRITE_LOCK}など）
     * @param fnstatus 使用しない
     */
    public void rewriteEx(AbstractCobolField rec, int opt, AbstractCobolField fnstatus) {
        this.rewrite_(opt);
    }

    /**
     * {@code REWRITE}文のファイル編成ごとの処理。サブクラスでオーバーライドする。基底クラスでは何もせず0を返す。
     *
     * @param opt {@code REWRITE}のオプション（{@code COB_WRITE_LOCK}など）
     * @return ファイル状態（{@code COB_STATUS_*}）
     */
    public int rewrite_(int opt) {
        System.out.println("super.rewrite");
        return 0;
    }

    /**
     * DELETE文を実行する。トレースが有効であれば、操作をOpenTelemetryのスパンとして記録する。
     *
     * @param fnstatus FILE STATUSに指定したデータ項目(無ければnull)
     */
    public void delete(AbstractCobolField fnstatus) {
        Object span = CobolTelemetry.fileStart("DELETE", true, this.select_name);
        if (span == null) {
            deleteImpl(fnstatus);
        } else {
            try {
                deleteImpl(fnstatus);
            } catch (RuntimeException | Error e) {
                CobolTelemetry.fileEnd(span, null, e);
                throw e;
            }
        }
        if (this.file_status[0] == '0') {
            this.recordsDeleted++;
        }
        CobolTelemetry.fileEnd(span, this.file_status, null);
    }

    /**
     * COBOLの{@code DELETE}文を実行する。オープンモードと直前の{@code READ}を検査してから{@link #delete_}を呼び出し、結果のファイル状態を設定する。
     *
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     */
    private void deleteImpl(AbstractCobolField fnstatus) {
        String openMode = openModeToString(this.last_open_mode);
        if (invokeFun(COB_IO_DELETE, this, null, null, fnstatus, openMode, null, null) != 0) {
            return;
        }

        boolean readDone = this.flag_read_done;
        this.flag_read_done = false;

        if (this.open_mode == COB_OPEN_CLOSED || this.open_mode != COB_OPEN_I_O) {
            saveStatus(COB_STATUS_49_I_O_DENIED, fnstatus);
            runPostProcess(fnstatus);
            return;
        }

        if (this.access_mode == COB_ACCESS_SEQUENTIAL && !readDone) {
            saveStatus(COB_STATUS_43_READ_NOT_DONE, fnstatus);
            runPostProcess(fnstatus);
            return;
        }

        int ret = this.delete_();

        if (cob_do_sync != 0 && ret == 0) {
            cob_sync(this, cob_do_sync);
        }
        saveStatus(ret, fnstatus);
    }

    /**
     * 状態の検査とファイル状態の設定を行わずに{@link #delete_}を呼び出す。
     *
     * @param fnstatus 使用しない
     */
    public void deleteEx(AbstractCobolField fnstatus) {
        this.delete_();
    }

    /**
     * {@code DELETE}文のファイル編成ごとの処理。サブクラスでオーバーライドする。基底クラスでは何もせず0を返す。
     *
     * @return ファイル状態（{@code COB_STATUS_*}）
     */
    public int delete_() {
        System.out.println("super.delete");
        return 0;
    }

    /**
     * COBOLの{@code UNLOCK}文を実行する。{@link #unlock_}を呼び出し、ファイル状態{@code 00}を設定する。
     *
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     */
    public void unlock(AbstractCobolField fnstatus) {
        String openMode = openModeToString(this.last_open_mode);
        if (invokeFun(COB_IO_UNLOCK, this, null, null, fnstatus, openMode, null, null) != 0) {
            return;
        }
        this.unlock_();
        saveStatus(COB_STATUS_00_SUCCESS, fnstatus);
    }

    /** {@code UNLOCK}文のファイルごとの処理。オープン中であればファイルをフラッシュする。 */
    public void unlock_() {
        if (this.open_mode != COB_OPEN_CLOSED && this.open_mode != COB_OPEN_LOCKED) {
            this.file.flush();
        }
    }

    /** COBOLの{@code COMMIT}文の処理。オープン中の全ファイルに対して{@link #commit_}を実行する。 */
    public static void commit() {
        if (invokeFun(COB_IO_COMMIT, null, null, null, null, null, null, null) != 0) {
            return;
        }
        for (CobolFile l : file_cache.get()) {
            l.commit_();
        }
    }

    /**
     * COBOLの{@code COMMIT}文によるファイルごとの処理。デフォルトでは{@link #unlock_}と同じ。
     * 書き込みを遅延しているファイル実装（INDEXEDファイルのOUTPUTモード等）は、
     * このメソッドをオーバーライドして遅延分を永続化する。
     */
    void commit_() {
        this.unlock_();
    }

    /**
     * COBOLの{@code ROLLBACK}文の処理。オープン中の全ファイルに対して{@link #rollback_}を実行する。
     *
     * <p>参照実装(opensource COBOL 1.xとGnuCOBOL 3.xのcob_rollback)は
     * {@code COMMIT}文と同じくレコードロックの解放しか行わない。書き込みが常にその場で
     * 永続化される実装では取り消せる変更が存在しないためである。本実装もそれに倣うが、
     * INDEXEDファイルのOUTPUTモードのように実際に未コミットの書き込みを保持している場合は、
     * {@link CobolIndexedFile#rollback_}がそれを取り消す。
     */
    public static void rollback() {
        if (invokeFun(COB_IO_ROLLBACK, null, null, null, null, null, null, null) != 0) {
            return;
        }
        for (CobolFile l : file_cache.get()) {
            l.rollback_();
        }
    }

    /**
     * COBOLの{@code ROLLBACK}文によるファイルごとの処理。デフォルトでは{@link #unlock_}と同じ。
     * 書き込みを遅延しているファイル実装（INDEXEDファイルのOUTPUTモード等）は、
     * このメソッドをオーバーライドして遅延分を取り消す。
     */
    void rollback_() {
        this.unlock_();
    }

    /// libcob/fileio.cのcob_exit_fileioの実装 TODO 一部だけ実装したため残りを実装する
    /**
     * プログラム終了時に、開いたままのファイルを警告を出力した上で暗黙的にクローズする。
     * これによりバッファリングされた書き込み（順編成ファイルの書き込みバッファや、
     * INDEXEDファイルのOUTPUTモードで遅延されたコミット）がフラッシュされる。
     */
    public static void exitFileIO() {
        // closeが成功するとキャッシュから取り除かれるため、反復中の変更を避けて複製を回す
        for (CobolFile f : new ArrayList<CobolFile>(file_cache.get())) {
            if (f.open_mode != COB_OPEN_CLOSED && f.open_mode != COB_OPEN_LOCKED) {
                String filename = f.assign.fieldToString();
                System.err.print(
                        String.format(
                                "WARNING - Implicit CLOSE of %s (\"%s\") %c",
                                f.select_name, filename, '\n'));
                try {
                    f.close(COB_CLOSE_NORMAL, null);
                    if (f.file_status[0] != '0' || f.file_status[1] != '0') {
                        // 暗黙のクローズが失敗すると、遅延されていた書き込みが
                        // 永続化されないままプログラムが正常終了してしまう。
                        // 呼び出し元にステータスを返す先がないため警告を出力する
                        System.err.print(
                                String.format(
                                        "WARNING - Implicit CLOSE of %s (\"%s\") failed with file"
                                                + " status %c%c%c",
                                        f.select_name,
                                        filename,
                                        (char) f.file_status[0],
                                        (char) f.file_status[1],
                                        '\n'));
                    }
                } catch (RuntimeException e) {
                    System.err.println("Failed to close " + f.select_name);
                }
            }
        }
    }

    // libcob/fileio.cのcob_syncの実装
    /**
     * {@code COB_SYNC}の設定に従って、更新したファイルをフラッシュする。整列併合用ファイルは対象外である。
     *
     * @param f 対象のファイル
     * @param mode {@link #cob_do_sync}の値
     */
    protected void cob_sync(CobolFile f, int mode) {
        // TODO
        // INDEXEDファイル実装時にやる
        // if (f.organization == COB_ORG_INDEXED) {
        // }
        if (f.organization != COB_ORG_SORT) {
            this.file.flush();
            if (mode == 2) {
                this.file.flush();
            }
        }
    }

    // libcob/fileio.cのcob_init_fileioの実装
    /** ファイル入出力に関する環境変数（{@code COB_SYNC}、{@code COB_FILE_PATH}、{@code COB_LS_NULLS}、{@code COB_LS_FIXED}、{@code COB_VARSEQ_FORMAT}）を読み込んで設定を初期化する。 */
    public static void cob_init_fileio() {
        String s = CobolUtil.getEnv("COB_SYNC");
        if (s != null) {
            if (s.charAt(0) == 'Y' || s.charAt(0) == 'y') {
                cob_do_sync = 1;
            }
            if (s.charAt(0) == 'P' || s.charAt(0) == 'p') {
                cob_do_sync = 2;
            }
        }

        cob_file_path = CobolUtil.getEnv("COB_FILE_PATH");
        if (cob_file_path != null) {
            if (cob_file_path.charAt(0) == '\0' || cob_file_path.charAt(0) == ' ') {
                cob_file_path = null;
            }
        }

        cob_ls_nulls = CobolUtil.getEnv("COB_LS_NULLS");
        cob_ls_fixed = CobolUtil.getEnv("COB_LS_FIXED");
        cob_varseq_format = varseqFormatFromEnv();
    }

    /**
     * 環境変数{@code COB_VARSEQ_FORMAT}を読み取る。{@code 0}から{@code 3}の整数でなければ、警告を出力してデフォルト値を使う。
     *
     * @return レコード長の形式（{@code VARSEQ_FORMAT_*}）
     */
    private static int varseqFormatFromEnv() {
        String s = CobolUtil.getEnv("COB_VARSEQ_FORMAT");
        if (s == null) {
            return VARSEQ_FORMAT_BE32;
        }
        switch (s.trim()) {
            case "0":
                return VARSEQ_FORMAT_BE16_NUL;
            case "1":
                return VARSEQ_FORMAT_BE32;
            case "2":
                return VARSEQ_FORMAT_NATIVE32;
            case "3":
                return VARSEQ_FORMAT_BE16;
            default:
                System.err.println("Warning: COB_VARSEQ_FORMAT format invalid, ignored.");
                return VARSEQ_FORMAT_BE32;
        }
    }

    /** 直近に入出力を行ったファイルのファイル状態に対応するエラーメッセージを、ファイル名とともに標準エラー出力に出力する。{@code FILE STATUS}句の無いファイルで入出力エラーが発生したときに、生成されたコードが呼び出す。 */
    public static void defaultErrorHandle() {
        byte[] fileStatus = errorFile.get().file_status;
        int status = (fileStatus[0] - '0') * 10 + (fileStatus[1] - '0');
        String msg;
        switch (status) {
            case COB_STATUS_10_END_OF_FILE:
                msg = "End of file";
                break;
            case COB_STATUS_14_OUT_OF_KEY_RANGE:
                msg = "Key out of range";
                break;
            case COB_STATUS_21_KEY_INVALID:
                msg = "Key order not ascending";
                break;
            case COB_STATUS_22_KEY_EXISTS:
                msg = "Record key already exists";
                break;
            case COB_STATUS_23_KEY_NOT_EXISTS:
                msg = "Record key does not exist";
                break;
            case COB_STATUS_30_PERMANENT_ERROR:
                msg = "Permanent file error";
                break;
            case COB_STATUS_35_NOT_EXISTS:
                msg = "File does not exist";
                break;
            case COB_STATUS_37_PERMISSION_DENIED:
                msg = "Permission denied";
                break;
            case COB_STATUS_41_ALREADY_OPEN:
                msg = "File already open";
                break;
            case COB_STATUS_42_NOT_OPEN:
                msg = "File not open";
                break;
            case COB_STATUS_43_READ_NOT_DONE:
                msg = "READ must be executed first";
                break;
            case COB_STATUS_44_RECORD_OVERFLOW:
                msg = "Record overflow";
                break;
            case COB_STATUS_46_READ_ERROR:
                msg = "Failed to read";
                break;
            case COB_STATUS_47_INPUT_DENIED:
                msg = "READ/START not allowed";
                break;
            case COB_STATUS_48_OUTPUT_DENIED:
                msg = "WRITE not allowed";
                break;
            case COB_STATUS_49_I_O_DENIED:
                msg = "DELETE/REWRITE not allowed";
                break;
            case COB_STATUS_51_RECORD_LOCKED:
                msg = "Record locked by another file connector";
                break;
            case COB_STATUS_52_EOP:
                msg = "A page overflow condition occurred";
                break;
            case COB_STATUS_57_I_O_LINAGE:
                msg = "LINAGE values invalid";
                break;
            case COB_STATUS_61_FILE_SHARING:
                msg = "File sharing conflict";
                break;
            case COB_STATUS_91_NOT_AVAILABLE:
                msg = "Runtime library is not configured for this operation";
                break;
            default:
                msg = "Unknown file error";
                break;
        }
        String filename = errorFile.get().assign.fieldToString();
        CobolUtil.runtimeError(
                String.format("%s (STATUS = %02d) File : '%s'", msg, status, filename));
    }

    /**
     * COBOLの{@code DELETE FILE}文を実行する。クローズしているファイルを削除し、結果のファイル状態を設定する。削除に失敗した場合は、ファイルを開いてみて失敗の原因に対応するファイル状態を設定する。
     *
     * @param fnstatus ファイル状態を格納する{@code FILE STATUS}のデータ項目。nullでもよい
     */
    public void cob_delete_file(AbstractCobolField fnstatus) {
        String openMode = openModeToString(this.last_open_mode);
        if (invokeFun(COB_IO_DELETE_FILE, this, null, null, fnstatus, openMode, null, null) != 0) {
            return;
        }

        if (this.open_mode == COB_OPEN_LOCKED) {
            saveStatus(COB_STATUS_38_CLOSED_WITH_LOCK, fnstatus);
            return;
        }

        /* file is already open */
        if (this.open_mode != COB_OPEN_CLOSED) {
            saveStatus(COB_STATUS_41_ALREADY_OPEN, fnstatus);
            return;
        }

        if (this.special != 0) {
            saveStatus(COB_STATUS_30_PERMANENT_ERROR, fnstatus);
            return;
        }

        String openName;
        byte[] openBuff = new byte[COB_SMALL_BUFF];
        byte[] openEnv = new byte[COB_SMALL_BUFF];
        if (this.assign == null) {
            openName = this.select_name;
        } else {
            openName = this.assign.fieldToString();
        }

        byte[] src;
        byte[] dst;
        boolean simple;
        if (CobolModule.getCurrentModule().flag_filename_mapping != 0) {
            src = openName.getBytes(AbstractCobolField.charSetSJIS);
            dst = openBuff;
            simple = true;
            int srcI = 0;
            int dstI = 0;
            while (srcI < src.length) {
                char c = (char) src[srcI];
                if (!Character.isLetterOrDigit(c) && c != '_' && c != '-') {
                    simple = false;
                }
                if (c == '$') {
                    int i;
                    for (i = 1; srcI + i < src.length; i++) {
                        char d = (char) src[srcI + i];
                        if (!Character.isLetterOrDigit(d) && d != '_' && c != '-') {
                            break;
                        }
                    }
                    for (int j = 0; j < i - 1; ++j) {
                        openEnv[j] = src[srcI + 1 + j];
                    }
                    openEnv[i - 1] = 0;
                    String p =
                            CobolUtil.getEnv(
                                    new String(
                                            Arrays.copyOfRange(openEnv, 0, i - 1),
                                            AbstractCobolField.charSetSJIS));
                    if (p != null) {
                        byte[] pbytes = p.getBytes(AbstractCobolField.charSetSJIS);
                        for (int j = 0; j < pbytes.length; ++j) {
                            dst[dstI + j] = pbytes[j];
                        }
                        dstI += pbytes.length;
                    }
                    srcI += i;
                } else {
                    dst[dstI++] = src[srcI++];
                }
            }

            openName = new String(Arrays.copyOfRange(dst, 0, dstI), AbstractCobolField.charSetSJIS);

            byte[] fileOpenNameBytes = openName.getBytes(AbstractCobolField.charSetSJIS);
            cb_get_jisword_buff(openBuff, fileOpenNameBytes, COB_SMALL_BUFF);

            if (simple) {
                int i;
                for (i = 0; i < NUM_PREFIX; i++) {
                    byte[] prefixedName =
                            concatString(prefix[i], openName)
                                    .getBytes(AbstractCobolField.charSetSJIS);
                    String p =
                            CobolUtil.getEnv(
                                    new String(prefixedName, AbstractCobolField.charSetSJIS));
                    if (p != null) {
                        fileOpenNameBytes = p.getBytes(AbstractCobolField.charSetSJIS);
                        break;
                    }
                }

                if (i == NUM_PREFIX && cob_file_path != null) {
                    byte[] pathName =
                            concatString(cob_file_path, "/", openName)
                                    .getBytes(AbstractCobolField.charSetSJIS);
                    fileOpenNameBytes = pathName;
                }
            }

            openName = new String(fileOpenNameBytes, AbstractCobolField.charSetSJIS);
        }

        Path filePath;
        if (this.assign == null) {
            filePath = Paths.get(this.select_name);
        } else {
            filePath = Paths.get(this.assign.fieldToString());
        }
        try {
            saveStatus(COB_STATUS_00_SUCCESS, fnstatus);
            Files.delete(filePath);
        } catch (IOException e) {
            int mode = (int) this.last_open_mode;
            try {
                // エラーの種類を調べるためだけにオープンするので、取得したロックとチャネルはすぐに手放す
                int openResult = this.open_(openName, mode, 0);
                this.releaseLockLease(this.file.detachChannel());
                switch (openResult) {
                    case ENOENT:
                        saveStatus(COB_STATUS_35_NOT_EXISTS, fnstatus);
                        return;
                    case EACCESS:
                    case EISDIR:
                    case EROFS:
                        saveStatus(COB_STATUS_37_PERMISSION_DENIED, fnstatus);
                        return;
                    case EAGAIN:
                    case COB_STATUS_61_FILE_SHARING:
                        saveStatus(COB_STATUS_61_FILE_SHARING, fnstatus);
                        return;
                    case COB_STATUS_91_NOT_AVAILABLE:
                        saveStatus(COB_STATUS_91_NOT_AVAILABLE, fnstatus);
                        return;
                    case COB_STATUS_92_VERSION_INCOMPATIBLE:
                        saveStatus(COB_STATUS_92_VERSION_INCOMPATIBLE, fnstatus);
                        return;
                    case COB_LINAGE_INVALID:
                        saveStatus(COB_STATUS_57_I_O_LINAGE, fnstatus);
                        return;
                    default:
                        saveStatus(COB_STATUS_30_PERMANENT_ERROR, fnstatus);
                        break;
                }
            } catch (IOException e1) {
                // ロックを取得した後で例外が発生した場合も、取得したロックとチャネルを手放す
                this.releaseLockLease(this.file.detachChannel());
                saveStatus(COB_STATUS_30_PERMANENT_ERROR, fnstatus);
            }
        }
    }

    /**
     * {@code SELECT}句で指定されたファイル名を取得する。
     *
     * @return {@code SELECT}句で指定されたファイル名
     */
    public String getSelectName() {
        // CobolFile cobolFile = new CobolFile();
        return this.select_name;
    }

    /**
     * 直近の入出力のファイル状態を保持するバッファを取得する。
     *
     * @return ファイル状態を保持する2バイトのバッファ
     */
    public byte[] getFileStatus() {
        // CobolFile cobolFile = new CobolFile();
        return this.file_status;
    }

    /** EXTERNALファイルのファイルステータスの対応表(実行単位ごとに保持するためスレッドごとに独立) */
    private static final ThreadLocal<Map<String, byte[]>> externalFileStatusTable =
            ThreadLocal.withInitial(HashMap::new);

    /**
     * {@code EXTERNAL}ファイルのファイル状態を保持するバッファを取得する。まだ無い場合は作成して登録する。
     *
     * @param key ファイルの名前
     * @return ファイル状態を保持する2バイトのバッファ
     */
    public static byte[] getExternalFileStatus(String key) {
        Map<String, byte[]> table = externalFileStatusTable.get();
        byte[] bytes = table.get(key);
        if (bytes == null) {
            bytes = new byte[2];
            bytes[0] = 0;
            bytes[1] = 0;
            table.put(key, bytes);
        }
        return bytes;
    }

    /** EXTERNALファイルの対応表(実行単位ごとに保持するためスレッドごとに独立) */
    private static final ThreadLocal<Map<String, CobolFile>> externalFileTable =
            ThreadLocal.withInitial(HashMap::new);

    /**
     * 登録済みの{@code EXTERNAL}ファイルを取得する。
     *
     * @param key ファイルの名前
     * @return 登録済みのファイル。登録されていない場合はnull
     */
    public static CobolFile getExternalFile(String key) {
        return externalFileTable.get().get(key);
    }

    /**
     * {@code EXTERNAL}ファイルを登録する。
     *
     * @param key ファイルの名前
     * @param value 登録するファイル
     * @return 同じ名前で以前に登録されていたファイル。無い場合はnull
     */
    public static CobolFile putExternalFile(String key, CobolFile value) {
        return externalFileTable.get().put(key, value);
    }
}
