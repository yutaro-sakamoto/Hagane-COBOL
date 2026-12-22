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
import java.nio.channels.FileChannel;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.nio.file.StandardOpenOption;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.concurrent.atomic.AtomicInteger;
import org.haganecobol.libcobj.common.CobolModule;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.data.CobolFieldAttribute;
import org.haganecobol.libcobj.data.CobolFieldFactory;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;

/**
 * {@code SORT}文・{@code MERGE}文と、{@code RELEASE}文・{@code RETURN}文の実行時処理を提供するクラス。<br>
 * 整列ファイルを使う整列・併合のほか、表（{@code OCCURS}項目）の整列も扱う。
 */
public class CobolFileSort {
    /** 整列処理の戻り値：取り出すレコードが残っていない。 */
    protected static final int COBSORTEND = 1;

    /** 整列処理の戻り値：レコードの取り出しを始めた後にレコードを投入しようとした。 */
    protected static final int COBSORTABORT = 2;

    /** 整列処理の戻り値：一時ファイルの入出力に失敗した。 */
    protected static final int COBSORTFILEERR = 3;

    /** 整列処理の戻り値：整列ファイルが初期化されていない。 */
    protected static final int COBSORTNOTOPEN = 4;

    /** 整列キーの順序：昇順（{@code ASCENDING KEY}）。 */
    public static final int COB_ASCENDING = 0;

    /** 整列キーの順序：降順（{@code DESCENDING KEY}）。 */
    public static final int COB_DESCENDING = 1;

    @SuppressWarnings("PMD.AvoidUsingVolatile")
    private static volatile String cob_process_id = "";

    private static final AtomicInteger cob_iteration = new AtomicInteger(0);

    /** 整列処理がメモリ上に保持するレコードの合計サイズの目安（バイト数）。現在はJavaの標準ライブラリで整列するため使用していない。 */
    protected static final int cob_sort_memory = 128 * 1024 * 1024;

    // Javaの標準ライブラリでソートするならtrue
    private static final boolean SORT_STD_LIB = true;

    /**
     * 実行単位(スレッド)ごとに保持する作業状態。<br>
     * 文の処理は複数のメソッド呼び出しにまたがって状態を共有するため、スレッドごとに独立させる。
     */
    private static final class State {
        List<CobolDataStorage> dataList;

        int sortNKeys;

        CobolFileKey[] sortKeys;

        CobolDataStorage sortCollate;

        CobolDataStorage pivotStorage = new CobolDataStorage();

        CobolDataStorage leftStorage = new CobolDataStorage();

        CobolDataStorage rightStorage = new CobolDataStorage();

        CobolDataStorage cmpStorage1 = new CobolDataStorage();

        CobolDataStorage cmpStorage2 = new CobolDataStorage();

        CobolDataStorage copyBuffer = null;

        CobolDataStorage tmpRecord = new CobolDataStorage();

        int copyBufferSizeMax = 0;

        int[] sortBuffer = null;

        AbstractCobolField cmpField1 =
                CobolFieldFactory.makeCobolField(
                        0,
                        cmpStorage1,
                        new CobolFieldAttribute(
                                CobolFieldAttribute.COB_TYPE_ALPHANUMERIC, 0, 0, 0, null));

        AbstractCobolField cmpField2 =
                CobolFieldFactory.makeCobolField(
                        0,
                        cmpStorage2,
                        new CobolFieldAttribute(
                                CobolFieldAttribute.COB_TYPE_ALPHANUMERIC, 0, 0, 0, null));
    }

    /** 現在のスレッドの作業状態。実行単位はスレッドごとに独立しているため、スレッドごとに保持する。 */
    private static final ThreadLocal<State> state = ThreadLocal.withInitial(State::new);

    /** 現在のスレッドに紐づく作業状態を破棄する。実行単位の終了時に呼び出す。 */
    public static void resetThreadState() {
        state.remove();
    }

    /**
     * libcob/fileio.cのsort_cmpsの実装
     *
     * @param s1 比較するデータの一方
     * @param s2 比較するデータの他方
     * @param size 比較するバイト数
     * @param col 照合順序の変換表。nullならバイト値のまま比較する
     * @return {@code s1}が小さければ負、等しければ0、大きければ正の値
     */
    private static int sortCmps(
            CobolDataStorage s1, CobolDataStorage s2, int size, CobolDataStorage col) {
        if (col != null) {
            for (int i = 0; i < size; ++i) {
                int ret = (col.getByte(s1.getByte(i)) & 0xff) - (col.getByte(s2.getByte(i)) & 0xff);
                if (ret != 0) {
                    return ret;
                }
            }
        } else {
            for (int i = 0; i < size; ++i) {
                int ret = (s1.getByte(i) & 0xff) - (s2.getByte(i) & 0xff);
                if (ret != 0) {
                    return ret;
                }
            }
        }
        return 0;
    }

    private static void uniqueCopy(CobolDataStorage s1, CobolDataStorage s2, int size) {
        for (int i = 0; i < size; ++i) {
            s1.setByte(s2.getByte(i));
        }
    }

