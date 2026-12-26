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
package org.haganecobol.libcobj.exceptions;

import static org.haganecobol.libcobj.common.RuntimeTestSupport.*;
import static org.junit.jupiter.api.Assertions.*;

import org.haganecobol.libcobj.common.CobolModule;
import org.haganecobol.libcobj.common.CobolRunUnit;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;

/** Exception conditions and STOP RUN. */
class CobolExceptionStateTest {

    @BeforeEach
    void setUp() {
        CobolUtil.ensureInitialized();
        CobolRunUnit.resetThreadState();
    }

    @AfterEach
    void tearDown() {
        CobolRunUnit.resetThreadState();
    }

    @Test
    void setExceptionRecordsWhereItWasRaised() {
        assertEquals(0, CobolRuntimeException.getException());
        CobolUtil.setLocation("prog", "prog.cob", 21, "S1", "P1", "ADD");

        CobolRuntimeException.setException(CobolExceptionId.COB_EC_SIZE_OVERFLOW);
        CobolUtil.setLocation("prog", "prog.cob", 22, "S2", "P2", "MOVE");

        assertEquals(1, CobolRuntimeException.getException());
        assertEquals(0x1004, CobolRuntimeException.getExceptionCode());
        assertEquals("prog", CobolRuntimeException.getOrigProgramId());
        assertEquals("S1", CobolRuntimeException.getOrigSection());
        assertEquals("P1", CobolRuntimeException.getOrigParagraph());
        assertEquals(21, CobolRuntimeException.getOrigLine());
        assertEquals("ADD", CobolRuntimeException.getOrigStatement());

        CobolRuntimeException.clearExceptionCode();
        assertEquals(0, CobolRuntimeException.getExceptionCode());
    }

    @ParameterizedTest
    @CsvSource({
        CobolExceptionId.COB_EC_ARGUMENT_FUNCTION + ", EC-ARGUMENT-FUNCTION",
        CobolExceptionId.COB_EC_BOUND_SUBSCRIPT + ", EC-BOUND-SUBSCRIPT",
        CobolExceptionId.COB_EC_I_O_PERMANENT_ERROR + ", EC-I-O-PERMANENT-ERROR",
        CobolExceptionId.COB_EC_OVERFLOW_UNSTRING + ", EC-OVERFLOW-UNSTRING",
        CobolExceptionId.COB_EC_PROGRAM_NOT_FOUND + ", EC-PROGRAM-NOT-FOUND",
        CobolExceptionId.COB_EC_REPORT_NOT_TERMINATED + ", EC-REPORT-NOT-TERMINATED",
        CobolExceptionId.COB_EC_SIZE_ZERO_DIVIDE + ", EC-SIZE-ZERO-DIVIDE",
        CobolExceptionId.COB_EC_XML_RANGE + ", EC-XML-RANGE"
    })
    void exceptionIdHasTheNameOfTheCondition(int id, String name) {
        CobolRuntimeException.setException(id);
        assertEquals(
                name,
                CobolRuntimeException.getExceptionName(CobolRuntimeException.getExceptionCode()));
    }

    @Test
    void messageContainsTheErrorCode() throws Exception {
        CobolRuntimeException e = new CobolRuntimeException(12, "reason");
        assertEquals("12 : reason", e.getMessage());

        byte[][] out = new byte[1][];
        String err = captureErr(() -> out[0] = captureOut(e::printStackTrace));
        assertEquals("12 : reason", new String(out[0]).trim());
        assertTrue(err.contains("messageContainsTheErrorCode"), err);
    }

    @Test
    void stopRunCarriesTheReturnCode() {
        assertEquals(3, returnCodeOf(() -> CobolStopRunException.stopRunAndThrow(3)));
        assertEquals(4, returnCodeOf(() -> CobolStopRunException.throwException(4)));
        CobolDataStorage returnCode = CobolDataStorage.primitiveToDataStorage(5);
        assertEquals(5, returnCodeOf(() -> CobolStopRunException.throwException(returnCode)));
    }

    private static int returnCodeOf(org.junit.jupiter.api.function.Executable executable) {
        return assertThrows(CobolStopRunException.class, executable).getReturnCode();
    }

    @Test
    void stopRunInASubprogramUnwindsToTheMainProgram() {
        pushModule("main");
        pushModule("sub");

        CobolStopRunSignal signal =
                assertThrows(
                        CobolStopRunSignal.class, () -> CobolStopRunException.handleAtFrame(6));
        assertEquals(6, signal.getReturnCode());
        assertEquals("STOP RUN (6)", signal.getMessage());
        assertEquals(1, CobolModule.getStackDepth());
        assertNull(CobolStopRunException.consumeStopRunCode());

        assertEquals(6, CobolStopRunException.handleAtFrame(6));
        assertEquals(0, CobolModule.getStackDepth());
        assertEquals(6, CobolStopRunException.consumeStopRunCode());
        assertNull(CobolStopRunException.consumeStopRunCode(), "consumed only once");
    }

    @Test
    void exitMainWithoutStopRunEndsTheRunUnit() {
        pushModule("main");
        CobolRuntimeException.setExceptionCode(1);

        CobolStopRunException.exitMain();

        assertEquals(0, CobolModule.getStackDepth());
        assertEquals(0, CobolRuntimeException.getExceptionCode());
    }
}
