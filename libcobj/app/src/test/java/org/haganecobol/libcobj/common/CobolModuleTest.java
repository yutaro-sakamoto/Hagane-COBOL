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
package org.haganecobol.libcobj.common;

import static org.haganecobol.libcobj.common.RuntimeTestSupport.*;
import static org.junit.jupiter.api.Assertions.*;

import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;
import org.haganecobol.libcobj.file.CobolFile;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;

/** CobolModule, CobolCheck, CobolExternal and CobolControl. */
class CobolModuleTest {

    private static final int EC_BOUND_SUBSCRIPT = 0x0207;

    @BeforeEach
    void setUp() {
        CobolUtil.ensureInitialized();
        CobolRunUnit.resetThreadState();
    }

    @AfterEach
    void tearDown() {
        CobolRunUnit.resetThreadState();
    }

    // CobolModule

    @Test
    void stackFollowsCallsAndReturns() {
        assertTrue(CobolModule.isQueueEmpty());
        assertNull(CobolModule.getCurrentModule());
        CobolModule.pop(); // does nothing
        assertEquals(0, CobolModule.getStackDepth());

        CobolModule caller = pushModule("caller");
        CobolModule callee = pushModule("callee");
        assertFalse(CobolModule.isQueueEmpty());
        assertSame(callee, CobolModule.getCurrentModule());

        CobolModule.pop();
        assertSame(caller, CobolModule.getCurrentModule());
        CobolModule.pop();
        assertTrue(CobolModule.isQueueEmpty());
        assertSame(caller, CobolModule.getCurrentModule(), "the last module stays available");
    }

    @Test
    void decimalPointDefaultsToPeriod() {
        assertEquals('.', CobolModule.getDecimalPoint());
        pushModule("euro", ',', '$');
        assertEquals(',', CobolModule.getDecimalPoint());
    }

    @Test
    void setParametersReplacesThePreviousOnes() {
        CobolModule module = pushModule("prog");
        AbstractCobolField field = alnum("a");
        module.setParameters(alnum("x"), alnum("y"));
        module.setParameters(field);

        assertEquals(1, module.cob_procedure_parameters.size());
        assertSame(field, module.cob_procedure_parameters.get(0));
    }

    @Test
    void calledByReturnsTheNameOfTheCaller() {
        AbstractCobolField name = alnum("", 6);
        AbstractCobolField shortName = alnum("###");
        CobolModule caller = pushModule("caller");
        CobolModule callee = pushModule("callee");

        callee.setParameters(name);
        assertEquals(1, CobolModule.calledBy(name.getDataStorage()));
        assertEquals("caller", textOf(name));

        callee.setParameters(shortName);
        assertEquals(1, CobolModule.calledBy(shortName.getDataStorage()));
        assertEquals("cal", textOf(shortName), "truncated to the item");

        caller.setProgramId(null);
        assertEquals(-1, CobolModule.calledBy(name.getDataStorage()));
    }

    @Test
    void calledByFromTheMainProgramIsBlank() {
        AbstractCobolField name = alnum("######");
        CobolModule main = pushModule("main");

        main.setParameters(name);
        assertEquals(0, CobolModule.calledBy(name.getDataStorage()));
        assertEquals("      ", textOf(name));

        main.setParameters((AbstractCobolField) null);
        assertEquals(1, CobolModule.calledBy(null));
    }

    // CobolCheck

    private static void assertOutOfBounds(String expected, Body check) throws Exception {
        CobolRuntimeException.clearExceptionCode();
        String message =
                captureErr(
                        () ->
                                assertEquals(
                                        1,
                                        assertThrows(CobolStopRunException.class, check::run)
                                                .getReturnCode()));
        assertEquals("libcobj: " + expected, message.trim());
        assertEquals(EC_BOUND_SUBSCRIPT, CobolRuntimeException.getExceptionCode());
    }

    @ParameterizedTest
    @ValueSource(ints = {1, 3, 5})
    void subscriptWithinTheBoundsIsAccepted(int subscript) {
        byte[] name = sjis("TBL");
        assertDoesNotThrow(() -> CobolCheck.checkSubscript(subscript, 1, 5, name, 3));
        assertDoesNotThrow(() -> CobolCheck.checkSubscript((long) subscript, 1, 5, name, 3));
        assertDoesNotThrow(() -> CobolCheck.checkOdo(subscript, 1, 5, "N"));
        assertEquals(0, CobolRuntimeException.getExceptionCode());
    }

    @ParameterizedTest
    @ValueSource(ints = {0, 6, -1})
    void subscriptOutOfBoundsStopsTheRun(int subscript) throws Exception {
        byte[] name = sjis("表");
        String expected = "Subscript of '表' out of bounds: " + subscript;

        assertOutOfBounds(expected, () -> CobolCheck.checkSubscript(subscript, 1, 5, name, 2));
        assertOutOfBounds(
                expected, () -> CobolCheck.checkSubscript((long) subscript, 1, 5, name, 2));
        assertOutOfBounds(
                expected,
                () ->
                        CobolCheck.checkSubscript(
                                (long) subscript, 1, 5, new CobolDataStorage(name), 2));
    }

    @ParameterizedTest
    @ValueSource(ints = {0, 6})
    void occursDependingOnOutOfBoundsStopsTheRun(int count) throws Exception {
        String expected = "OCCURS DEPENDING ON '個数' out of bounds: " + count;

        assertOutOfBounds(expected, () -> CobolCheck.checkOdo(count, 1, 5, "個数"));
        assertOutOfBounds(expected, () -> CobolCheck.checkOdo(count, 1, 5, sjis("個数")));
    }

    // CobolExternal

    @Test
    void externalStorageIsSharedByName() {
        CobolDataStorage storage = CobolExternal.getStorageAddress("EXT-A", 4);
        storage.memcpy(sjis("abcd"));

        assertSame(storage, CobolExternal.getStorageAddress("EXT-A", 4));
        assertNotSame(storage, CobolExternal.getStorageAddress("EXT-B", 4));
        assertArrayEquals(
                sjis("abcd"), CobolExternal.getStorageAddress("EXT-A", 4).getByteArray(0, 4));
    }

    @Test
    void externalFileIsSharedByNameWithinTheRunUnit() {
        CobolFile file = CobolExternal.getFileAddress("FILE-A");

        assertNotNull(file);
        assertSame(file, CobolExternal.getFileAddress("FILE-A"));
        assertNotSame(file, CobolExternal.getFileAddress("FILE-B"));

        CobolRunUnit.end();
        assertNotSame(file, CobolExternal.getFileAddress("FILE-A"));
    }

    // CobolControl

    @Test
    void controlUnitIsALabelByDefault() throws Exception {
        CobolControl control =
                new CobolControl() {
                    @Override
                    public CobolControl run() {
                        return null;
                    }
                };

        assertEquals(-1, control.contId);
        assertEquals(CobolControl.LabelType.label, control.type);
    }
}
