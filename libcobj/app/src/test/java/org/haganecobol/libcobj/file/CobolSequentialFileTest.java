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

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.channels.FileChannel;
import java.nio.charset.StandardCharsets;
import java.nio.file.StandardOpenOption;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;

/** The statements for ORGANIZATION SEQUENTIAL. */
class CobolSequentialFileTest extends FileStatementTestBase {

    private FileSpec spec(String name) {
        return new FileSpec(CobolFile.COB_ORG_SEQUENTIAL, path(name));
    }

    /** The buffers hold the given number of records. 0 disables them. */
    private static void setBuffers(int records) {
        CobolUtil.fileSeqReadBufferSize = records;
        CobolUtil.fileSeqWriteBufferSize = records;
    }

    @ParameterizedTest
    @ValueSource(ints = {0, 1, 2, 10})
    void fixedLengthRecordsAreStoredWithoutSeparators(int bufferedRecords) throws Exception {
        setBuffers(bufferedRecords);
        CobolFile file = spec("f").build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        for (String s : new String[] {"AAAA", "B", "CCCC"}) {
            assertEquals("00", write(file, s, 0));
        }
        close(file);
        assertEquals("AAAAB   CCCC", content("f"));

        open(file, CobolFile.COB_OPEN_INPUT);
        for (String s : new String[] {"AAAA", "B   ", "CCCC"}) {
            assertEquals("00", readNext(file));
            assertEquals(s, get(file.record));
        }
        assertEquals("10", readNext(file), "AT END");
        assertEquals("46", readNext(file), "READ after AT END");
        close(file);
    }

    @ParameterizedTest
    @ValueSource(ints = {0, 1, 10})
    void variableLengthRecordsHaveALengthHeader(int bufferedRecords) throws Exception {
        setBuffers(bufferedRecords);
        AbstractCobolField size = num(2, 0);
        CobolFile file = spec("v").varying(1, 6, size).build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        size.setInt(3);
        assertEquals("00", write(file, "ABC", 0));
        size.setInt(6);
        assertEquals("00", write(file, "DEFGHI", 0));
        close(file);
        assertEquals("\0\0\0\3ABC\0\0\0\6DEFGHI", content("v"));

        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", readNext(file));
        assertEquals(3, size.getInt());
        assertEquals("ABC", get(file.record));
        assertEquals("00", readNext(file));
        assertEquals(6, size.getInt());
        assertEquals("DEFGHI", get(file.record));
        assertEquals("10", readNext(file));
        close(file);
    }

    /** The header of the record length in the format of COB_VARSEQ_FORMAT, one char per byte. */
    private static String header(int format, int length) {
        ByteBuffer buffer = ByteBuffer.allocate(format == 3 ? 2 : 4);
        if (format == 0 || format == 3) {
            buffer.putShort((short) length);
        } else {
            buffer.order(format == 2 ? ByteOrder.nativeOrder() : ByteOrder.BIG_ENDIAN);
            buffer.putInt(length);
        }
        return new String(buffer.array(), StandardCharsets.ISO_8859_1);
    }

    @ParameterizedTest
    @CsvSource({"0,0", "0,10", "1,0", "1,10", "2,0", "2,10", "3,0", "3,10"})
    void theLengthHeaderFollowsTheFormatSetting(int format, int bufferedRecords) throws Exception {
        setBuffers(bufferedRecords);
        CobolFile.cob_varseq_format = format;
        AbstractCobolField size = num(3, 0);
        CobolFile file = spec("v").varying(1, 300, size).build();
        String longRecord = "X".repeat(258);
        open(file, CobolFile.COB_OPEN_OUTPUT);
        size.setInt(3);
        assertEquals("00", write(file, "ABC", 0));
        size.setInt(258);
        assertEquals("00", write(file, longRecord, 0));
        close(file);
        assertEquals(header(format, 3) + "ABC" + header(format, 258) + longRecord, content("v"));

        open(file, CobolFile.COB_OPEN_I_O);
        assertEquals("00", readNext(file));
        assertEquals(3, size.getInt());
        set(file.record, "xyz");
        file.rewrite(file.record, 0, status);
        assertStatus("00", file);
        assertEquals("00", readNext(file));
        assertEquals(258, size.getInt());
        assertEquals(longRecord, get(file.record));
        assertEquals("10", readNext(file));
        close(file);
        assertEquals(header(format, 3) + "xyz" + header(format, 258) + longRecord, content("v"));
    }

