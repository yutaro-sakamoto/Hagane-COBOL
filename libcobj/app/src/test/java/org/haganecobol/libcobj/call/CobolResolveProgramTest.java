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

import java.io.File;
import java.lang.reflect.Field;
import java.util.List;
import org.haganecobol.libcobj.common.CobolRunUnit;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.exceptions.CobolExceptionId;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;

/** Resolution of the program named in a CALL statement, and CANCEL. */
class CobolResolveProgramTest {

    private static final String PACKAGE = "org.haganecobol.libcobj.call";
    private static final String PREFIX = "CobolResolveProgramTest$";

    /** Stands in for a generated program. */
    public static class Prog implements CobolRunnable {
        int cancelCount = 0;
        boolean active = false;

        @Override
        public int run(CobolDataStorage... storages) {
            return 0;
        }

        @Override
        public void cancel() {
            cancelCount++;
        }

        @Override
        public boolean isActive() {
            return active;
        }
    }

    public static class Other extends Prog {}

    /** PROGRAM-ID. HY-PHEN. */
    @SuppressWarnings("PMD.ClassNamingConventions")
    public static class HY__PHEN extends Prog {}

    @BeforeEach
    void setUp() {
        CobolUtil.ensureInitialized();
        CobolRunUnit.resetThreadState();
    }

    @AfterEach
    void tearDown() {
        CobolRunUnit.resetThreadState();
    }

    private static Prog resolve(String name) {
        return (Prog) CobolResolve.resolve(PACKAGE, PREFIX + name);
    }

    @Test
    void programIsLoadedOncePerRunUnit() {
        CobolRunnable program = resolve("Prog");

        assertInstanceOf(Prog.class, program);
        assertSame(program, resolve("Prog"));
        assertSame(program, CobolResolve.resolve(PACKAGE, alnum(PREFIX + "Prog", 40)));
        assertSame(program, CobolResolve.resolve(PACKAGE, alnum(PREFIX + "Prog", 40), null));
        assertSame(program, CobolResolve.resolve(PACKAGE, PREFIX + "Prog", null));

        CobolRunUnit.resetThreadState();
        assertNotSame(program, resolve("Prog"));
    }

    @Test
    void programWithoutPackage() {
        assertInstanceOf(Prog.class, CobolResolve.resolve(null, PACKAGE + "." + PREFIX + "Prog"));
    }

    @Test
    void programAlreadyResolvedByTheCallerIsReturned() {
        CobolRunnable program = new Prog();
        assertSame(program, CobolResolve.resolve(PACKAGE, alnum("X"), program));
    }

    @Test
    void hyphenInTheProgramNameIsConverted() {
        assertInstanceOf(HY__PHEN.class, resolve("HY-PHEN"));
    }

    @Test
    void programNameStartingWithADigitIsPrefixed() {
        CobolRuntimeException e =
                assertThrows(
                        CobolRuntimeException.class, () -> CobolResolve.resolve(PACKAGE, "1A-B"));
        assertTrue(e.getMessage().endsWith("Program not found: _1A__B"), e.getMessage());
    }

    @ParameterizedTest
    @ValueSource(strings = {"NoSuchProgram", "a..b", "a/b", "a\\b", "CobolRunnable"})
    void unknownProgramRaisesProgramNotFound(String name) {
        CobolRuntimeException e =
                assertThrows(
                        CobolRuntimeException.class, () -> CobolResolve.resolve(PACKAGE, name));
        assertEquals(
                CobolExceptionId.COB_EC_PROGRAM_NOT_FOUND + " : Program not found: " + name,
                e.getMessage());
    }

    @ParameterizedTest
    @ValueSource(strings = {"java.lang.Object", "javax.crypto.Cipher", "jdk.X", "sun.X"})
    void classesOfTheJavaRuntimeCannotBeCalled(String name) {
        assertThrows(CobolRuntimeException.class, () -> CobolResolve.resolve(null, name));
    }

