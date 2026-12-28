/*
 * Copyright (C) 2026 TOKYO SYSTEM HOUSE Co., Ltd.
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

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.PrintStream;
import java.nio.charset.Charset;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.concurrent.Callable;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;
import org.haganecobol.libcobj.common.CobolModule;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.data.CobolFieldAttribute;
import org.haganecobol.libcobj.data.CobolFieldFactory;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.io.TempDir;

/** Builds files the way the generated code does and restores the global state after each test. */
class FileStatementTestBase {
    static final Charset SJIS = Charset.forName("Shift_JIS");

    /** The option of WRITE without ADVANCING for LINE SEQUENTIAL files. */
    static final int WRITE_LINE = CobolFile.COB_WRITE_BEFORE | CobolFile.COB_WRITE_LINES | 1;

    @TempDir Path tempDir;

    /** FILE STATUS of the files built by {@link FileSpec}. */
    AbstractCobolField status;

    CobolModule module;

    private int savedReadBuffer;
    private int savedWriteBuffer;
    private String savedFilePath;
    private String savedLsNulls;
    private String savedLsFixed;
    private int savedSync;
    private int savedVarseqFormat;

    @BeforeEach
    void saveFileSettings() {
        savedReadBuffer = CobolUtil.fileSeqReadBufferSize;
        savedWriteBuffer = CobolUtil.fileSeqWriteBufferSize;
        savedFilePath = CobolFile.cob_file_path;
        savedLsNulls = CobolFile.cob_ls_nulls;
        savedLsFixed = CobolFile.cob_ls_fixed;
        savedSync = CobolFile.cob_do_sync;
        savedVarseqFormat = CobolFile.cob_varseq_format;
        CobolFile.resetThreadState();
        CobolFile.cob_file_path = null;
        CobolFile.cob_ls_nulls = null;
        CobolFile.cob_ls_fixed = null;
        CobolFile.cob_do_sync = 0;
        CobolFile.cob_varseq_format = CobolFile.VARSEQ_FORMAT_BE32;
        module = newModule(0);
        CobolModule.push(module);
        status = alnum("  ");
    }

    @AfterEach
    void restoreFileSettings() {
        CobolUtil.fileSeqReadBufferSize = savedReadBuffer;
        CobolUtil.fileSeqWriteBufferSize = savedWriteBuffer;
        CobolFile.cob_file_path = savedFilePath;
        CobolFile.cob_ls_nulls = savedLsNulls;
        CobolFile.cob_ls_fixed = savedLsFixed;
        CobolFile.cob_do_sync = savedSync;
        CobolFile.cob_varseq_format = savedVarseqFormat;
        CobolModule.pop();
        CobolFileSort.resetThreadState();
        CobolFile.resetThreadState();
        CobolUtil.resetThreadState();
        CobolRuntimeException.resetThreadState();
    }

    static CobolModule newModule(int filenameMapping) {
        return new CobolModule(
                null, null, null, null, 0, '.', '\\', ',', filenameMapping, 1, 1, 0, "prog");
    }

    static AbstractCobolField alnum(String value) {
        return CobolFieldFactory.makeCobolField(value);
    }

    /** PIC X(size) filled with spaces. */
    static AbstractCobolField record(int size) {
        CobolDataStorage storage = new CobolDataStorage(size);
        storage.memset((byte) ' ', size);
        return part(storage, 0, size);
    }

    /** PIC X(size) at the offset in the storage. */
    static AbstractCobolField part(CobolDataStorage storage, int offset, int size) {
        CobolDataStorage data = storage.copy();
        data.addIndex(offset);
        return CobolFieldFactory.makeCobolField(
                size,
                data,
                new CobolFieldAttribute(CobolFieldAttribute.COB_TYPE_ALPHANUMERIC, 0, 0, 0, null));
    }

    /** PIC S9(digits). */
    static AbstractCobolField num(int digits, int value) {
        AbstractCobolField field =
                CobolFieldFactory.makeCobolField(
                        digits,
                        new CobolDataStorage(digits),
                        new CobolFieldAttribute(
                                CobolFieldAttribute.COB_TYPE_NUMERIC_DISPLAY,
                                digits,
                                0,
                                CobolFieldAttribute.COB_FLAG_HAVE_SIGN,
                                null));
        field.setInt(value);
        return field;
    }

    static void set(AbstractCobolField field, String value) {
        CobolDataStorage data = field.getDataStorage();
        byte[] bytes = value.getBytes(SJIS);
        for (int i = 0; i < field.getSize(); i++) {
            data.setByte(i, i < bytes.length ? bytes[i] : (byte) ' ');
        }
    }