    @ParameterizedTest
    @CsvSource({"0,44", "1,00", "2,00", "3,44"})
    void aLengthThatDoesNotFitInTwoBytesIsRejected(int format, String expected) throws Exception {
        CobolFile.cob_varseq_format = format;
        AbstractCobolField size = num(5, 0);
        CobolFile file = spec("v").varying(1, 70000, size).build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        size.setInt(65536);
        assertEquals(expected, write(file, "A", 0));
        size.setInt(65535);
        assertEquals("00", write(file, "B", 0));
        close(file);

        open(file, CobolFile.COB_OPEN_INPUT);
        if ("00".equals(expected)) {
            assertEquals("00", readNext(file));
            assertEquals(65536, size.getInt());
        }
        assertEquals("00", readNext(file));
        assertEquals(65535, size.getInt());
        assertEquals("10", readNext(file));
        close(file);
    }

    @Test
    void aLengthHeaderLargerThanTheRecordIsLimitedToTheMaximum() throws Exception {
        put("v", "\0\0\0\7ABCDEFG");
        CobolFile file = spec("v").varying(1, 4, null).build();
        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", readNext(file));
        assertEquals("ABCD", get(file.record));
        close(file);
    }

    @ParameterizedTest
    @ValueSource(ints = {0, 10})
    void aTruncatedLastRecordIsReportedAsIncomplete(int bufferedRecords) throws Exception {
        setBuffers(bufferedRecords);
        put("f", "AAAABB");
        CobolFile file = spec("f").build();
        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", readNext(file));
        assertEquals("04", readNext(file));
        assertEquals("BB", get(file.record).substring(0, 2));
        assertEquals("10", readNext(file));
        close(file);
    }

    @Test
    void openExtendAppendsAfterTheExistingRecords() throws Exception {
        put("f", "AAAA");
        CobolFile file = spec("f").build();
        open(file, CobolFile.COB_OPEN_EXTEND);
        assertEquals("00", write(file, "BBBB", 0));
        close(file);
        assertEquals("AAAABBBB", content("f"));
    }

    @Test
    void openOutputReplacesTheExistingRecords() throws Exception {
        put("f", "AAAABBBB");
        CobolFile file = spec("f").build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        assertEquals("00", write(file, "C", 0));
        close(file);
        assertEquals("C   ", content("f"));
    }

    @Test
    void rewriteReplacesTheRecordReadLastAndKeepsThePosition() throws Exception {
        put("f", "AAAABBBBCCCC");
        CobolFile file = spec("f").build();
        open(file, CobolFile.COB_OPEN_I_O);
        readNext(file);
        readNext(file);
        set(file.record, "XX");
        file.rewrite(file.record, 0, status);
        assertStatus("00", file);
        assertEquals("00", readNext(file));
        assertEquals("CCCC", get(file.record));
        close(file);
        assertEquals("AAAAXX  CCCC", content("f"));
    }

    @Test
    void rewriteWithoutAPrecedingReadIsRejected() throws Exception {
        put("f", "AAAABBBB");
        CobolFile file = spec("f").build();
        open(file, CobolFile.COB_OPEN_I_O);
        file.rewrite(file.record, 0, status);
        assertStatus("43", file);
        readNext(file);
        file.rewrite(file.record, 0, status);
        assertStatus("00", file);
        file.rewrite(file.record, 0, status);
        assertStatus("43", file);
        close(file);
        assertEquals("AAAABBBB", content("f"));
    }