    @Test
    void cancelOfAnActiveProgramIsIgnored() {
        Prog program = resolve("Prog");
        program.active = true;
        CobolResolve.cancel(PREFIX + "Prog");
        assertEquals(0, program.cancelCount);

        program.active = false;
        CobolResolve.cancel(PREFIX + "Prog");
        assertEquals(1, program.cancelCount);
        CobolResolve.cancel(alnum(PREFIX + "Prog"));
        assertEquals(2, program.cancelCount);
        CobolResolve.cancel("NoSuchProgram");
        assertEquals(2, program.cancelCount);
    }

    @Test
    void cancelStatementConvertsTheProgramName() throws Exception {
        Prog program = resolve("HY-PHEN");

        CobolResolve.fieldCancel(alnum(PREFIX + "HY-PHEN", 40));
        CobolResolve.cobCancel("NoSuchProgram");

        assertEquals(1, program.cancelCount);
    }

    @ParameterizedTest
    @ValueSource(strings = {"", "   "})
    void cancelOfABlankNameStopsTheRun(String name) {
        CobolStopRunException e =
                assertThrows(
                        CobolStopRunException.class, () -> CobolResolve.fieldCancel(alnum(name)));
        assertEquals(1, e.getReturnCode());
        assertThrows(CobolStopRunException.class, () -> CobolResolve.cobCancel(null));
    }

    @Test
    void cancelAllCancelsTheProgramsCalledFromTheCurrentOne() {
        Prog child = resolve("Prog");
        Prog sibling = resolve("Other");
        Prog grandchild = resolve("HY-PHEN");
        CobolResolve.pushCallStackList("main");
        CobolResolve.pushCallStackList(PREFIX + "Prog");
        CobolResolve.pushCallStackList(PREFIX + "HY-PHEN");
        CobolResolve.popCallStackList();
        CobolResolve.popCallStackList();
        CobolResolve.pushCallStackList(PREFIX + "Other");
        CobolResolve.popCallStackList();

        CobolResolve.cancelAll();
        assertEquals(1, child.cancelCount);
        assertEquals(1, sibling.cancelCount);
        assertEquals(1, grandchild.cancelCount);

        CobolResolve.cancelAll();
        assertEquals(1, child.cancelCount, "the list has been cleared");
    }

    @Test
    void cancelAllWithoutACallStackIsAnError() {
        CobolRuntimeException e =
                assertThrows(CobolRuntimeException.class, CobolResolve::cancelAll);
        assertTrue(e.getMessage().startsWith(CobolRuntimeException.COBOL_FATAL_ERROR + " : "));
    }

    @Test
    void environmentVariablesControlTheSearch() throws Exception {
        CobolUtil.setEnv("COB_PACKAGE_PATH", "no.such" + File.pathSeparator + PACKAGE);
        CobolUtil.setEnv("COB_LIBRARY_PATH", "lib");
        try {
            CobolResolve.cobolInitCall();
            assertInstanceOf(Prog.class, CobolResolve.resolve(null, PREFIX + "Prog"));

            CobolUtil.setEnv("COB_LOAD_CASE", "upper");
            CobolResolve.cobolInitCall();
            assertNotFound("abc-d", "ABC__D");
            CobolUtil.setEnv("COB_LOAD_CASE", "Lower");
            CobolResolve.cobolInitCall();
            assertNotFound("ABC-d", "abc__d");
        } finally {
            // The settings are shared by the process, and there is no method to clear them.
            staticField("name_convert").set(null, 0);
            ((List<?>) staticField("resolve_paths").get(null)).clear();
            ((List<?>) staticField("package_paths").get(null)).clear();
        }
    }

    private static void assertNotFound(String name, String converted) {
        CobolRuntimeException e =
                assertThrows(CobolRuntimeException.class, () -> CobolResolve.resolve(null, name));
        assertTrue(e.getMessage().endsWith(": " + converted), e.getMessage());
    }

    private static Field staticField(String name) throws Exception {
        Field field = CobolResolve.class.getDeclaredField(name);
        field.setAccessible(true);
        return field;
    }
}