    /**
     * libcob/fileio.cのcob_file_sort_compareの実装
     *
     * @param k1 比較するレコードの一方
     * @param k2 比較するレコードの他方
     * @param pointer 整列キーと照合順序を持つ整列ファイル
     * @return {@code k1}を先に並べるなら負、後に並べるなら正の値。キーが等しければ通し番号の順
     */
    private static int sortCompare(CobolItem k1, CobolItem k2, CobolFile pointer) {
        CobolFile f = pointer;
        long u1;
        long u2;
        int cmp;

        for (int i = 0; i < f.nkeys; i++) {
            AbstractCobolField src = f.keys[i].getField();

            CobolDataStorage d1 = k1.getItem().copy();
            d1.addIndex(f.keys[i].getOffset());

            CobolDataStorage d2 = k2.getItem().copy();
            d2.addIndex(f.keys[i].getOffset());

            AbstractCobolField f1 =
                    CobolFieldFactory.makeCobolField(src.getSize(), d1, src.getAttribute());
            AbstractCobolField f2 =
                    CobolFieldFactory.makeCobolField(src.getSize(), d2, src.getAttribute());

            if (f1.getAttribute().isTypeNumeric()) {
                cmp = f1.numericCompareTo(f2);
            } else {
                cmp =
                        sortCmps(
                                f1.getDataStorage(),
                                f2.getDataStorage(),
                                f1.getSize(),
                                f.sort_collating);
            }
            if (cmp != 0) {
                return (f.keys[i].getFlag() == COB_ASCENDING) ? cmp : -cmp;
            }
        }
        byte[] bu1 = new byte[8];
        byte[] bu2 = new byte[8];
        uniqueCopy(new CobolDataStorage(bu1), k1.getUnique(), 8);
        uniqueCopy(new CobolDataStorage(bu2), k2.getUnique(), 8);
        u1 = ByteBuffer.wrap(bu1).getLong();
        u2 = ByteBuffer.wrap(bu2).getLong();
        return u1 < u2 ? -1 : 1;
    }

    /**
     * libcob/fileio.cのcob_free_listの実装
     *
     * @param q 解放するリストの先頭（Javaでは何もしない）
     */
    private static void cob_free_list(CobolItem q) {
        // nothing to do
    }

    /**
     * libcob/fileio.cのcob_new_itemの実装
     *
     * @param hp 整列の作業状態
     * @return 空きリストから取り出した要素。空きが無ければ新しく作った要素
     */
    private static CobolItem newItem(CobolSort hp) {
        CobolItem q;
        if (hp.getEmpty() != null) {
            q = hp.getEmpty();
            hp.setEmpty(q.getNext());
        } else {
            q = new CobolItem();
        }
        return q;
    }

    /**
     * libcob/fileio.cのcob_tmpfileの実装
     *
     * @return 作成した一時ファイル。作成に失敗した場合はnull
     */
    private static FileIO tmpfile() {
        FileIO fp = new FileIO();
        String s = CobolUtil.getEnv("TMPDIR");
        if (s == null) {
            s = CobolUtil.getEnv("TMP");
            if (s == null) {
                s = CobolUtil.getEnv("TEMP");
                if (s == null) {
                    s = "/tmp";
                }
            }
        }
        if ("".equals(cob_process_id)) {
            cob_process_id =
                    java.lang.management.ManagementFactory.getRuntimeMXBean()
                            .getName()
                            .split("@")[0];
        }
        String filename =
                String.format(
                        "%s/cobsort_%s_%d", s, cob_process_id, cob_iteration.getAndIncrement());
        outer:
        try {
            Files.delete(Paths.get(filename));
        } catch (IOException e1) {
            break outer;
        }
        FileChannel fc = null;
        try {
            fc =
                    FileChannel.open(
                            Paths.get(filename),
                            StandardOpenOption.READ,
                            StandardOpenOption.WRITE,
                            StandardOpenOption.CREATE,
                            StandardOpenOption.TRUNCATE_EXISTING);
        } catch (IOException e) {
            return null;
        }
        fp.setChannel(fc);
        return fp;
    }

    /**
     * libcob/fileio.cのcob_get_temp_fileの実装
     *
     * @param hp 整列の作業状態
     * @param n 一時ファイルの番号（0から3）
     * @return 一時ファイルを用意できなければtrue
     */
    private static boolean getTempFile(CobolSort hp, int n) {
        if (hp.getFile()[n].getFp() == null) {
            hp.getFile()[n].setFp(tmpfile());
            if (hp.getFile()[n].getFp() == null) {
                // TODO 暫定実装
                System.out.println("SORT is unable to auire temporary file");
                System.exit(0);
            }
        } else {
            hp.getFile()[n].getFp().rewind();
        }
        hp.getFile()[n].setCount(0);
        return hp.getFile()[n].getFp() == null;
    }

