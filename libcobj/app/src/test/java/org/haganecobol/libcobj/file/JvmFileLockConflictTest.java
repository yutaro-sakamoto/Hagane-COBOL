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
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.io.IOException;
import java.nio.channels.FileChannel;
import java.nio.channels.FileLock;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardOpenOption;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;

/** Conflicts between the registry and locks taken without it, and failures of files. */
class JvmFileLockConflictTest {
    private static final long BRIDGE_POSITION = JvmFileLockRegistry.MAIN_POSITION + 1;

    @TempDir Path tempDir;

    private String file;
    private FileChannel foreign;

    @BeforeEach
    void openForeignChannel() throws IOException {
        Path path = tempDir.resolve("lock.dat");
        Files.write(path, new byte[] {'x'});
        file = path.toString();
        foreign = FileChannel.open(path, StandardOpenOption.READ, StandardOpenOption.WRITE);
    }

    @AfterEach
    void closeForeignChannel() throws IOException {
        foreign.close();
    }

    @Test
    void aLockOfTheWholeFileConflicts() throws Exception {
        try (FileLock lock = foreign.lock()) {
            assertTrue(lock.isValid());
            assertNull(JvmFileLockRegistry.acquire(file, true));
            assertNull(JvmFileLockRegistry.acquire(file, false));
        }
        assertFalse(JvmFileLockRegistry.isLocked(file));
        JvmFileLockRegistry.Lease lease = JvmFileLockRegistry.acquire(file, false);
        assertNotNull(lease);
        JvmFileLockRegistry.release(lease, null);
    }

    @Test
    void aFailedAcquisitionLeavesNoLockBehind() throws Exception {
        try (FileLock main = foreign.lock(JvmFileLockRegistry.MAIN_POSITION, 1, false)) {
            assertNull(JvmFileLockRegistry.acquire(file, true));
            try (FileLock bridge = foreign.tryLock(BRIDGE_POSITION, 1, false)) {
                assertNotNull(bridge, "the bridge range was released");
            }
            assertTrue(main.isValid());
        }
    }

    @Test
    void aFailedUpgradeKeepsTheSharedLock() throws Exception {
        JvmFileLockRegistry.Lease shared = JvmFileLockRegistry.acquire(file, true);
        try (FileLock bridge = foreign.lock(BRIDGE_POSITION, 1, false)) {
            assertTrue(bridge.isValid());
            assertNull(JvmFileLockRegistry.acquire(file, false));
        }
        assertTrue(JvmFileLockRegistry.isLocked(file));
        JvmFileLockRegistry.Lease other = acquireInOtherThread(true);
        assertNotNull(other, "still shared");
        JvmFileLockRegistry.release(other, null);
        JvmFileLockRegistry.release(shared, null);
        assertFalse(JvmFileLockRegistry.isLocked(file));
    }

    @Test
    void aFailedDowngradeKeepsTheExclusiveLock() throws Exception {
        JvmFileLockRegistry.Lease shared = JvmFileLockRegistry.acquire(file, true);
        JvmFileLockRegistry.Lease exclusive = JvmFileLockRegistry.acquire(file, false);
        try (FileLock bridge = foreign.lock(BRIDGE_POSITION, 1, false)) {
            assertTrue(bridge.isValid());
            JvmFileLockRegistry.release(exclusive, null);
        }
        assertNull(acquireInOtherThread(true), "protected more than necessary");
        JvmFileLockRegistry.release(shared, null);
        assertFalse(JvmFileLockRegistry.isLocked(file));
    }

    private JvmFileLockRegistry.Lease acquireInOtherThread(boolean shared) throws Exception {
        return FileStatementTestBase.inOtherRunUnit(
                () -> JvmFileLockRegistry.acquire(file, shared));
    }

    @ParameterizedTest
    @ValueSource(booleans = {true, false})
    void aMissingFileCannotBeLocked(boolean shared) {
        String missing = tempDir.resolve("missing").toString();
        assertThrows(IOException.class, () -> JvmFileLockRegistry.acquire(missing, shared));
        assertFalse(JvmFileLockRegistry.isLocked(missing));
        assertEquals(0, JvmFileLockRegistry.parkedCount(missing));
    }

    @Test
    void aFailureToCloseAChannelIsReported() {
        String err =
                FileStatementTestBase.captureErr(
                        () ->
                                JvmFileLockRegistry.closeFor(
                                        file,
                                        () -> {
                                            throw new IOException("broken");
                                        }));
        assertEquals("Failed to close a file channel: broken" + System.lineSeparator(), err);
        assertEquals(
                "",
                FileStatementTestBase.captureErr(() -> JvmFileLockRegistry.closeFor(file, null)));
    }

    @Test
    void releaseWithoutALeaseClosesTheChannel() {
        JvmFileLockRegistry.release(null, foreign);
        assertFalse(foreign.isOpen());
    }
}
