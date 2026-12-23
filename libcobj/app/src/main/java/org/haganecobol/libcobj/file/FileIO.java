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
import java.io.InputStream;
import java.io.PrintStream;
import java.io.RandomAccessFile;
import java.nio.ByteBuffer;
import java.nio.channels.FileChannel;
import java.nio.channels.NonReadableChannelException;
import java.nio.channels.NonWritableChannelException;
import org.haganecobol.libcobj.data.CobolDataStorage;

/**
 * ファイルの読み書きを行うクラス。<br>
 * {@link FileChannel}を介してファイルを読み書きする。読み込みと書き込みのそれぞれでバッファを使うこともできる。
 */
class FileIO {

    private FileChannel fc;
    private boolean useStdOut = true;
    private boolean useStdIn = true;
    private boolean atEnd = false;

    private int readBufferSize = 0;
    private int readBufferIndex = 0;
    private int readBufferEndIndex = 0;
    private byte[] readBuffer;
    private IOException readException = null;

    private int writeBufferSize = 0;
    private int writeBufferEndIndex = 0;
    private byte[] writeBuffer;

    /** 標準入出力を使う状態でインスタンスを作成する。 */
    FileIO() {
        this.useStdOut = true;
        this.useStdIn = true;
    }

    /**
     * 直前の{@link #read(byte[], int)}がファイル終端に達したかを返す。
     *
     * @return ファイル終端に達した場合はtrue
     */
    boolean isAtEnd() {
        return this.atEnd;
    }

    /**
     * 読み書きに使うファイルチャネルを設定する。<br>
     * 標準入出力は使わない状態になり、ファイル終端の状態と読み込みバッファは初期化する。
     *
     * @param fc 読み書きに使うファイルチャネル
     */
    void setChannel(FileChannel fc) {
        this.fc = fc;
        this.useStdOut = false;
        this.useStdIn = false;
        this.atEnd = false;
        // 開き直した場合に前回の読み込みバッファの状態が残らないようにする
        this.destroyReadBuffer();
    }

    /**
     * 読み書きに使うファイルを設定する。<br>
     * 指定したファイルのチャネルを使い、標準入出力は使わない状態になる。ファイル終端の状態と読み込みバッファは初期化する。
     *
     * @param ra 読み書きに使うファイル
     */
    void setRandomAccessFile(RandomAccessFile ra) {
        this.useStdOut = false;
        this.useStdIn = false;
        this.fc = ra.getChannel();
        this.atEnd = false;
        // 開き直した場合に前回の読み込みバッファの状態が残らないようにする
        this.destroyReadBuffer();
    }

    /**
     * 標準出力を使う状態にする。
     *
     * @param out 出力先のストリーム(未使用)
     */
    void setOut(PrintStream out) {
        this.useStdOut = true;
    }

    /**
     * 標準入力を使う状態にする。
     *
     * @param in 入力元のストリーム(未使用)
     */
    void setIn(InputStream in) {
        this.useStdIn = true;
    }

    /**
     * 書き込みバッファを有効にする。<br>
     * 以降のwrite/putcは、書き込むデータをバッファに溜め、バッファに収まらなくなったときやflush/closeのときにまとめてファイルに書き込む。
     *
     * @param bufferSize 書き込みバッファのバイト数。0以下の場合はバッファを有効にしない
     */
    void prepareWriteBuffer(int bufferSize) {
        if (bufferSize > 0) {
            this.writeBufferSize = bufferSize;
            this.writeBufferEndIndex = 0;
            if (this.writeBuffer == null || this.writeBuffer.length < bufferSize) {
                this.writeBuffer = new byte[bufferSize];
            }
        }
    }

    private void destroyWriteBuffer() {
        this.writeBufferSize = 0;
        this.writeBufferEndIndex = 0;
    }

    /**
     * 読み込みバッファを有効にする。<br>
     * 以降のread/getcは、ファイルからbufferSizeバイトずつまとめて読み込んだ内容を返す。
     *
     * @param bufferSize 読み込みバッファのバイト数。0以下の場合はバッファを有効にしない
     */
    void prepareReadBuffer(int bufferSize) {
        if (bufferSize > 0) {
            this.readBufferSize = bufferSize;
            this.readBufferIndex = 0;
            this.readBufferEndIndex = 0;
            this.readException = null;
            if (this.readBuffer == null || this.readBuffer.length < bufferSize) {
                this.readBuffer = new byte[bufferSize];
            }
        }
    }

    private void destroyReadBuffer() {
        this.readBufferSize = 0;
        this.readBufferIndex = 0;
        this.readBufferEndIndex = 0;
        this.readException = null;
        // 大きなバッファを確保したまま常駐させない
        this.readBuffer = null;
    }