    /**
     * libcob/fileio.cのcob_sort_queuesの実装
     *
     * @param hp 整列の作業状態
     * @return 併合した結果が入ったキューの組の先頭の番号（0または2）
     */
    private static int sortQueues(CobolSort hp) {
        CobolItem q;
        int source = 0;
        int destination;
        int move;
        int n;
        int[] endOfBlock = new int[2];

        while (hp.getQueue()[source + 1].getCount() != 0) {
            destination = source ^ 2;
            hp.getQueue()[destination].setCount(0);
            hp.getQueue()[destination + 1].setCount(0);
            hp.getQueue()[destination].setFirst(null);
            hp.getQueue()[destination + 1].setFirst(null);
            for (; ; ) {
                endOfBlock[0] = hp.getQueue()[source].getCount() == 0 ? 1 : 0;
                endOfBlock[1] = hp.getQueue()[source + 1].getCount() == 0 ? 1 : 0;
                if (endOfBlock[0] != 0 && endOfBlock[1] != 0) {
                    break;
                }
                while (endOfBlock[0] == 0 || endOfBlock[1] == 0) {
                    if (endOfBlock[0] != 0) {
                        move = 1;
                    } else if (endOfBlock[1] != 0) {
                        move = 0;
                    } else {
                        n =
                                sortCompare(
                                        hp.getQueue()[source].getFirst(),
                                        hp.getQueue()[source + 1].getFirst(),
                                        hp.getPointer());
                        move = n < 0 ? 0 : 1;
                    }
                    q = hp.getQueue()[source + move].getFirst();
                    if (q.getEndOfBlock() != 0) {
                        endOfBlock[move] = 1;
                    }
                    q = hp.getQueue()[source + move].getFirst();
                    if (q.getEndOfBlock() != 0) {
                        endOfBlock[move] = 1;
                    }
                    hp.getQueue()[source + move].setFirst(q.getNext());
                    if (hp.getQueue()[destination].getFirst() == null) {
                        hp.getQueue()[destination].setFirst(q);
                    } else {
                        hp.getQueue()[destination].getLast().setNext(q);
                    }
                    hp.getQueue()[destination].setLast(q);
                    hp.getQueue()[source + move].setCount(
                            hp.getQueue()[source + move].getCount() - 1);
                    hp.getQueue()[destination].setCount(hp.getQueue()[destination].getCount() + 1);
                    q.setNext(null);
                    q.setEndOfBlock(0);
                }
                hp.getQueue()[destination].getLast().setEndOfBlock(1);
                destination ^= 1;
            }
            source = destination & 2;
        }
        return source;
    }

    /**
     * libcob/fileio.cのcob_read_itemの実装
     *
     * @param hp 整列の作業状態
     * @param n 読み込む一時ファイルとキューの番号
     * @return 成功すれば0、読み込みに失敗すれば1
     */
    private static int readItem(CobolSort hp, int n) {
        FileIO fp = hp.getFile()[n].getFp();
        if (fp.getc() != 0) {
            hp.getQueue()[n].getFirst().setEndOfBlock(1);
        } else {
            hp.getQueue()[n].getFirst().setEndOfBlock(0);
            try {
                if (fp.read(hp.getQueue()[n].getFirst().getUnique(), 8) != 8) {
                    return 1;
                }
                if (fp.read(hp.getQueue()[n].getFirst().getItem(), hp.getSize()) != hp.getSize()) {
                    return 1;
                }
            } catch (IOException e) {
                return 1;
            }
        }
        return 0;
    }

    /**
     * writeBlock内で使う補助メソッド
     *
     * @param fp 書き込み先の一時ファイル
     * @param q 書き込むレコード要素
     * @param hp 整列の作業状態
     * @return 書き込み失敗時true,それ以外はfalse
     */
    private static boolean writeItem(FileIO fp, CobolItem q, CobolSort hp) {
        byte[] blockByteData = new byte[1];
        blockByteData[0] = q.getBlockByte();
        if (!fp.write(blockByteData, 1)) {
            return true;
        }
        if (!fp.write(q.getUnique(), 8)) {
            return true;
        }
        return fp.write(q.getItem(), hp.getSize());
    }

    /**
     * libcob/fileio.cのcob_write_blockの実装
     *
     * @param hp 整列の作業状態
     * @param n 書き出すキューの番号
     * @return 成功すれば0、書き込みに失敗すれば1
     */
    private static int writeBlock(CobolSort hp, int n) {
        FileIO fp = hp.getFile()[hp.getDestinationFile()].getFp();
        for (; ; ) {
            CobolItem q = hp.getQueue()[n].getFirst();
            if (q == null) {
                break;
            }
            if (writeItem(fp, q, hp)) {
                return 1;
            }
            hp.getQueue()[n].setFirst(q.getNext());
            q.setNext(hp.getEmpty());
            hp.setEmpty(q);
        }
        hp.getQueue()[n].setCount(0);
        hp.getFile()[hp.getDestinationFile()].setCount(
                hp.getFile()[hp.getDestinationFile()].getCount() + 1);
        if (fp.putc((byte) 1) != 1) {
            return 1;
        }
        return 0;
    }

    /**
     * libcob/fileio.cのcob_copy_checkの実装
     *
     * @param from 複写元のファイル
     */
    private static void copyCheck(CobolFile to, CobolFile from) {
        CobolDataStorage toptr = to.record.getDataStorage();
        CobolDataStorage fromptr = from.record.getDataStorage();
        int tosize = to.record.getSize();
        int fromsize = from.record.getSize();
        if (tosize > fromsize) {
            for (int i = 0; i < fromsize; ++i) {
                toptr.setByte(i, fromptr.getByte(i));
            }
            for (int i = 0; i < tosize - fromsize; ++i) {
                toptr.setByte(fromsize + i, (byte) ' ');
            }
        } else {
            for (int i = 0; i < tosize; ++i) {
                toptr.setByte(i, fromptr.getByte(i));
            }
        }
    }

