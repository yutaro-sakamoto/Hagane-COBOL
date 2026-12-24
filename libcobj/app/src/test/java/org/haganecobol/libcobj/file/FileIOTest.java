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
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertSame;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.io.IOException;
import java.io.RandomAccessFile;
import java.nio.channels.FileChannel;
import java.nio.channels.NonReadableChannelException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardOpenOption;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;

class FileIOTest {
    @TempDir Path tempDir;

    private Path path;

    @BeforeEach
    void createFile() throws IOException {
        path = tempDir.resolve("data");
        Files.write(path, bytes("ABCDEFG"));
    }

    private static byte[] bytes(String s) {
        return s.getBytes(StandardCharsets.US_ASCII);
    }

    private String content() throws IOException {
        return new String(Files.readAllBytes(path), StandardCharsets.US_ASCII);
    }

    private FileIO open(StandardOpenOption... options) throws IOException {
        FileIO io = new FileIO();
        io.setChannel(FileChannel.open(path, options));
        return io;
    }

    @ParameterizedTest
    @ValueSource(ints = {0, 1, 3, 100})
    void bytesAreReadInOrderWithAnyBufferSize(int bufferSize) throws Exception {
        FileIO io = open(StandardOpenOption.READ);
        io.prepareReadBuffer(bufferSize);
        byte[] array = new byte[3];
        assertEquals(1, io.read(array, 2));
        assertArrayEquals(new byte[] {'A', 'B', 0}, array);
        assertEquals('C', io.getc());
        CobolDataStorage storage = new CobolDataStorage(new byte[5], 1);
        assertEquals(3, io.read(storage, 3));
        assertArrayEquals(new byte[] {0, 'D', 'E', 'F', 0}, storage.getRefOfData());
        assertEquals(1, io.read(storage, 3), "only one byte is left");
        assertFalse(io.isAtEnd());
        assertEquals(0, io.read(array, 1));
        assertTrue(io.isAtEnd());
        assertEquals(0, io.read(storage, 1));
        assertEquals(-1, io.getc());
        io.close();
    }

    @ParameterizedTest
    @ValueSource(ints = {0, 1, 4, 100})
    void bytesAreWrittenInOrderWithAnyBufferSize(int bufferSize) throws Exception {
        FileIO io = open(StandardOpenOption.WRITE, StandardOpenOption.TRUNCATE_EXISTING);
        io.prepareWriteBuffer(bufferSize);
        assertTrue(io.write(bytes("abcX"), 3));
        assertTrue(io.write(new CobolDataStorage(bytes("_def"), 1), 3));
        assertEquals('g', io.putc((byte) 'g'));
        assertTrue(io.write(bytes("hijklm"), 6));
        assertTrue(io.write(new CobolDataStorage(bytes("nopqrs")), 6));
        for (char c = 't'; c <= 'z'; c++) {
            assertEquals(c, io.putc((byte) c));
        }
        io.flush();
        assertEquals("abcdefghijklmnopqrstuvwxyz", content());
        io.close();
    }

    @Test
    void bufferedDataIsWrittenWhenTheChannelIsDetachedOrClosed() throws Exception {
        FileIO io = open(StandardOpenOption.WRITE, StandardOpenOption.TRUNCATE_EXISTING);
        io.prepareWriteBuffer(10);
        io.write(bytes("abc"), 3);
        assertEquals("", content());
        FileChannel channel = io.detachChannel();
        assertTrue(channel.isOpen());
        assertEquals("abc", content());
        assertNull(io.detachChannel());

        io.setChannel(channel);
        io.prepareWriteBuffer(10);
        io.write(bytes("def"), 3);
        io.close();
        assertFalse(channel.isOpen());
        assertEquals("abcdef", content());
    }

    @Test
    void theStandardStreamsHaveNoChannel() throws Exception {
        FileIO io = new FileIO();
        assertNull(io.detachChannel());
        assertEquals(0, io.read(new CobolDataStorage(1), 1));
        assertFalse(io.write(bytes("a"), 1));
        assertFalse(io.write(new CobolDataStorage(1), 1));
        assertTrue(io.seek(1, FileIO.SEEK_SET));

        FileChannel channel = FileChannel.open(path, StandardOpenOption.READ);
        io.setChannel(channel);
        io.setIn(System.in);
        assertNull(io.detachChannel());
        io.setChannel(channel);
        io.setOut(System.out);
        assertNull(io.detachChannel());
        io.setChannel(channel);
        assertSame(channel, io.detachChannel());
        channel.close();
        assertThrows(IOException.class, () -> io.read(new CobolDataStorage(1), 1));
    }

    @ParameterizedTest
    @ValueSource(ints = {0, 4})
    void readErrorsAreDistinguishedFromTheEndOfFile(int bufferSize) throws Exception {
        FileIO io = open(StandardOpenOption.WRITE);
        io.prepareReadBuffer(bufferSize);
        assertEquals(0, io.read(new byte[1], 1));
        assertFalse(io.isAtEnd());
        Class<? extends Exception> expected =
                bufferSize == 0 ? NonReadableChannelException.class : IOException.class;
        assertThrows(expected, () -> io.read(new CobolDataStorage(1), 1));
        assertEquals(-1, io.getc());
        io.close();
    }

    @ParameterizedTest
    @ValueSource(ints = {0, 4})
    void readsFromAClosedChannelFail(int bufferSize) throws Exception {
        FileIO io = new FileIO();
        FileChannel channel = FileChannel.open(path, StandardOpenOption.READ);
        io.setChannel(channel);
        io.prepareReadBuffer(bufferSize);
        channel.close();
        assertEquals(0, io.read(new byte[1], 1));
        assertFalse(io.isAtEnd());
        assertThrows(IOException.class, () -> io.read(new CobolDataStorage(1), 1));
        assertEquals(-1, io.getc());
        assertFalse(io.seek(0, FileIO.SEEK_SET));
    }

    @Test
    void writesToAReadOnlyChannelFail() throws Exception {
        FileIO io = open(StandardOpenOption.READ);
        assertFalse(io.write(bytes("a"), 1));
        assertFalse(io.write(new CobolDataStorage(1), 1));
        assertEquals(-1, io.putc((byte) 'a'));

        io.prepareWriteBuffer(1);
        assertEquals('a', io.putc((byte) 'a'), "only buffered");
        assertEquals(-1, io.putc((byte) 'b'), "the buffer cannot be written");
        assertFalse(io.write(bytes("b"), 1));
        assertFalse(io.write(new CobolDataStorage(1), 1));
        io.close();
        assertEquals("ABCDEFG", content());
    }

    @Test
    void seekMovesThePosition() throws Exception {
        FileIO io = new FileIO();
        try (RandomAccessFile raf = new RandomAccessFile(path.toFile(), "rw")) {
            io.setRandomAccessFile(raf);
            assertTrue(io.seek(3, FileIO.SEEK_SET));
            assertEquals('D', io.getc());
            assertTrue(io.seek(-2, FileIO.SEEK_CUR));
            assertEquals('C', io.getc());
            assertFalse(io.seek(0, 9), "unknown origin");
            io.rewind();
            assertEquals('A', io.getc());
        }
    }
}