    /** 読み込みバッファ内の未読バイト数を返す。 */
    private int unreadBufferedBytes() {
        return this.readBufferEndIndex - this.readBufferIndex;
    }

    /**
     * 読み込みバッファに未読データがあることを保証する。<br>
     * 未読データが残っていない場合はファイルからまとめて読み込む。
     *
     * @return 読み込みバッファ内の未読バイト数。ファイル終端またはエラーの場合は0
     */
    private int fillReadBuffer() {
        int remaining = this.unreadBufferedBytes();
        if (remaining > 0) {
            return remaining;
        }
        this.readBufferIndex = 0;
        this.readBufferEndIndex = 0;
        try {
            ByteBuffer bb = ByteBuffer.wrap(this.readBuffer, 0, this.readBufferSize);
            int readBytes = this.fc.read(bb);
            if (readBytes <= 0) {
                return 0;
            }
            this.readBufferEndIndex = readBytes;
            return readBytes;
        } catch (IOException e) {
            this.readException = e;
            return 0;
        } catch (NonReadableChannelException e) {
            this.readException = new IOException(e);
            return 0;
        }
    }

    /**
     * 読み込みバッファ経由で最大sizeバイトを読み込む。<br>
     * bytesとstorageはどちらか一方のみを指定する。
     *
     * @param bytes 読み込み先のバイト配列(未使用の場合はnull)
     * @param storage 読み込み先のデータストレージ(未使用の場合はnull)
     * @param size 読み込むバイト数
     * @return 実際に読み込んだバイト数
     */
    private int readWithBuffer(byte[] bytes, CobolDataStorage storage, int size) {
        this.readException = null;
        int readSize = 0;
        while (readSize < size) {
            int remaining = this.fillReadBuffer();
            if (remaining <= 0) {
                break;
            }
            int n = Math.min(remaining, size - readSize);
            if (bytes != null) {
                System.arraycopy(this.readBuffer, this.readBufferIndex, bytes, readSize, n);
            } else {
                System.arraycopy(
                        this.readBuffer,
                        this.readBufferIndex,
                        storage.getRefOfData(),
                        storage.getIndex() + readSize,
                        n);
            }
            this.readBufferIndex += n;
            readSize += n;
        }
        return readSize;
    }

    /**
     * ファイルから最大sizeバイトをバイト配列に読み込む。
     *
     * @param bytes 読み込み先のバイト配列
     * @param size 読み込むバイト数
     * @return 読み込めた場合は1。ファイル終端に達した場合、読み込みエラーの場合、標準入力を使っている場合は0
     */
    int read(byte[] bytes, int size) {
        if (useStdIn) {
            // 標準入力を使う
            System.err.println("read stdin not implmented");
            return 0;
        } else if (this.readBufferSize > 0) {
            int readSize = this.readWithBuffer(bytes, null, size);
            if (this.readException != null) {
                // バッファ無効時と同様に、読み込みエラーはファイル終端と区別する
                return 0;
            }
            if (readSize <= 0) {
                this.atEnd = true;
                return 0;
            }
            this.atEnd = false;
        } else {
            int readSize;
            ByteBuffer data = ByteBuffer.wrap(bytes, 0, size);
            try {
                readSize = this.fc.read(data);
            } catch (IOException | NonReadableChannelException e) {
                return 0;
            }

            this.atEnd = readSize == -1;
            if (readSize == -1) {
                return 0;
            }
        }
        return 1;
    }

    /**
     * ファイルから最大sizeバイトをデータストレージに読み込む。
     *
     * @param storage 読み込み先のデータストレージ
     * @param size 読み込むバイト数
     * @return 実際に読み込んだバイト数。標準入力を使っている場合は0
     * @throws IOException ファイルチャネルが設定されていない場合、または読み込みエラーが発生した場合
     */
    int read(CobolDataStorage storage, int size) throws IOException {
        if (useStdIn) {
            return 0;
        } else {
            if (this.fc == null) {
                throw new IOException();
            }
            if (this.readBufferSize > 0) {
                int readSize = this.readWithBuffer(null, storage, size);
                if (this.readException != null) {
                    throw this.readException;
                }
                return readSize;
            }
            int i = 0;
            try {
                for (i = 0; i < size; ++i) {
                    byte[] b = new byte[1];
                    ByteBuffer bb = ByteBuffer.wrap(b);
                    if (this.fc.read(bb) != 1) {
                        return i;
                    }
                    storage.setByte(i, b[0]);
                }
            } catch (IOException | NonReadableChannelException e) {
                throw e;
            }
            return size;
        }
    }