    /**
     * libcob/fileio.cのcob_file_sort_processの実装
     *
     * @param hp 整列の作業状態
     * @return 成功すれば0、一時ファイルの入出力に失敗すれば{@link #COBSORTFILEERR}
     */
    private static int sortProcess(CobolSort hp) {
        hp.setRetrieving(1);
        int n = sortQueues(hp);
        if (hp.getFilesUsed() == 0) {
            hp.setRetrievalQueue(n);
            return 0;
        }
        if (writeBlock(hp, n) != 0) {
            return COBSORTFILEERR;
        }
        for (int i = 0; i < 4; i++) {
            hp.getQueue()[i].setFirst(hp.getEmpty());
            hp.setEmpty(hp.getEmpty().getNext());
            hp.getQueue()[i].getFirst().setNext(null);
        }
        hp.getFile()[0].getFp().rewind();
        hp.getFile()[1].getFp().rewind();
        if (getTempFile(hp, 2)) {
            return COBSORTFILEERR;
        }
        if (getTempFile(hp, 3)) {
            return COBSORTFILEERR;
        }
        int source = 0;
        while (hp.getFile()[source].getCount() > 1) {
            int destination = source ^ 2;
            hp.getFile()[destination].setCount(0);
            hp.getFile()[destination + 1].setCount(0);
            while (hp.getFile()[source].getCount() > 0) {
                if (readItem(hp, source) != 0) {
                    return COBSORTFILEERR;
                }
                if (hp.getFile()[source + 1].getCount() > 0) {
                    if (readItem(hp, source + 1) != 0) {
                        return COBSORTFILEERR;
                    }
                } else {
                    hp.getQueue()[source + 1].getFirst().setEndOfBlock(1);
                }
                while (hp.getQueue()[source].getFirst().getEndOfBlock() == 0
                        || hp.getQueue()[source + 1].getFirst().getEndOfBlock() == 0) {
                    int move;
                    if (hp.getQueue()[source].getFirst().getEndOfBlock() != 0) {
                        move = 1;
                    } else if (hp.getQueue()[source + 1].getFirst().getEndOfBlock() != 0) {
                        move = 0;
                    } else {
                        int res =
                                sortCompare(
                                        hp.getQueue()[source].getFirst(),
                                        hp.getQueue()[source + 1].getFirst(),
                                        hp.getPointer());
                        move = res < 0 ? 0 : 1;
                    }
                    if (writeItem(
                            hp.getFile()[destination].getFp(),
                            hp.getQueue()[source + move].getFirst(),
                            hp)) {
                        return COBSORTFILEERR;
                    }
                    if (readItem(hp, source + move) != 0) {
                        return COBSORTFILEERR;
                    }
                }
                hp.getFile()[destination].setCount(hp.getFile()[destination].getCount() + 1);
                if (hp.getFile()[destination].getFp().putc((byte) 1) != 1) {
                    return COBSORTFILEERR;
                }
                hp.getFile()[source].setCount(hp.getFile()[source].getCount() - 1);
                hp.getFile()[source + 1].setCount(hp.getFile()[source + 1].getCount() - 1);
                destination ^= 1;
            }
            source = destination & 2;
            for (int i = 0; i < 4; ++i) {
                hp.getFile()[i].getFp().rewind();
            }
        }
        hp.setRetrievalQueue(source);
        if (readItem(hp, source) != 0) {
            return COBSORTFILEERR;
        }
        if (readItem(hp, source + 1) != 0) {
            return COBSORTFILEERR;
        }
        return 0;
    }

    /**
     * libcob/fileio.cのcob_file_sort_submitの実装
     *
     * @param p 投入するレコードのデータ
     * @return 成功すれば0、失敗すれば{@link #COBSORTNOTOPEN}などの戻り値
     */
    private static int sortSubmit(CobolFile f, CobolDataStorage p) {
        State st = state.get();

        if (SORT_STD_LIB) {
            st.dataList.add(new CobolDataStorage(p.getData()));
            return 0;
        } else {
            CobolSort hp = f.filex;
            if (hp == null) {
                return COBSORTNOTOPEN;
            }
            if (hp.getRetrieving() != 0) {
                return COBSORTABORT;
            }
            if (hp.getQueue()[0].getCount() + hp.getQueue()[1].getCount() >= hp.getMemory()) {
                if (hp.getFilesUsed() == 0) {
                    if (getTempFile(hp, 0)) {
                        return COBSORTFILEERR;
                    }
                    if (getTempFile(hp, 1)) {
                        return COBSORTFILEERR;
                    }
                    hp.setFilesUsed(1);
                    hp.setDestinationFile(0);
                }
                int n = sortQueues(hp);
                if (writeBlock(hp, n) != 0) {
                    return COBSORTFILEERR;
                }
                hp.setDestinationFile(hp.getDestinationFile() ^ 1);
            }

            CobolItem q = newItem(hp);
            if (f.record_size != null) {
                q.setRecordSize(f.record_size.getInt());
            } else {
                q.setRecordSize(hp.getSize());
            }
            q.setEndOfBlock(1);

            {
                byte[] bytes = new byte[8];
                ByteBuffer buf = ByteBuffer.wrap(bytes);
                buf.putInt(hp.getUnique());
                uniqueCopy(q.getUnique(), new CobolDataStorage(bytes), 8);
            }

            hp.setUnique(hp.getUnique() + 1);

            byte[] arr = p.getByteArray(0, hp.getSize());
            q.setItem(new CobolDataStorage(arr));

            MemoryStruct z;
            if (hp.getQueue()[0].getCount() <= hp.getQueue()[1].getCount()) {
                z = hp.getQueue()[0];
            } else {
                z = hp.getQueue()[1];
            }
            q.setNext(z.getFirst());
            z.setFirst(q);
            z.setCount(z.getCount() + 1);
            return 0;
        }
    }

