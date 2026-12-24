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

import java.lang.reflect.Field;
import java.time.LocalDateTime;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.exceptions.CobolExceptionInfo;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;

class CobolUtilTest {

    private static final int EC_BOUND_REF_MOD = 0x0205;
    private static final int EC_IMP_ACCEPT = 0x0601;

    /** Process-wide settings that cob_init changes. They have no setter, hence the reflection. */
    private static final String[] SETTINGS = {
        "cob_io_assume_rewrite",
        "cob_verbose",
        "cobLocalTm",
        "commandLineArgs",
        "nibbleCForUnsigned",
        "fileSeqWriteBufferSize",
        "fileSeqReadBufferSize",
        "fileIdxCommitIntervalIsInf",
        "fileIdxCommitInterval",
        "terminalEncoding"
    };

    private final Object[] savedSettings = new Object[SETTINGS.length];

    @BeforeEach
    void setUp() throws Exception {
        CobolUtil.ensureInitialized();
        CobolRunUnit.resetThreadState();
        for (int i = 0; i < SETTINGS.length; i++) {
            savedSettings[i] = setting(SETTINGS[i]).get(null);
        }
    }

    @AfterEach
    void tearDown() throws Exception {
        for (int i = 0; i < SETTINGS.length; i++) {
            setting(SETTINGS[i]).set(null, savedSettings[i]);
        }
        CobolRunUnit.resetThreadState();
    }

    private static Field setting(String name) throws Exception {
        Field field = CobolUtil.class.getDeclaredField(name);
        field.setAccessible(true);
        return field;
    }

    /** Calls cob_init as a subprogram does, with the environment variable set for this thread. */
    private static String initWith(String name, String value) throws Exception {
        CobolUtil.setEnv(name, value);
        return captureErr(() -> CobolUtil.cob_init(null, true));
    }

    @Test
    void initKeepsTheCommandLineArguments() {
        CobolUtil.cob_init(new String[] {"a", "b"}, false);
        assertArrayEquals(new String[] {"a", "b"}, CobolUtil.commandLineArgs);

        CobolUtil.cob_init(new String[] {"c"}, true);
        assertArrayEquals(new String[] {"a", "b"}, CobolUtil.commandLineArgs);

        CobolUtil.cob_init(null, false);
        assertEquals(0, CobolUtil.commandLineArgs.length);
        assertTrue(CobolUtil.isInitialized());
    }

    @ParameterizedTest
    @CsvSource({"2026/08/15, 2026-08-15T00:00", "2023/02/31, 2023-03-03T00:00"})
    void cobDateSetsTheExecutionDate(String value, String expected) throws Exception {
        assertEquals("", initWith("COB_DATE", value));
        assertEquals(LocalDateTime.parse(expected), CobolUtil.cobLocalTm);
        assertEquals(CobolUtil.cobLocalTm.toLocalDate(), CobolUtil.localtime().toLocalDate());
    }

    @ParameterizedTest
    @ValueSource(
            strings = {
                "2026-08-15",
                "26/8/15",
                "0000/01/01",
                "2026/13/01",
                "2026/00/01",
                "2026/01/00",
                "2026/01/32"
            })
    void invalidCobDateIsIgnored(String value) throws Exception {
        CobolUtil.cobLocalTm = null;
        assertTrue(initWith("COB_DATE", value).contains("COB_DATE format invalid"));
        assertNull(CobolUtil.cobLocalTm);
    }

    @ParameterizedTest
    @CsvSource({"yes, true", "Y, true", "no, false", "'', false"})
    void switchesOfTheRuntimeStartWithY(String value, boolean expected) throws Exception {
        for (String name : new String[] {"cob_verbose", "cob_io_assume_rewrite"}) {
            setting(name).set(null, false);
        }
        CobolUtil.nibbleCForUnsigned = false;

        initWith("COB_VERBOSE", value);
        initWith("COB_IO_ASSUME_REWRITE", value);
        initWith("COB_NIBBLE_C_UNSIGNED", value);

        assertEquals(expected, CobolUtil.cob_io_rewwrite_assumed());
        assertEquals(expected, CobolUtil.nibbleCForUnsigned);
        String output = new String(captureOut(() -> CobolUtil.verboseOutput("message")));
        assertEquals(expected ? "libcobj: message" : "", output.trim());
    }