    static String get(AbstractCobolField field) {
        return new String(field.getDataStorage().getByteArray(0, field.getSize()), SJIS);
    }

    String path(String name) {
        return tempDir.resolve(name).toString();
    }

    void put(String name, String content) throws IOException {
        Files.write(tempDir.resolve(name), content.getBytes(SJIS));
    }

    /** The content of the file, one char per byte. */
    String content(String name) throws IOException {
        return new String(Files.readAllBytes(tempDir.resolve(name)), StandardCharsets.ISO_8859_1);
    }

    /** Checks both the FILE STATUS item and the status kept by the file. */
    void assertStatus(String expected, CobolFile file) {
        assertEquals(expected, get(status), "FILE STATUS");
        assertArrayEquals(
                expected.getBytes(StandardCharsets.US_ASCII), file.getFileStatus(), "file_status");
    }

    void open(CobolFile file, int mode) {
        file.open(mode, 0, status);
        assertStatus("00", file);
    }

    void close(CobolFile file) {
        file.close(CobolFile.COB_CLOSE_NORMAL, status);
        assertStatus("00", file);
    }

    /** Executes WRITE of the value and returns the FILE STATUS. */
    String write(CobolFile file, String value, int opt) throws Exception {
        set(file.record, value);
        file.write(file.record, opt, status);
        return get(status);
    }

    /** Executes READ NEXT and returns the FILE STATUS. */
    String readNext(CobolFile file) {
        file.read(null, status, CobolFile.COB_READ_NEXT);
        return get(status);
    }

    /** Runs the task in another run unit (thread). */
    static <T> T inOtherRunUnit(Callable<T> task) throws Exception {
        ExecutorService executor = Executors.newSingleThreadExecutor();
        try {
            return executor.submit(
                            () -> {
                                CobolModule.push(newModule(0));
                                return task.call();
                            })
                    .get(30, TimeUnit.SECONDS);
        } finally {
            executor.shutdownNow();
        }
    }

    /** Opens the file in another run unit, closes it if opened, and returns the FILE STATUS. */
    static String openInOtherRunUnit(FileSpec spec, int mode, int sharing) throws Exception {
        return inOtherRunUnit(
                () -> {
                    AbstractCobolField result = alnum("  ");
                    CobolFile file = spec.build();
                    file.open(mode, sharing, result);
                    String value = get(result);
                    file.close(CobolFile.COB_CLOSE_NORMAL, null);
                    return value;
                });
    }

    /** Runs the action and returns what it wrote to System.err. */
    static String captureErr(Runnable action) {
        PrintStream original = System.err;
        ByteArrayOutputStream buffer = new ByteArrayOutputStream();
        System.setErr(new PrintStream(buffer, true));
        try {
            action.run();
        } finally {
            System.err.flush();
            System.setErr(original);
        }
        return new String(buffer.toByteArray(), SJIS);
    }

    /** The clauses of SELECT and FD. */
    static class FileSpec {
        final int organization;
        final AbstractCobolField assign;
        AbstractCobolField record = record(4);
        AbstractCobolField recordSize;
        int recordMin = 4;
        int recordMax = 4;
        CobolFileKey[] keys;
        int access = CobolFile.COB_ACCESS_SEQUENTIAL;
        int lock;
        boolean optional;
        int special;
        int features;

        FileSpec(int organization, String assign) {
            this.organization = organization;
            this.assign = assign == null ? null : alnum(assign);
        }

        FileSpec fixed(int size) {
            return varying(size, size, null);
        }

        FileSpec varying(int min, int max, AbstractCobolField dependingOn) {
            record = record(max);
            recordMin = min;
            recordMax = max;
            recordSize = dependingOn;
            return this;
        }

        FileSpec relativeKey(int accessMode, AbstractCobolField key) {
            access = accessMode;
            keys = new CobolFileKey[] {new CobolFileKey()};
            keys[0].setField(key);
            return this;
        }

        FileSpec optional() {
            optional = true;
            return this;
        }

        FileSpec special(int kind) {
            special = kind;
            return this;
        }

        CobolFile build() {
            return CobolFileFactory.makeCobolFileInstance(
                    "TEST-FILE",
                    new byte[2],
                    assign,
                    record,
                    recordSize,
                    recordMin,
                    recordMax,
                    keys == null ? 0 : keys.length,
                    keys,
                    (char) organization,
                    (char) access,
                    (char) lock,
                    (char) CobolFile.COB_OPEN_CLOSED,
                    optional,
                    (char) CobolFile.COB_OPEN_CLOSED,
                    (char) special,
                    false,
                    false,
                    false,
                    (char) 0,
                    false,
                    (char) features,
                    false,
                    false,
                    (char) 0);
        }
    }
}