    /**
     * libcob/fileio.cのcob_file_sort_retrieveの実装
     *
     * @param p 取り出したレコードの格納先
     * @return 成功すれば0、レコードが残っていなければ{@link #COBSORTEND}、それ以外の失敗は{@link #COBSORTNOTOPEN}などの戻り値
     */
    private static int sortRetrieve(CobolFile f, CobolDataStorage p) {
        State st = state.get();
        CobolSort hp = f.filex;
        if (hp == null) {
            return COBSORTNOTOPEN;
        }

        if (SORT_STD_LIB) {
            if (hp.getRetrieving() == 0) {
                memorySort(f);
                hp.setRetrieving(1);
            }
            if (st.dataList.isEmpty()) {
                return COBSORTEND;
            }
            CobolDataStorage storage = st.dataList.remove(0);
            p.setBytes(storage, hp.getSize());
            if (f.record_size != null) {
                f.record_size.setInt(hp.getSize());
            }
            return 0;
        }

        if (hp.getRetrieving() == 0) {
            int res = sortProcess(hp);
            if (res != 0) {
                return res;
            }
        }

        if (hp.getFilesUsed() != 0) {
            int source = hp.getRetrievalQueue();
            int move;
            if (hp.getQueue()[source].getFirst().getEndOfBlock() != 0) {
                if (hp.getQueue()[source].getFirst().getEndOfBlock() != 0) {
                    return COBSORTEND;
                }
                move = 1;
            } else if (hp.getQueue()[source].getFirst().getEndOfBlock() != 0) {
                move = 0;
            } else {
                int res =
                        sortCompare(
                                hp.getQueue()[source].getFirst(),
                                hp.getQueue()[source + 1].getFirst(),
                                hp.getPointer());
                move = res < 0 ? 0 : 1;
            }
            for (int i = 0; i < hp.getSize(); ++i) {
                p.setByte(i, hp.getQueue()[source + move].getFirst().getItem().getByte(i));
            }
            if (readItem(hp, source + move) != 0) {
                return COBSORTFILEERR;
            }
        } else {
            MemoryStruct z = hp.getQueue()[hp.getRetrievalQueue()];
            if (z.getFirst() == null) {
                return COBSORTEND;
            }
            for (int i = 0; i < hp.getSize(); ++i) {
                p.setByte(i, z.getFirst().getItem().getByte(i));
            }
            if (f.record_size != null) {
                f.record_size.setInt(z.getFirst().getRecordSize());
            }
            CobolItem next = z.getFirst().getNext();
            z.getFirst().setNext(hp.getEmpty());
            hp.setEmpty(z.getFirst());
            z.setFirst(next);
        }
        return 0;
    }

    private static void memorySort(CobolFile f) {
        State st = state.get();
        st.dataList.sort(
                new Comparator<CobolDataStorage>() {
                    @Override
                    public int compare(CobolDataStorage data1, CobolDataStorage data2) {
                        int cmp;

                        for (int i = 0; i < f.nkeys; i++) {
                            AbstractCobolField src = f.keys[i].getField();

                            CobolDataStorage d1 = data1.copy();
                            d1.addIndex(f.keys[i].getOffset());

                            CobolDataStorage d2 = data2.copy();
                            d2.addIndex(f.keys[i].getOffset());

                            AbstractCobolField f1 =
                                    CobolFieldFactory.makeCobolField(
                                            src.getSize(), d1, src.getAttribute());
                            AbstractCobolField f2 =
                                    CobolFieldFactory.makeCobolField(
                                            src.getSize(), d2, src.getAttribute());

                            if (f1.getAttribute().isTypeNumeric()) {
                                cmp = f1.numericCompareTo(f2);
                            } else {
                                cmp =
                                        sortCmps(
                                                f1.getDataStorage(),
                                                f2.getDataStorage(),
                                                f1.getSize(),
                                                f.sort_collating);
                            }
                            if (cmp != 0) {
                                return (f.keys[i].getFlag() == COB_ASCENDING) ? cmp : -cmp;
                            }
                        }
                        return 0;
                    }
                });
    }

    // libcob/fileio.cのcob_file_sort_initの実装
    /**
     * 整列ファイルの整列・併合を始めるために作業状態を初期化する。<br>
     * {@code SORT}文・{@code MERGE}文の開始時に呼び出され、続けて{@link #sortInitKey}で整列キーを登録する。
     *
     * @param f 整列ファイル
     * @param nkeys 整列キーの個数
     * @param collatingSequence 照合順序の変換表。nullなら現在のモジュールのプログラムの照合順序を使う
     * @param sortReturn 特殊レジスタ{@code SORT-RETURN}の格納領域。0に初期化する
     * @param fnstatus 整列ファイルのファイル状態を格納するデータ項目
     */
    public static void sortInit(
            CobolFile f,
            int nkeys,
            CobolDataStorage collatingSequence,
            CobolDataStorage sortReturn,
            AbstractCobolField fnstatus) {
        State st = state.get();
        int sizeOfSizeT = 8;
        CobolSort p = new CobolSort();
        p.setFnstatus(fnstatus);
        p.setSize(f.record_max);
        p.setrSize(f.record_max + sizeOfSizeT);
        p.setwSize(f.record_max + sizeOfSizeT + 1);
        p.setPointer(f);
        p.setSortReturn(sortReturn);
        sortReturn.set(0);
        // opensource COBOLでsizeof(struct cobitem) == 32だっため,32を使用した
        p.setMemory(cob_sort_memory / (p.getSize() + 32));
        st.dataList = new ArrayList<CobolDataStorage>();
        f.filex = p;
        f.keys = new CobolFileKey[nkeys];
        for (int i = 0; i < nkeys; ++i) {
            f.keys[i] = new CobolFileKey();
        }
        f.nkeys = 0;
        if (collatingSequence != null) {
            f.sort_collating = collatingSequence;
        } else {
            f.sort_collating = CobolModule.getCurrentModule().collating_sequence;
        }
        f.saveStatus(CobolFile.COB_STATUS_00_SUCCESS, fnstatus);
    }