    @ParameterizedTest
    @CsvSource({"25, 25, false", "' 0 ', 0, false", "-1, 10, true", "abc, 10, true"})
    void sequentialFileBufferSizes(String value, int expected, boolean warning) throws Exception {
        String read = initWith("COB_FILE_SEQ_READ_BUFFER_SIZE", value);
        assertEquals(expected, CobolUtil.fileSeqReadBufferSize);
        assertEquals(warning, read.contains("COB_FILE_SEQ_READ_BUFFER_SIZE format invalid"));

        String write = initWith("COB_FILE_SEQ_WRITE_BUFFER_SIZE", value);
        assertEquals(expected, CobolUtil.fileSeqWriteBufferSize);
        assertEquals(warning, write.contains("COB_FILE_SEQ_WRITE_BUFFER_SIZE format invalid"));
    }

    @ParameterizedTest
    @CsvSource({
        "INF, true, , false",
        "' inf ', true, , false",
        "100, false, 100, false",
        "0, false, 1, false", // commits every time, the same as 1
        "-5, true, , true",
        "x, true, , true"
    })
    void indexedFileCommitInterval(
            String value, boolean infinite, Integer interval, boolean warning) throws Exception {
        String message = initWith("COB_FILE_IDX_COMMIT_INTERVAL", value);

        assertEquals(infinite, CobolUtil.isFileIdxCommitIntervalInf());
        if (interval != null) {
            assertEquals(interval, CobolUtil.getFileIdxCommitInterval());
        }
        assertEquals(warning, message.contains("COB_FILE_IDX_COMMIT_INTERVAL format invalid"));
    }

    @Test
    void localtimeIsTheCurrentTimeWithoutCobDate() {
        CobolUtil.cobLocalTm = null;
        java.time.OffsetDateTime before = java.time.OffsetDateTime.now();
        java.time.OffsetDateTime actual = CobolUtil.localtime();
        assertFalse(actual.isBefore(before));
        assertFalse(actual.isAfter(java.time.OffsetDateTime.now()));
    }

    @Test
    void environmentVariablesSetByTheProgramTakePrecedence() {
        assertNull(CobolUtil.getEnv("HAGANE_TEST_UNDEFINED"));
        assertEquals(0, CobolUtil.checkEnv("HAGANE_TEST_UNDEFINED", "x"));

        CobolUtil.setEnv(alnum("HAGANE_TEST_VAR", 20), alnum("value"));

        assertEquals("value", CobolUtil.getEnv("HAGANE_TEST_VAR"));
        assertEquals(1, CobolUtil.checkEnv("HAGANE_TEST_VAR", "value"));
        assertEquals(0, CobolUtil.checkEnv("HAGANE_TEST_VAR", "other"));
        assertEquals(0, CobolUtil.checkEnv(null, "value"));
        assertEquals(0, CobolUtil.checkEnv("HAGANE_TEST_VAR", null));
    }

    @Test
    void getEnvironmentMovesTheValueOrRaisesAnException() {
        CobolUtil.setEnv("HAGANE_TEST_VAR", "abc");
        AbstractCobolField value = alnum("#####");

        CobolUtil.getEnvironment(alnum("HAGANE_TEST_VAR", 20), value);
        assertEquals("abc  ", textOf(value));
        assertEquals(0, CobolExceptionInfo.getExceptionCode());

        CobolUtil.getEnvironment(alnum("HAGANE_TEST_UNDEFINED"), value);
        assertEquals("     ", textOf(value));
        assertEquals(EC_IMP_ACCEPT, CobolExceptionInfo.getExceptionCode());
    }

    @ParameterizedTest
    @CsvSource({"1, 5, 5", "5, 1, 5", "2, 3, 5"})
    void referenceModificationWithinTheItem(int offset, long length, int size) {
        assertDoesNotThrow(() -> CobolUtil.cobCheckRefMod(offset, length, size, "X"));
        assertDoesNotThrow(
                () -> CobolUtil.cobCheckRefModNational(offset * 2 - 1, length * 2, size * 2, "X"));
        assertEquals(0, CobolRuntimeException.getExceptionCode());
    }