    @Test
    void rewriteWithADifferentLengthIsRejected() throws Exception {
        put("v", "\0\0\0\3ABC");
        AbstractCobolField size = num(2, 0);
        CobolFile file = spec("v").varying(1, 6, size).build();
        open(file, CobolFile.COB_OPEN_I_O);

        assertEquals("00", readNext(file));
        file.rewrite(record(2), 0, status);
        assertStatus("44", file);
        close(file);

        open(file, CobolFile.COB_OPEN_I_O);
        assertEquals("00", readNext(file));
        size.setInt(5);
        file.rewrite(file.record, 0, status);
        assertStatus("44", file);
        close(file);

        open(file, CobolFile.COB_OPEN_I_O);
        assertEquals("00", readNext(file));
        set(file.record, "xyz");
        file.rewrite(file.record, 0, status);
        assertStatus("00", file);
        close(file);
        assertEquals("\0\0\0\3xyz", content("v"));
    }

    @ParameterizedTest
    @CsvSource({"0", "7"})
    void writeWithALengthOutOfTheRecordRangeIsRejected(int length) throws Exception {
        AbstractCobolField size = num(2, length);
        CobolFile file = spec("v").varying(1, 6, size).build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        file.write(record(6), 0, status);
        assertStatus("44", file);
        close(file);
        assertEquals("", content("v"));
    }

    @Test
    void advancingControlsAreWrittenAroundTheRecord() throws Exception {
        CobolFile file = spec("p").build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        write(file, "AAAA", CobolFile.COB_WRITE_AFTER | CobolFile.COB_WRITE_LINES | 2);
        write(file, "BBBB", CobolFile.COB_WRITE_BEFORE | CobolFile.COB_WRITE_LINES | 1);
        write(file, "CCCC", CobolFile.COB_WRITE_AFTER | CobolFile.COB_WRITE_PAGE);
        write(file, "DDDD", CobolFile.COB_WRITE_BEFORE | CobolFile.COB_WRITE_PAGE);
        close(file);
        assertEquals("\n\nAAAABBBB\n\fCCCCDDDD\f", content("p"));
    }

    @Test
    void theSyncSettingFlushesEveryWrite() throws Exception {
        setBuffers(10);
        CobolFile file = spec("f").build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        write(file, "AAAA", 0);
        assertEquals("", content("f"), "buffered until CLOSE by default");
        for (int mode = 1; mode <= 2; mode++) {
            CobolFile.cob_do_sync = mode;
            write(file, "BBBB", 0);
            assertEquals(4 + 4 * mode, content("f").length());
        }
        close(file);
        assertEquals("AAAABBBBBBBB", content("f"));
    }

    @Test
    void theBufferSizeIsLimitedForHugeRecordCounts() throws Exception {
        setBuffers(Integer.MAX_VALUE);
        CobolFile file = spec("f").build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        assertEquals("00", write(file, "AAAA", 0));
        close(file);
        assertEquals("AAAA", content("f"));
    }

    @ParameterizedTest
    @ValueSource(ints = {4, 1})
    void ioErrorsArePermanentErrors(int minimumLength) throws Exception {
        setBuffers(0);
        put("f", "\0\0\0\4AAAABBBB");
        FileSpec spec = spec("f").varying(minimumLength, 4, null);
        CobolFile file = spec.build();
        open(file, CobolFile.COB_OPEN_I_O);
        assertEquals("00", readNext(file));
        FileChannel readOnly =
                FileChannel.open(tempDir.resolve("f"), StandardOpenOption.READ).position(8);
        FileChannel original = file.file.detachChannel();
        file.file.setChannel(readOnly);
        file.rewrite(file.record, 0, status);
        assertStatus("30", file);
        readOnly.close();
        assertEquals("30", readNext(file));
        file.flag_read_done = true;
        file.rewrite(file.record, 0, status);
        assertStatus("30", file);
        file.file.setChannel(original);
        close(file);

        open(file, CobolFile.COB_OPEN_EXTEND);
        original = file.file.detachChannel();
        assertEquals("30", write(file, "CCCC", 0));
        file.file.setChannel(original);
        close(file);
        assertEquals("\0\0\0\4AAAABBBB", content("f"));
    }
}