    // libcob/fileio.cのcob_file_sort_initの実装
    /**
     * 整列ファイルの整列・併合を始めるために作業状態を初期化する。<br>
     * 照合順序の引数は使わず、現在のモジュールのプログラムの照合順序を使う。
     *
     * @param f 整列ファイル
     * @param nkeys 整列キーの個数
     * @param collatingSequence 使用しない
     * @param sortReturn 特殊レジスタ{@code SORT-RETURN}の格納領域。0に初期化する
     * @param fnstatus 整列ファイルのファイル状態を格納するデータ項目
     */
    public static void sortInit(
            CobolFile f,
            int nkeys,
            int collatingSequence,
            CobolDataStorage sortReturn,
            AbstractCobolField fnstatus) {
        sortInit(f, nkeys, null, sortReturn, fnstatus);
    }

    // libcob/fileio.cのcob_file_sort_init_keyの実装
    /**
     * 整列ファイルに整列キーを1つ追加する。キーは追加した順に優先される。
     *
     * @param f 整列ファイル
     * @param flag キーの順序（{@link #COB_ASCENDING}または{@link #COB_DESCENDING}）
     * @param field キーのデータ項目
     * @param offset レコードの先頭からキーまでのオフセット
     */
    public static void sortInitKey(CobolFile f, int flag, AbstractCobolField field, int offset) {
        f.keys[f.nkeys].setFlag(flag);
        f.keys[f.nkeys].setField(field);
        f.keys[f.nkeys].setOffset(offset);
        f.nkeys++;
    }

    // libcob/fileio.cのcob_file_sort_usingの実装
    /**
     * {@code USING}指定のファイルを開いて全レコードを読み込み、整列ファイルに投入して閉じる。
     *
     * @param sortFile 整列ファイル
     * @param dataFile {@code USING}に指定した入力ファイル
     */
    public static void sortUsing(CobolFile sortFile, CobolFile dataFile) {
        dataFile.open(CobolFile.COB_OPEN_INPUT, 0, null);
        for (; ; ) {
            dataFile.read(null, null, CobolFile.COB_READ_NEXT);
            if (dataFile.file_status[0] != (byte) '0') {
                break;
            }
            copyCheck(sortFile, dataFile);
            int ret = sortSubmit(sortFile, sortFile.record.getDataStorage());
            if (ret != 0) {
                break;
            }
        }
        dataFile.close(CobolFile.COB_CLOSE_NORMAL, null);
    }

    // libcob/fileio.cのcob_file_sort_givingの実装
    /**
     * 整列した全レコードを{@code GIVING}指定の各ファイルに書き出す。<br>
     * 出力ファイルは開いてから書き込み、最後に閉じる。全件を書き出すと整列ファイルのファイル状態を{@code 10}にする。
     *
     * @param sortFile 整列ファイル
     * @param varcnt 出力ファイルの個数
     * @param fbase {@code GIVING}に指定した出力ファイル
     * @throws CobolStopRunException 出力ファイルへの書き込みでランタイムを停止する場合
     */
    public static void sortGiving(CobolFile sortFile, int varcnt, CobolFile... fbase)
            throws CobolStopRunException {
        State st = state.get();
        if (SORT_STD_LIB) {
            for (int i = 0; i < varcnt; i++) {
                fbase[i].open(CobolFile.COB_OPEN_OUTPUT, 0, null);
            }

            int cntRec = 0;
            memorySort(sortFile);
            for (CobolDataStorage d : st.dataList) {
                for (int i = 0; i < varcnt; i++) {
                    int opt;
                    if (fbase[i].special != 0
                            || fbase[i].organization == CobolFile.COB_ORG_LINE_SEQUENTIAL) {
                        opt = CobolFile.COB_WRITE_BEFORE | CobolFile.COB_WRITE_LINES | 1;
                    } else {
                        opt = 0;
                    }
                    sortFile.record.getDataStorage().memcpy(d, sortFile.record.getSize());
                    copyCheck(fbase[i], sortFile);
                    fbase[i].write(fbase[i].record, opt, null);
                }
                cntRec++;
            }
            sortFile.file_status[0] = '1';
            sortFile.file_status[1] = '0';

            for (int i = 0; i < varcnt; i++) {
                fbase[i].close(CobolFile.COB_CLOSE_NORMAL, null);
            }
            CobolUtil.verboseOutput(String.format("END OF SORT/MERGE, RECORD=%d.", cntRec));

        } else {

            for (int i = 0; i < varcnt; i++) {
                fbase[i].open(CobolFile.COB_OPEN_OUTPUT, 0, null);
            }
            int cntRec = 0;
            for (; ; ) {
                int ret = sortRetrieve(sortFile, sortFile.record.getDataStorage());
                if (ret != 0) {
                    if (ret == COBSORTEND) {
                        sortFile.file_status[0] = '1';
                        sortFile.file_status[1] = '0';
                    } else {
                        CobolSort hp = sortFile.filex;
                        hp.getSortReturn().set(16);
                        sortFile.file_status[0] = '3';
                        sortFile.file_status[1] = '0';
                    }
                    break;
                }
                for (int i = 0; i < varcnt; i++) {
                    int opt;
                    if (fbase[i].special != 0
                            || fbase[i].organization == CobolFile.COB_ORG_LINE_SEQUENTIAL) {
                        opt = CobolFile.COB_WRITE_BEFORE | CobolFile.COB_WRITE_LINES | 1;
                    } else {
                        opt = 0;
                    }
                    copyCheck(fbase[i], sortFile);
                    fbase[i].write(fbase[i].record, opt, null);
                }
                cntRec++;
            }
            for (int i = 0; i < varcnt; i++) {
                fbase[i].close(CobolFile.COB_CLOSE_NORMAL, null);
            }
            CobolUtil.verboseOutput(String.format("END OF SORT/MERGE, RECORD=%d.", cntRec));
        }
    }