    @ParameterizedTest(name = "X({0}:{1}) of {2}")
    @CsvSource({
        "0, 1, 5, Offset of 'X' out of bounds: 0",
        "6, 1, 5, Offset of 'X' out of bounds: 6",
        "1, 0, 5, Length of 'X' out of bounds: 0",
        "3, 4, 5, Length of 'X' out of bounds: 4"
    })
    void referenceModificationOutsideTheItemStopsTheRun(
            int offset, long length, int size, String expected) throws Exception {
        CobolDataStorage name = new CobolDataStorage(sjis("X"));
        Body[] checks = {
            () -> CobolUtil.cobCheckRefMod(offset, length, size, "X"),
            () -> CobolUtil.cobCheckRefMod(offset, length, size, "X", 1),
            () -> CobolUtil.cobCheckRefMod(offset, length, size, sjis("X")),
            () -> CobolUtil.cobCheckRefMod(offset, length, size, sjis("X"), 1),
            () -> CobolUtil.cobCheckRefMod(offset, length, size, name, 1)
        };
        for (Body check : checks) {
            CobolRuntimeException.clearExceptionCode();
            assertEquals("libcobj: " + expected, assertStopsRun(check));
            assertEquals(EC_BOUND_REF_MOD, CobolRuntimeException.getExceptionCode());
        }
    }

    @Test
    void nationalReferenceModificationIsReportedInCharacters() throws Exception {
        // Character 3 with length 2 of a PIC N(3) item, given in bytes.
        assertEquals(
                "libcobj: Length of '項目' out of bounds: 2",
                assertStopsRun(() -> CobolUtil.cobCheckRefModNational(5, 4, 6, sjis("項目"))));
        assertEquals(
                "libcobj: Offset of 'N' out of bounds: 4",
                assertStopsRun(() -> CobolUtil.cobCheckRefModNational(7, 2, 6, "N")));
    }

    /** Asserts that the body stops the run with the code 1, and returns the error message. */
    private static String assertStopsRun(Body body) throws Exception {
        return captureErr(
                        () ->
                                assertEquals(
                                        1,
                                        assertThrows(CobolStopRunException.class, body::run)
                                                .getReturnCode()))
                .trim();
    }

    @Test
    void unallocatedBasedItemStopsTheRun() throws Exception {
        assertDoesNotThrow(() -> CobolUtil.cobCheckBased(new CobolDataStorage(1), sjis("X")));
        String message = assertStopsRun(() -> CobolUtil.cobCheckBased(null, sjis("X")));
        assertTrue(message.contains("has NULL address"), message);
    }

    @ParameterizedTest
    @CsvSource({
        "0, cob_init() has not been called",
        "1, Codegen error - Please report this",
        "2, ERROR - Recursive call of chained program",
        "3, 'Stack overflow, possible PERFORM depth exceeded'",
        "9, Unknown failure : 9"
    })
    void fatalErrorPrintsTheReasonAndStops(int error, String expected) throws Exception {
        assertEquals("libcobj: " + expected, assertStopsRun(() -> CobolUtil.fatalError(error)));
    }

    @Test
    void runtimeErrorIsPrefixedWithTheSourceLocation() throws Exception {
        CobolUtil.setLocation("prog", "prog.cob", 12, "MAIN", "P1", "MOVE");
        assertEquals(
                "prog.cob:12: libcobj: 項目", captureErr(() -> CobolUtil.runtimeError("項目")).trim());
    }

    @Test
    void setLocationRecordsTheCurrentStatement() throws Exception {
        CobolUtil.setLocation("prog", "prog.cob", 12, "MAIN", "P1", "MOVE");
        CobolUtil.setLocation("prog2", "prog.cob", 13, "SUB", "P2", null);

        assertEquals("prog2", CobolUtil.getCurrProgramId());
        assertEquals("SUB", CobolUtil.getCurrSection());
        assertEquals("P2", CobolUtil.getCurrParagraph());
        assertEquals(13, CobolUtil.getSourceLine());
        assertEquals("MOVE", CobolUtil.getSourceStatement(), "null keeps the last statement");
    }