    private boolean writeByteBuffer(ByteBuffer bb) {
        try {
            this.fc.write(bb);
        } catch (IOException | NonWritableChannelException e) {
            return false;
        }
        return true;
    }

    private boolean outputWriteBuffer() {
        if (writeBufferEndIndex > 0 && writeBufferSize > 0) {
            ByteBuffer bb = ByteBuffer.wrap(writeBuffer, 0, writeBufferEndIndex);
            if (!writeByteBuffer(bb)) {
                return false;
            }
            writeBufferEndIndex = 0;
        }
        return true;
    }

    /**
     * バイト配列の先頭sizeバイトをファイルに書き込む。<br>
     * 書き込みバッファが有効な場合は、バッファに収まる限りバッファに溜める。
     *
     * @param bytes 書き込むデータのバイト配列
     * @param size 書き込むバイト数
     * @return 成功した場合はtrue。ファイルチャネルが設定されていない場合や書き込みエラーの場合はfalse
     */
    boolean write(byte[] bytes, int size) {
        if (this.fc == null) {
            return false;
        }
        if (writeBufferSize > 0 && size <= writeBufferSize - writeBufferEndIndex) {
            System.arraycopy(bytes, 0, writeBuffer, writeBufferEndIndex, size);
            writeBufferEndIndex += size;
            return true;
        }
        if (!outputWriteBuffer()) {
            return false;
        }
        if (writeBufferSize > 0 && size <= writeBufferSize - writeBufferEndIndex) {
            System.arraycopy(bytes, 0, writeBuffer, writeBufferEndIndex, size);
            writeBufferEndIndex += size;
            return true;
        }
        ByteBuffer bb = ByteBuffer.wrap(bytes, 0, size);
        return writeByteBuffer(bb);
    }

    /**
     * データストレージの先頭sizeバイトをファイルに書き込む。<br>
     * 書き込みバッファが有効な場合は、バッファに収まる限りバッファに溜める。
     *
     * @param storage 書き込むデータのデータストレージ
     * @param size 書き込むバイト数
     * @return 成功した場合はtrue。ファイルチャネルが設定されていない場合や書き込みエラーの場合はfalse
     */
    boolean write(CobolDataStorage storage, int size) {
        if (this.fc == null) {
            return false;
        }
        if (writeBufferSize > 0 && size <= writeBufferSize - writeBufferEndIndex) {
            for (int i = 0; i < size; ++i) {
                writeBuffer[writeBufferEndIndex + i] = storage.getByte(i);
            }
            writeBufferEndIndex += size;
            return true;
        }
        if (!outputWriteBuffer()) {
            return false;
        }
        if (writeBufferSize > 0 && size <= writeBufferSize - writeBufferEndIndex) {
            for (int i = 0; i < size; ++i) {
                writeBuffer[writeBufferEndIndex + i] = storage.getByte(i);
            }
            writeBufferEndIndex += size;
            return true;
        }
        ByteBuffer bb = storage.getByteBuffer(size);
        return writeByteBuffer(bb);
    }

    /**
     * ファイルに1バイトを書き込む。<br>
     * 書き込みバッファが有効な場合は、バッファに収まる限りバッファに溜める。
     *
     * @param val 書き込むバイト
     * @return 成功した場合は書き込んだバイト（値が0xFFのバイトでは-1となり、書き込みエラーと区別できない）。ファイルチャネルが設定されていない場合は0、書き込みエラーの場合は-1
     */
    byte putc(byte val) {
        if (this.fc == null) {
            return 0;
        }
        if (writeBufferSize > 0 && 1 <= writeBufferSize - writeBufferEndIndex) {
            writeBuffer[writeBufferEndIndex++] = val;
            return val;
        }
        if (!outputWriteBuffer()) {
            return -1;
        }
        if (writeBufferSize > 0 && 1 <= writeBufferSize - writeBufferEndIndex) {
            writeBuffer[writeBufferEndIndex++] = val;
            return val;
        }
        byte[] arr = {val};
        if (writeByteBuffer(ByteBuffer.wrap(arr))) {
            return val;
        } else {
            return -1;
        }
    }

    /**
     * ファイルから1バイトを読み込む。
     *
     * @return 読み込んだバイトの符号付きの値（-128〜127）。ファイル終端または読み込みエラーの場合は-1（値が0xFFのバイトと区別できない）、ファイルチャネルが設定されていない場合は0
     */
    int getc() {
        if (this.fc == null) {
            return 0;
        }
        if (this.readBufferSize > 0) {
            // getcは戻り値でファイル終端と読み込みエラーを区別できないため、
            // バッファ無効時と同様にどちらも-1を返す(readExceptionは次のreadに持ち越さない)
            this.readException = null;
            if (this.fillReadBuffer() <= 0) {
                return -1;
            }
            return this.readBuffer[this.readBufferIndex++];
        } else {
            try {
                byte[] b = new byte[1];
                ByteBuffer bb = ByteBuffer.wrap(b);
                if (this.fc.read(bb) == 1) {
                    return b[0];
                } else {
                    return -1;
                }
            } catch (IOException | NonReadableChannelException e) {
                return -1;
            }
        }
    }