    // libcob/fileio.cのcob_file_sort_closeの実装
    /**
     * 整列ファイルの整列・併合を終了し、一時ファイルを閉じて作業状態を破棄する。<br>
     * {@code SORT}文・{@code MERGE}文の終了時に呼び出される。
     *
     * @param f 整列ファイル
     */
    public static void sortClose(CobolFile f) {
        AbstractCobolField fnstatus = null;
        CobolSort hp = f.filex;

        if (hp != null) {
            fnstatus = hp.getFnstatus();
            cob_free_list(hp.getEmpty());
            for (int i = 0; i < 4; ++i) {
                cob_free_list(hp.getQueue()[i].getFirst());
                if (hp.getFile()[i].getFp() != null) {
                    hp.getFile()[i].getFp().close();
                }
            }
        }
        f.filex = null;
        f.saveStatus(CobolFile.COB_STATUS_00_SUCCESS, fnstatus);
    }

    // libcob/fileio.cのcob_file_releaseの実装
    /**
     * {@code RELEASE}文を実行する。整列ファイルのレコード領域の内容を整列対象として投入する。<br>
     * 失敗した場合は{@code SORT-RETURN}を16にし、ファイル状態を{@code 30}にする。
     *
     * @param f 整列ファイル
     */
    public static void performRelease(CobolFile f) {
        AbstractCobolField fnstatus = null;
        CobolSort hp = f.filex;

        if (hp != null) {
            fnstatus = hp.getFnstatus();
        }
        int ret = CobolFileSort.sortSubmit(f, f.record.getDataStorage());
        switch (ret) {
            case 0:
                f.saveStatus(CobolFile.COB_STATUS_00_SUCCESS, fnstatus);
                return;
            default:
                if (hp != null) {
                    hp.getSortReturn().set(16);
                }
                f.saveStatus(CobolFile.COB_STATUS_30_PERMANENT_ERROR, fnstatus);
                return;
        }
    }

    // libcob/fileio.cのcob_file_returnの実装
    /**
     * {@code RETURN}文を実行する。整列済みのレコードを1件取り出して整列ファイルのレコード領域に格納する。<br>
     * レコードが残っていなければファイル状態を{@code 10}にする。それ以外で失敗した場合は{@code SORT-RETURN}を16にし、ファイル状態を{@code 30}にする。
     *
     * @param f 整列ファイル
     */
    public static void performReturn(CobolFile f) {
        AbstractCobolField fnstatus = null;
        CobolSort hp = f.filex;
        if (hp != null) {
            fnstatus = hp.getFnstatus();
        }

        int ret = CobolFileSort.sortRetrieve(f, f.record.getDataStorage());
        switch (ret) {
            case 0:
                f.saveStatus(CobolFile.COB_STATUS_00_SUCCESS, fnstatus);
                return;
            case CobolFileSort.COBSORTEND:
                f.saveStatus(CobolFile.COB_STATUS_10_END_OF_FILE, fnstatus);
                return;
            default:
                if (hp != null) {
                    hp.getSortReturn().set(16);
                }
                f.saveStatus(CobolFile.COB_STATUS_30_PERMANENT_ERROR, fnstatus);
                return;
        }
    }

    /* Table sort */

    /**
     * 表の整列を始めるために整列キーの登録先を初期化する。<br>
     * 照合順序の引数は使わず、現在のモジュールのプログラムの照合順序を使う。
     *
     * @param nkeys 整列キーの個数
     * @param collatingSequence 使用しない
     */
    public static void sortTableInit(int nkeys, int collatingSequence) {
        sortTableInit(nkeys, null);
    }

    /**
     * 表の整列を始めるために整列キーの登録先と照合順序を初期化する。<br>
     * 整列ファイルではなく表を対象とする{@code SORT}文で呼び出され、続けて{@link #sortTableInitKey}でキーを登録し、{@link #sortTable}で整列する。
     *
     * @param nkeys 整列キーの個数
     * @param collatingSequence 照合順序の変換表。nullなら現在のモジュールのプログラムの照合順序を使う
     */
    public static void sortTableInit(int nkeys, CobolDataStorage collatingSequence) {
        State st = state.get();
        st.sortNKeys = 0;
        if (st.sortKeys == null || st.sortKeys.length < nkeys) {
            st.sortKeys = new CobolFileKey[nkeys];
        }
        if (collatingSequence != null) {
            st.sortCollate = collatingSequence;
        } else {
            st.sortCollate = CobolModule.getCurrentModule().collating_sequence;
        }
    }

    /**
     * 表の整列キーを1つ追加する。キーは追加した順に優先される。
     *
     * @param flag キーの順序（{@link #COB_ASCENDING}または{@link #COB_DESCENDING}）
     * @param field キーのデータ項目。長さと属性だけを使う
     * @param offset 表の要素の先頭からキーまでのオフセット
     */
    public static void sortTableInitKey(int flag, AbstractCobolField field, int offset) {
        State st = state.get();
        if (st.sortKeys[st.sortNKeys] == null) {
            st.sortKeys[st.sortNKeys] = new CobolFileKey();
        }
        st.sortKeys[st.sortNKeys].setFlag(flag);
        st.sortKeys[st.sortNKeys].setField(
                CobolFieldFactory.makeCobolField(
                        field.getSize(), (CobolDataStorage) null, field.getAttribute()));
        st.sortKeys[st.sortNKeys].setOffset(offset);
        st.sortNKeys++;
    }