    @Test
    void readyTraceWritesEachStatement() throws Exception {
        CobolUtil.readyTrace();
        String traced =
                captureErr(
                        () -> {
                            CobolUtil.setLocation("prog", "prog.cob", 12, null, null, "MOVE");
                            CobolUtil.setLocation("prog", "prog.cob", 13, null, null, null);
                        });
        CobolUtil.resetTrace();

        String[] lines = traced.split("\\R");
        assertEquals(2, lines.length);
        assertEquals("PROGRAM-ID: prog \tLine: 12 \tStatement: MOVE", lines[0]);
        assertEquals("PROGRAM-ID: prog \tLine: 13 \tStatement: Unknown", lines[1]);
        assertEquals(
                "", captureErr(() -> CobolUtil.setLocation("p", "p.cob", 1, null, null, "ADD")));
    }

    @Test
    void switchesAreSetOnAndOff() {
        CobolUtil.setSwitch(3, 1);
        assertTrue(CobolUtil.getSwitch(3));
        CobolUtil.setSwitch(3, 2);
        assertTrue(CobolUtil.getSwitch(3), "only 0 and 1 change a switch");
        CobolUtil.setSwitch(3, 0);
        assertFalse(CobolUtil.getSwitch(3));
    }

    @Test
    void errorOnExitFlagIsKept() {
        assertFalse(CobolUtil.getErrorOnExitFlag());
        CobolUtil.setErrorOnExitFlag(true);
        assertTrue(CobolUtil.getErrorOnExitFlag());
    }

    @ParameterizedTest
    @CsvSource({"abc, abd, -1", "abd, abc, 1", "abc, abc, 0", "a--, あ-, -1"})
    void alphanumericComparisonIsUnsigned(String left, String right, int expected) {
        assertEquals(
                expected,
                Integer.signum(CobolUtil.alnumCmps(storage(left), storage(right), 3, null)));
    }

    @Test
    void alphanumericComparisonUsesTheCollatingSequence() {
        byte[] reversed = new byte[256];
        for (int i = 0; i < 128; i++) {
            reversed[i] = (byte) (127 - i);
        }
        CobolDataStorage sequence = new CobolDataStorage(reversed);

        assertTrue(CobolUtil.alnumCmps(storage("ab"), storage("ac"), 2, sequence) > 0);
        assertTrue(CobolUtil.alnumCmps(storage("b"), storage("a"), 1, sequence) < 0);
        assertEquals(0, CobolUtil.alnumCmps(storage("ab"), storage("ac"), 1, sequence));
    }

    @ParameterizedTest
    @CsvSource({"あい, あう, -1", "亜, あ, 1", "あい, あい, 0"})
    void nationalComparisonIsByCharacterCode(String left, String right, int expected) {
        int size = sjis(left).length;
        assertEquals(
                expected,
                Integer.signum(CobolUtil.nationalCmps(storage(left), storage(right), size, null)));
    }

    private static CobolDataStorage storage(String value) {
        return new CobolDataStorage(sjis(value));
    }

    @Test
    void chainSetUpCopiesTheArgumentPaddedWithSpaces() {
        CobolUtil.commandLineArgs = new String[] {"ab", "日本語"};
        CobolDataStorage data = storage("######");

        CobolUtil.chainSetUp(data, 1, 5);
        assertArrayEquals(sjis("ab   #"), data.getData());
        assertEquals(2, CobolCallParams.get());

        CobolUtil.chainSetUp(data, 2, 4);
        assertArrayEquals(sjis("日本 #"), data.getData());

        CobolUtil.chainSetUp(data, 3, 6);
        assertArrayEquals(sjis("      "), data.getData(), "the argument is missing");

        CobolUtil.commandLineArgs = null;
        CobolUtil.chainSetUp(data, 1, 6);
        assertEquals(0, CobolCallParams.get());
    }

    @Test
    void literalsAreConvertedToShiftJis() {
        assertArrayEquals(
                new byte[] {'a', (byte) 0x82, (byte) 0xA0}, CobolUtil.stringToBytes("aあ"));
        assertArrayEquals(new byte[] {1, 2}, CobolUtil.toBytes((byte) 1, (byte) 2));
    }
}
