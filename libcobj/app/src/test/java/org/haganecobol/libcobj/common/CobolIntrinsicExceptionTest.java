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

import java.nio.file.Path;
import org.haganecobol.libcobj.exceptions.CobolExceptionId;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.file.CobolFile;
import org.haganecobol.libcobj.file.CobolFileFactory;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

/** The EXCEPTION-* intrinsic functions, which report the last exception. */
class CobolIntrinsicExceptionTest {

    private static final String BLANK_31 = "                               ";

    @TempDir Path tempDir;

    @BeforeEach
    void setUp() {
        CobolUtil.ensureInitialized();
        CobolRunUnit.resetThreadState();
        pushModule("prog").flag_filename_mapping = 0;
    }

    @AfterEach
    void tearDown() {
        CobolRunUnit.resetThreadState();
    }

    private static void raise(String section, String paragraph, String statement) {
        CobolUtil.setLocation("prog", "prog.cob", 18, section, paragraph, statement);
        CobolRuntimeException.setException(CobolExceptionId.COB_EC_SIZE_ZERO_DIVIDE);
    }

    private static String location() {
        return textOf(CobolIntrinsic.funcExceptionLocation());
    }

    @Test
    void functionsAreBlankWithoutException() {
        assertEquals("00", textOf(CobolIntrinsic.funcExceptionFile()));
        assertEquals(" ", location());
        assertEquals(BLANK_31, textOf(CobolIntrinsic.funcExceptionStatement()));
        assertEquals(BLANK_31, textOf(CobolIntrinsic.funcExceptionStatus()));
    }

    @Test
    void statusAndStatementDescribeTheException() {
        raise("A00-MAIN", "A00", "DIVIDE");

        assertEquals(
                "EC-SIZE-ZERO-DIVIDE            ", textOf(CobolIntrinsic.funcExceptionStatus()));
        assertEquals(
                "DIVIDE                         ", textOf(CobolIntrinsic.funcExceptionStatement()));
    }

    @Test
    void statementIsBlankWhenItIsUnknown() {
        raise("A00-MAIN", "A00", null);
        assertEquals(BLANK_31, textOf(CobolIntrinsic.funcExceptionStatement()));
    }

    @Test
    void statusOfAnUnknownExceptionCodeIsExceptionObject() {
        CobolRuntimeException.setExceptionCode(0x7777);
        assertEquals(
                "EXCEPTION-OBJECT               ", textOf(CobolIntrinsic.funcExceptionStatus()));
    }

    @Test
    void locationNamesTheParagraphSectionAndLine() {
        raise("A00-MAIN", "A00", "DIVIDE");
        assertEquals("prog; A00 OF A00-MAIN; 18", location());

        raise("A00-MAIN", null, "DIVIDE");
        assertEquals("prog; A00-MAIN; 18", location());

        raise(null, "A00", "DIVIDE");
        assertEquals("prog; A00; 18", location());

        raise(null, null, "DIVIDE");
        assertEquals("prog; ; 18", location());
    }

    @Test
    void fileIsNotReportedForAnExceptionOfAnotherCategory() {
        raise("A00-MAIN", "A00", "DIVIDE");
        assertEquals("00", textOf(CobolIntrinsic.funcExceptionFile()));
    }

    @Test
    void fileReportsTheStatusAndNameOfTheFailedFile() {
        CobolFile file =
                CobolFileFactory.makeCobolFileInstance(
                        "TEST-FILE",
                        new byte[4],
                        alnum(tempDir.resolve("NOTEXIST").toString()),
                        alnum("", 4),
                        null,
                        4,
                        4,
                        0,
                        null,
                        (char) CobolFile.COB_ORG_SEQUENTIAL,
                        (char) CobolFile.COB_ACCESS_SEQUENTIAL,
                        (char) 0,
                        (char) CobolFile.COB_OPEN_CLOSED,
                        false,
                        (char) 0,
                        (char) 0,
                        false,
                        false,
                        false,
                        (char) 0,
                        false,
                        (char) 0,
                        false,
                        false,
                        (char) 0);

        file.open(CobolFile.COB_OPEN_INPUT, 0, null);

        assertEquals("35TEST-FILE", textOf(CobolIntrinsic.funcExceptionFile()));
        assertEquals(
                "EC-I-O-PERMANENT-ERROR         ", textOf(CobolIntrinsic.funcExceptionStatus()));
    }
}
