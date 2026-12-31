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
package org.haganecobol.libcobj.data;

import static org.junit.jupiter.api.Assertions.*;

import java.util.concurrent.atomic.AtomicReference;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

/** Tests of the addresses of USAGE POINTER. */
class CobolPointerRegistryTest {

    @BeforeEach
    @AfterEach
    void clear() {
        CobolPointerRegistry.clear();
    }

    @Test
    void nullPointerIsZero() {
        assertEquals(0L, CobolPointerRegistry.register(null));
        assertNull(CobolPointerRegistry.resolve(0L));
    }

    @Test
    void addressConsistsOfTheArrayIdAndTheOffset() {
        byte[] array = new byte[10];
        long address = CobolPointerRegistry.register(new CobolDataStorage(array, 3));
        long other = CobolPointerRegistry.register(new CobolDataStorage(array, 7));
        assertEquals(3, (int) address);
        assertEquals(4, other - address);
        assertNotEquals(
                address >>> 32,
                CobolPointerRegistry.register(new CobolDataStorage(new byte[10], 3)) >>> 32);
    }

    @Test
    void theFirstStorageRegisteredForAnAddressIsResolved() {
        byte[] array = new byte[10];
        CobolDataStorage first = new CobolDataStorage(array, 3);
        long address = CobolPointerRegistry.register(first);
        assertEquals(address, CobolPointerRegistry.register(new CobolDataStorage(array, 3)));
        assertSame(first, CobolPointerRegistry.resolve(address));
    }

    @Test
    void pointerArithmeticResolvesToTheMovedOffset() {
        byte[] array = {10, 11, 12, 13};
        long address = CobolPointerRegistry.register(new CobolDataStorage(array, 1));
        CobolDataStorage up = CobolPointerRegistry.resolve(address + 2);
        assertSame(array, up.getRefOfData());
        assertEquals(13, up.getByte(0));
        assertSame(up, CobolPointerRegistry.resolve(address + 2));
        assertEquals(10, CobolPointerRegistry.resolve(address - 1).getByte(0));
    }

    @Test
    void clearedAddressCannotBeResolved() {
        long address = CobolPointerRegistry.register(new CobolDataStorage(4));
        CobolPointerRegistry.clear();
        assertThrows(IllegalArgumentException.class, () -> CobolPointerRegistry.resolve(address));
        long next = CobolPointerRegistry.register(new CobolDataStorage(4));
        CobolPointerRegistry.resetThreadState();
        assertThrows(IllegalArgumentException.class, () -> CobolPointerRegistry.resolve(next));
    }

    @Test
    void addressesAreIndependentBetweenThreads() throws InterruptedException {
        long address = CobolPointerRegistry.register(new CobolDataStorage(4));
        AtomicReference<Exception> thrown = new AtomicReference<>();
        Thread thread =
                new Thread(
                        () ->
                                thrown.set(
                                        assertThrows(
                                                IllegalArgumentException.class,
                                                () -> CobolPointerRegistry.resolve(address))));
        thread.start();
        thread.join();
        assertNotNull(thrown.get());
        assertNotNull(CobolPointerRegistry.resolve(address));
    }
}