    /**
     * 書き込みバッファの内容を出力し、読み書きのバッファを破棄してから、ファイルチャネルを閉じる。<br>
     * 標準入出力を使っている場合は何もしない。
     */
    void close() {
        if (!useStdOut && !useStdIn && this.fc != null) {
            try {
                outputWriteBuffer();
                destroyWriteBuffer();
                destroyReadBuffer();
                this.fc.close();
            } catch (IOException ignored) {
                // 失敗は呼び出し元に報告しない
            }
        }
    }

    /**
     * 書き込みバッファを出力し、ファイルのチャネルを閉じずにこのインスタンスから切り離して返す。<br>
     * チャネルを閉じるとOSのファイルロックが失われる場合があるため、閉じる判断は
     * {@link JvmFileLockRegistry}に委ねる。標準入出力を使っている場合はnullを返す。
     *
     * @return 切り離したチャネル。チャネルがない場合はnull
     */
    FileChannel detachChannel() {
        if (useStdOut || useStdIn || this.fc == null) {
            return null;
        }
        // close()と同じく、書き込みの失敗はここでは報告しない
        outputWriteBuffer();
        destroyWriteBuffer();
        destroyReadBuffer();
        FileChannel channel = this.fc;
        this.fc = null;
        return channel;
    }

    /**
     * 書き込みバッファの内容を出力し、ファイルへの変更を記憶装置に書き込む。<br>
     * 標準出力を使っている場合は何もしない。
     */
    void flush() {
        if (!useStdOut) {
            try {
                outputWriteBuffer();
                this.fc.force(false);
            } catch (IOException ignored) {
                // 失敗は呼び出し元に報告しない
            }
        }
    }

    /** {@link #seek(long, int)}の基準位置：ファイルの先頭（Cの{@code SEEK_SET}）。 */
    static final int SEEK_SET = 0;

    /** {@link #seek(long, int)}の基準位置：現在の位置（Cの{@code SEEK_CUR}）。 */
    static final int SEEK_CUR = 1;

    /**
     * ファイルの読み書きの位置を変更する。<br>
     * 標準入出力を使っている場合は何もしない。
     *
     * <p>現状このメソッドの呼び出し元はREWRITE(OPEN I-O)だけであり、読み込みバッファはOPEN INPUTのときしか<br>
     * 有効にならないため、読み込みバッファを考慮していない。将来OPEN I-Oでも読み込みバッファを使うようにする<br>
     * 場合は、SEEK_CURの基準となるファイルチャネルの位置がバッファ内の未読データの分だけ論理的な現在位置より<br>
     * 先に進んでいることと、位置の変更後はバッファ内の未読データが無効になることに注意が必要。
     *
     * @param offset 基準位置からのバイト数
     * @param origin 基準位置（{@link #SEEK_SET}または{@link #SEEK_CUR}）
     * @return 成功した場合、および標準入出力を使っている場合はtrue。基準位置が不正な場合やエラーの場合はfalse
     */
    boolean seek(long offset, int origin) {
        if (!useStdOut && !useStdIn) {
            try {
                switch (origin) {
                    case SEEK_SET:
                        this.fc.position(offset);
                        break;
                    case SEEK_CUR:
                        this.fc.position(this.fc.position() + offset);
                        break;
                    default:
                        return false;
                }
            } catch (IOException e) {
                return false;
            }
        }
        return true;
    }

    /**
     * 何もしない。<br>
     * 順編成ファイルのREADとWRITEの前に呼び出されるが、現在は空の実装である。
     */
    void seekInit() {}

    /**
     * ファイルの読み書きの位置を先頭に戻す。<br>
     * 標準入出力を使っている場合は何もしない。
     *
     * <p>現状このメソッドの呼び出し元はCobolFileSortの作業ファイルだけであり、そこでは読み込みバッファを<br>
     * 有効にしないため、読み込みバッファを考慮していない。将来これらのファイルでも読み込みバッファを使う<br>
     * ようにする場合は、位置の変更後はバッファ内の未読データが無効になることに注意が必要。
     */
    void rewind() {
        if (!useStdOut && !useStdIn) {
            try {
                this.fc.position(0L);
            } catch (IOException ignored) {
                // 失敗は呼び出し元に報告しない
            }
        }
    }
}
