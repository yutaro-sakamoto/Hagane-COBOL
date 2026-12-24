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
package org.haganecobol.libcobj.call;

import static org.haganecobol.libcobj.common.RuntimeTestSupport.*;
import static org.junit.jupiter.api.Assertions.*;

import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.stream.Stream;
import org.haganecobol.libcobj.common.CobolModule;
import org.haganecobol.libcobj.common.CobolRunUnit;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.data.CobolFieldAttribute;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.MethodSource;

/** System routines called with fields, and the routines that use the CALL parameters. */
class CobolSystemRoutineParameterTest {

    private CobolModule module;

    @BeforeEach
    void setUp() {
        CobolUtil.ensureInitialized();
        CobolRunUnit.resetThreadState();
        module = pushModule("prog");
    }

    @AfterEach
    void tearDown() {
        CobolRunUnit.resetThreadState();
    }

    /** A bitwise routine, called with each combination of storages and fields. */
    private interface Routine {
        void call(Object first, Object second);
    }

    private static CobolDataStorage s(Object operand) {
        return (CobolDataStorage) operand;
    }

    private static AbstractCobolField f(Object operand) {
        return (AbstractCobolField) operand;
    }

    static Stream<Arguments> bitwiseRoutines() {
        // Every combination of two bits: 0011 and 0101.
        return Stream.of(
                routine(
                        "CBL_AND",
                        0b0001,
                        (a, b) -> CobolSystemRoutine.CBL_AND(f(a), s(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_AND(s(a), f(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_AND(f(a), f(b), 1)),
                routine(
                        "CBL_OR",
                        0b0111,
                        (a, b) -> CobolSystemRoutine.CBL_OR(f(a), s(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_OR(s(a), f(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_OR(f(a), f(b), 1)),
                routine(
                        "CBL_NOR",
                        0b1111_1000,
                        (a, b) -> CobolSystemRoutine.CBL_NOR(f(a), s(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_NOR(s(a), f(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_NOR(f(a), f(b), 1)),
                routine(
                        "CBL_XOR",
                        0b0110,
                        (a, b) -> CobolSystemRoutine.CBL_XOR(f(a), s(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_XOR(s(a), f(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_XOR(f(a), f(b), 1)),
                routine(
                        "CBL_NIMP",
                        0b0010,
                        (a, b) -> CobolSystemRoutine.CBL_NIMP(f(a), s(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_NIMP(s(a), f(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_NIMP(f(a), f(b), 1)),
                routine(
                        "CBL_EQ",
                        0b1111_1001,
                        (a, b) -> CobolSystemRoutine.CBL_EQ(f(a), s(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_EQ(s(a), f(b), 1),
                        (a, b) -> CobolSystemRoutine.CBL_EQ(f(a), f(b), 1)));
    }

    private static Arguments routine(
            String name, int expected, Routine fieldFirst, Routine fieldSecond, Routine fields) {
        return Arguments.of(name, expected, fieldFirst, fieldSecond, fields);
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("bitwiseRoutines")
    void bitwiseRoutineStoresTheResultInTheSecondOperand(
            String name, int expected, Routine fieldFirst, Routine fieldSecond, Routine fields) {
        AbstractCobolField a = bytes(0b0011);

        CobolDataStorage storage = bytes(0b0101).getDataStorage();
        fieldFirst.call(a, storage);
        assertEquals((byte) expected, storage.getByte(0));

        AbstractCobolField field = bytes(0b0101);
        fieldSecond.call(a.getDataStorage(), field);
        assertEquals((byte) expected, field.getDataStorage().getByte(0));

        field = bytes(0b0101);
        fields.call(a, field);
        assertEquals((byte) expected, field.getDataStorage().getByte(0));
        assertEquals(0b0011, a.getDataStorage().getByte(0));
    }

    private static AbstractCobolField bytes(int... values) {
        byte[] data = new byte[values.length];
        for (int i = 0; i < values.length; i++) {
            data[i] = (byte) values[i];
        }
        return field(CobolFieldAttribute.COB_TYPE_ALPHANUMERIC, data);
    }

    @Test
    void singleOperandRoutinesChangeTheField() {
        AbstractCobolField bits = bytes(0x0F, 0x0F);
        assertEquals(0, CobolSystemRoutine.CBL_NOT(bits, 1));
        assertArrayEquals(new byte[] {(byte) 0xF0, 0x0F}, bytesOf(bits));

        AbstractCobolField text = alnum("AbC");
        assertEquals(0, CobolSystemRoutine.CBL_TOUPPER(text, 2));
        assertEquals("ABC", textOf(text));
        assertEquals(0, CobolSystemRoutine.CBL_TOLOWER(text, 2));
        assertEquals("abC", textOf(text));
    }

    @Test
    void xf5UnpacksTheBitsOfAByte() {
        byte[] expected = {1, 0, 1, 1, 0, 0, 0, 1};

        AbstractCobolField unpacked = alnum("", 8);
        CobolSystemRoutine.CBL_XF5(bytes(0b1011_0001), unpacked);
        assertArrayEquals(expected, bytesOf(unpacked));

        unpacked = alnum("", 8);
        CobolSystemRoutine.CBL_XF5(bytes(0b1011_0001).getDataStorage(), unpacked);
        assertArrayEquals(expected, bytesOf(unpacked));

        unpacked = alnum("", 8);
        CobolSystemRoutine.CBL_XF5(bytes(0b1011_0001), unpacked.getDataStorage());
        assertArrayEquals(expected, bytesOf(unpacked));
    }

    @Test
    void x91LeavesASwitchUnchangedForOtherValues() {
        CobolUtil.setSwitch(1, 1);
        CobolDataStorage result = new CobolDataStorage(1);
        CobolDataStorage states = bytes(1, 9, 0, 0, 0, 0, 0, 1).getDataStorage();

        CobolSystemRoutine.CBL_X91(result, bytes(11).getDataStorage(), states);

        assertEquals(0, result.getByte(0));
        CobolDataStorage actual = new CobolDataStorage(8);
        CobolSystemRoutine.CBL_X91(result, bytes(12).getDataStorage(), actual);
        assertArrayEquals(new byte[] {1, 1, 0, 0, 0, 0, 0, 1}, actual.getData());
    }

    @Test
    void sleepReturnsImmediatelyForZeroOrOmittedSeconds() {
        module.setParameters(unsigned(0, 1));
        assertEquals(0, CobolSystemRoutine.C$SLEEP(null));
        module.setParameters();
        assertEquals(0, CobolSystemRoutine.C$SLEEP(null));
        module.setParameters((AbstractCobolField) null);
        assertEquals(0, CobolSystemRoutine.C$SLEEP(null));
    }

    @Test
    void nanosleepWaitsForTheGivenTime() throws Exception {
        AbstractCobolField time = unsigned(2_000_000, 9);
        module.setParameters(time);

        long start = System.nanoTime();
        // It prints the argument, probably a leftover of debugging: the output is not asserted.
        captureOut(() -> assertEquals(0, CobolSystemRoutine.CBL_OC_NANOSLEEP(time)));
        assertTrue(System.nanoTime() - start >= 2_000_000);

        module.setParameters((AbstractCobolField) null);
        assertEquals(0, CobolSystemRoutine.CBL_OC_NANOSLEEP(time.getDataStorage()));
    }

    @Test
    void systemRequiresACommand() throws Exception {
        CobolDataStorage command = new CobolDataStorage(sjis("true"));

        module.setParameters();
        assertTrue(assertStopsRun(command).contains("size of the paramater is not specified"));
        module.setParameters((AbstractCobolField) null);
        assertTrue(assertStopsRun(command).contains("size of the paramater is not specified"));
        module.setParameters(alnum(""));
        assertTrue(assertStopsRun(command).contains("less than 1"));
    }

    private static String assertStopsRun(CobolDataStorage command) throws Exception {
        return captureErr(
                () ->
                        assertEquals(
                                1,
                                assertThrows(
                                                CobolStopRunException.class,
                                                () -> CobolSystemRoutine.SYSTEM(command))
                                        .getReturnCode()));
    }

    @Test
    void calledByReturnsTheCallingProgram() {
        CobolModule callee = pushModule("sub");
        AbstractCobolField name = alnum("", 4);
        callee.setParameters(name);

        assertEquals(1, CobolSystemRoutine.calledBy(name.getDataStorage()));
        assertEquals("prog", textOf(name));
    }

    private int listDirectory(AbstractCobolField... parameters) {
        module.setParameters(parameters);
        return CobolSystemRoutine.listDir();
    }

    private List<String> listNames(String directory) {
        AbstractCobolField handle = unsigned(0, 4);
        assertEquals(0, listDirectory(unsigned(1, 1), alnum(directory), handle));
        List<String> names = new ArrayList<>();
        AbstractCobolField name = alnum("", 10);
        while (listDirectory(unsigned(2, 1), handle, name) == 0) {
            names.add(textOf(name));
        }
        assertEquals("          ", textOf(name), "cleared at the end of the list");
        assertEquals(0, listDirectory(unsigned(3, 1), handle));
        assertEquals(-1, listDirectory(unsigned(2, 1), handle, name), "already closed");
        return names;
    }

    @Test
    void listDirectoryReturnsTheSortedNames(@TempDir Path directory) throws Exception {
        for (String name : new String[] {"b.txt", "a.txt", "long-file-name.txt"}) {
            Files.createFile(directory.resolve(name));
        }

        assertEquals(
                Arrays.asList(".         ", "..        ", "a.txt     ", "b.txt     ", "long-file-"),
                listNames(directory.toString()));
    }

    @Test
    void listDirectoryAcceptsAQuotedPathWithSpaces(@TempDir Path directory) throws Exception {
        Path target = Files.createDirectories(directory.resolve("my dir"));
        Files.createFile(target.resolve("x"));

        assertEquals(
                Arrays.asList(".         ", "..        ", "x         "),
                listNames("'" + target + "'   "));
        assertEquals(
                -1,
                listDirectory(unsigned(1, 1), alnum(target + "  "), unsigned(0, 4)),
                "an unquoted path ends at the space");
    }

    @Test
    void listDirectoryRejectsInvalidParameters(@TempDir Path directory) {
        AbstractCobolField path = alnum(directory.resolve("missing").toString());
        AbstractCobolField handle = unsigned(0, 4);

        assertEquals(-1, listDirectory());
        assertEquals(-1, listDirectory((AbstractCobolField) null));
        assertEquals(-1, listDirectory(unsigned(1, 1), path));
        assertEquals(-1, listDirectory(unsigned(2, 1), handle));
        assertEquals(-1, listDirectory(unsigned(3, 1)));
        assertEquals(-1, listDirectory(unsigned(9, 1), path, handle));
        assertEquals(-1, listDirectory(unsigned(1, 1), path, handle), "no such directory");
        module.cob_procedure_parameters = null;
        assertEquals(-1, CobolSystemRoutine.listDir());
    }
}