    /**
     * 登録した整列キーで表の要素を並べ替える。
     *
     * @param f 表の要素（先頭の要素を指すデータ項目）
     * @param n 整列する要素の個数
     */
    public static void sortTable(AbstractCobolField f, int n) {
        State st = state.get();
        int recordSize = f.getSize();
        if (st.sortBuffer == null || st.sortBuffer.length < n) {
            st.sortBuffer = new int[n];
        }
        for (int i = 0; i < n; ++i) {
            st.sortBuffer[i] = i;
        }
        CobolDataStorage baseStorage = f.getDataStorage();
        int baseStorageBaseIndex = baseStorage.getIndex();
        indexQuickSort(f.getDataStorage(), 0, n, recordSize);

        int copyBufferSize = n * f.getSize();
        if (st.copyBuffer == null || st.copyBufferSizeMax < copyBufferSize) {
            st.copyBuffer = new CobolDataStorage(copyBufferSize);
            st.copyBufferSizeMax = copyBufferSize;
        }

        for (int i = 0; i < n; ++i, st.copyBuffer.addIndex(recordSize)) {
            st.tmpRecord.setDataRefAndIndex(
                    baseStorage, baseStorageBaseIndex + recordSize * st.sortBuffer[i]);
            st.copyBuffer.memcpy(st.tmpRecord, recordSize);
        }
        st.copyBuffer.setIndex(0);
        baseStorage.memcpy(st.copyBuffer, copyBufferSize);
    }

    private static void indexQuickSort(
            CobolDataStorage base, int mostLeft, int mostRight, int recordSize) {
        State st = state.get();

        if (mostRight - mostLeft <= 1) {
            return;
        }

        int pivot = (mostRight + mostLeft) / 2;
        int left = mostLeft, right = mostRight - 1;

        while (true) {
            st.pivotStorage.setDataRefAndIndex(
                    base, base.getIndex() + st.sortBuffer[pivot] * recordSize);
            boolean elementBiggerThanPivot = false;
            for (; left < pivot; ++left) {
                st.leftStorage.setDataRefAndIndex(
                        base, base.getIndex() + st.sortBuffer[left] * recordSize);
                if (compareStorageForSort(st.leftStorage, st.pivotStorage) > 0) {
                    elementBiggerThanPivot = true;
                    break;
                }
            }
            boolean elementSmallerThanPivot = false;
            for (; right > pivot; --right) {
                st.rightStorage.setDataRefAndIndex(
                        base, base.getIndex() + st.sortBuffer[right] * recordSize);
                if (compareStorageForSort(st.pivotStorage, st.rightStorage) > 0) {
                    elementSmallerThanPivot = true;
                    break;
                }
            }
            if (elementBiggerThanPivot && elementSmallerThanPivot) {
                swap2Indecies(left, right);
                ++left;
                --right;
            } else if (elementBiggerThanPivot && !elementSmallerThanPivot) {
                if (left + 1 == pivot) {
                    swap2Indecies(left, pivot);
                } else {
                    rotate3Indecies(pivot, pivot - 1, left);
                }
                --pivot;
            } else if (!elementBiggerThanPivot && elementSmallerThanPivot) {
                if (right - 1 == pivot) {
                    swap2Indecies(pivot, right);
                } else {
                    rotate3Indecies(pivot, pivot + 1, right);
                }
                ++pivot;
            } else {
                break;
            }
        }
        indexQuickSort(base, mostLeft, pivot, recordSize);
        indexQuickSort(base, pivot + 1, mostRight, recordSize);
    }

    private static int compareStorageForSort(CobolDataStorage s1, CobolDataStorage s2) {
        State st = state.get();
        for (int i = 0; i < st.sortNKeys; ++i) {

            st.cmpStorage1.setDataRefAndIndex(s1, s1.getIndex() + st.sortKeys[i].getOffset());
            st.cmpStorage2.setDataRefAndIndex(s2, s2.getIndex() + st.sortKeys[i].getOffset());

            int cmp;
            CobolFieldAttribute attr = st.sortKeys[i].getField().getAttribute();
            int keySize = st.sortKeys[i].getField().getSize();
            if (attr.isTypeNumeric()) {
                st.cmpField1.setSize(keySize);
                st.cmpField2.setSize(keySize);

                st.cmpField1.setAttribute(attr);
                st.cmpField2.setAttribute(attr);

                cmp = st.cmpField1.numericCompareTo(st.cmpField2);
            } else if (attr.isTypeNational()) {
                cmp =
                        CobolUtil.nationalCmps(
                                st.cmpStorage1, st.cmpStorage2, keySize, st.sortCollate);
            } else {
                cmp = CobolUtil.alnumCmps(st.cmpStorage1, st.cmpStorage2, keySize, st.sortCollate);
            }
            if (cmp != 0) {
                return (st.sortKeys[i].getFlag() == COB_ASCENDING) ? cmp : -cmp;
            }
        }
        return 0;
    }

    private static void swap2Indecies(int a, int b) {
        State st = state.get();
        int tmp = st.sortBuffer[a];
        st.sortBuffer[a] = st.sortBuffer[b];
        st.sortBuffer[b] = tmp;
    }

    private static void rotate3Indecies(int a, int b, int c) {
        State st = state.get();
        int tmp = st.sortBuffer[c];
        st.sortBuffer[c] = st.sortBuffer[b];
        st.sortBuffer[b] = st.sortBuffer[a];
        st.sortBuffer[a] = tmp;
    }
}
