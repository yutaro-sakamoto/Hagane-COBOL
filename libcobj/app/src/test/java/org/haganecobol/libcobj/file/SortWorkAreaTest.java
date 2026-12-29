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
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertSame;

import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.data.CobolFieldFactory;
import org.junit.jupiter.api.Test;

/** The work areas of SORT: CobolSort, CobolItem, MemoryStruct and FileStruct. */
class SortWorkAreaTest {

    @Test
    void sortInitDescribesTheSortFile() {
        CobolFile file = new CobolFile();
        file.file_status = new byte[2];
        file.record_max = 10;
        CobolDataStorage sortReturn = new CobolDataStorage(4);
        AbstractCobolField status = CobolFieldFactory.makeCobolField("  ");
        CobolFileSort.sortInit(file, 0, new CobolDataStorage(256), sortReturn, status);
        CobolSort sort = file.filex;
        try {
            assertSame(file, sort.getPointer());
            assertSame(sortReturn, sort.getSortReturn());
            assertSame(status, sort.getFnstatus());
            assertEquals(10, sort.getSize());
            assertEquals(18, sort.getrSize(), "with the serial number");
            assertEquals(19, sort.getwSize(), "with the block mark");
            assertEquals(CobolFileSort.cob_sort_memory / 42, sort.getMemory());
            assertEquals(0, sort.getRetrieving());
        } finally {
            CobolFileSort.sortClose(file);
            CobolFileSort.resetThreadState();
            CobolFile.resetThreadState();
        }
        assertNull(file.filex);
    }

    @Test
    void cobolSortHoldsItsProgress() {
        CobolSort sort = new CobolSort();
        CobolItem item = new CobolItem();
        sort.setEmpty(item);
        sort.setUnique(1);
        sort.setFilesUsed(2);
        sort.setDestinationFile(3);
        sort.setRetrievalQueue(4);
        assertSame(item, sort.getEmpty());
        assertEquals(1, sort.getUnique());
        assertEquals(2, sort.getFilesUsed());
        assertEquals(3, sort.getDestinationFile());
        assertEquals(4, sort.getRetrievalQueue());

        assertEquals(4, sort.getQueue().length);
        assertEquals(4, sort.getFile().length);
        for (int i = 0; i < 4; i++) {
            assertNull(sort.getQueue()[i].getFirst());
            assertNull(sort.getFile()[i].getFp());
        }
        MemoryStruct[] queue = new MemoryStruct[4];
        FileStruct[] file = new FileStruct[4];
        sort.setQueue(queue);
        sort.setFile(file);
        assertSame(queue, sort.getQueue());
        assertSame(file, sort.getFile());
    }

    @Test
    void itemsAreLinkedInAQueue() {
        CobolItem first = new CobolItem();
        CobolItem last = new CobolItem();
        assertNull(first.getNext());
        assertEquals(0, first.getEndOfBlock());
        assertEquals(0, first.getBlockByte());
        assertArrayEquals(new byte[8], first.getUnique().getData());

        CobolDataStorage unique = new CobolDataStorage(8);
        CobolDataStorage data = new CobolDataStorage(3);
        first.setNext(last);
        first.setEndOfBlock(1);
        first.setBlockByte((byte) 2);
        first.setRecordSize(3);
        first.setUnique(unique);
        first.setItem(data);
        assertSame(last, first.getNext());
        assertEquals(1, first.getEndOfBlock());
        assertEquals(2, first.getBlockByte());
        assertEquals(3, first.getRecordSize());
        assertSame(unique, first.getUnique());
        assertSame(data, first.getItem());

        MemoryStruct queue = new MemoryStruct();
        assertNull(queue.getLast());
        queue.setFirst(first);
        queue.setLast(last);
        queue.setCount(2);
        assertSame(first, queue.getFirst());
        assertSame(last, queue.getLast());
        assertEquals(2, queue.getCount());
    }

    @Test
    void fileStructHoldsTheFileAndTheNumberOfBlocks() {
        FileStruct struct = new FileStruct();
        assertNull(struct.getFp());
        FileIO io = new FileIO();
        struct.setFp(io);
        struct.setCount(3);
        assertNotNull(struct.getFp());
        assertSame(io, struct.getFp());
        assertEquals(3, struct.getCount());
    }
}
