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
package org.haganecobol.libcobj.termio;

import static org.haganecobol.libcobj.common.RuntimeTestSupport.*;
import static org.junit.jupiter.api.Assertions.*;

import java.io.ByteArrayInputStream;
import java.io.InputStream;
import java.lang.reflect.Field;
import java.nio.charset.StandardCharsets;
import java.time.LocalDate;
import java.time.LocalDateTime;
import org.haganecobol.libcobj.common.CobolEncoding;
import org.haganecobol.libcobj.common.CobolRunUnit;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.data.CobolFieldAttribute;
import org.haganecobol.libcobj.data.CobolFieldFactory;
import org.haganecobol.libcobj.exceptions.CobolExceptionInfo;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.EnumSource;

/** The ACCEPT and DISPLAY statements. */
class CobolTerminalTest {

    private static final int EC_IMP_ACCEPT = 0x0601;
    private static final int EC_IMP_DISPLAY = 0x0602;

    private InputStream savedIn;
    private Object savedScanner;
    private CobolEncoding savedEncoding;
    private LocalDateTime savedLocalTime;
    private String[] savedArgs;

    @BeforeEach
    void setUp() throws Exception {
        CobolUtil.ensureInitialized();
        CobolRunUnit.resetThreadState();
        pushModule("prog");
        savedIn = System.in;
        savedScanner = scanner().get(null);
        savedEncoding = CobolUtil.terminalEncoding;
        savedLocalTime = CobolUtil.cobLocalTm;
        savedArgs = CobolUtil.commandLineArgs;
        CobolUtil.terminalEncoding = CobolEncoding.SHIFT_JIS;
    }

    @AfterEach
    void tearDown() throws Exception {
        System.setIn(savedIn);
        scanner().set(null, savedScanner);
        CobolUtil.terminalEncoding = savedEncoding;
        CobolUtil.cobLocalTm = savedLocalTime;
        CobolUtil.commandLineArgs = savedArgs;
        CobolRunUnit.resetThreadState();
    }

    /** ACCEPT keeps the scanner of the first standard input for the life of the process. */
    private static Field scanner() throws Exception {
        Field field = CobolTerminal.class.getDeclaredField("scan");
        field.setAccessible(true);
        return field;
    }

    private static void typeLines(byte[] input) throws Exception {
        scanner().set(null, null);
        System.setIn(new ByteArrayInputStream(input));
    }

    private static byte[] withNewline(String text) {
        return sjis(text + System.lineSeparator());
    }

    // DISPLAY

    @Test
    void displayWritesTheFieldsWithoutSeparators() throws Exception {
        assertArrayEquals(
                withNewline("ab 項目005"),
                captureOut(
                        () ->
                                CobolTerminal.display(
                                        true,
                                        true,
                                        alnum("ab", 3),
                                        national("項目"),
                                        unsigned(5, 3))));
        assertArrayEquals(
                sjis("x"), captureOut(() -> CobolTerminal.display(true, false, alnum("x"))));
        assertArrayEquals(
                withNewline("x"), captureOut(() -> CobolTerminal.display(0, 1, 1, alnum("x"))));
        assertArrayEquals(sjis("x"), captureOut(() -> CobolTerminal.display(0, 0, 1, alnum("x"))));
    }

    @Test
    void displayUponSyserrWritesToTheStandardError() throws Exception {
        assertEquals("e1", captureErr(() -> CobolTerminal.display(false, false, alnum("e1"))));
        assertEquals("e2", captureErr(() -> CobolTerminal.display(1, 0, 1, alnum("e2"))));
    }

    @Test
    void displayOfPartOfAnItem() throws Exception {
        AbstractCobolField part =
                CobolFieldFactory.makeCobolField(
                        2,
                        new CobolDataStorage(sjis("abcdef"), 2),
                        new CobolFieldAttribute(
                                CobolFieldAttribute.COB_TYPE_ALPHANUMERIC, 0, 0, 0, null));
        assertArrayEquals(sjis("cd"), captureOut(() -> CobolTerminal.display(true, false, part)));
    }

    @Test
    void displayConvertsToTheEncodingOfTheTerminal() throws Exception {
        CobolUtil.terminalEncoding = CobolEncoding.UTF8;
        assertArrayEquals(
                "日本ｱ".getBytes(StandardCharsets.UTF_8),
                captureOut(() -> CobolTerminal.display(true, false, alnum("日本ｱ"))));
    }

    @Test
    void displayOfBinaryItemShowsAllDigits() throws Exception {
        AbstractCobolField binary =
                CobolFieldFactory.makeCobolField(
                        4,
                        new CobolDataStorage(4),
                        new CobolFieldAttribute(
                                CobolFieldAttribute.COB_TYPE_NUMERIC_BINARY, 8, 0, 0, null));
        binary.setInt(108);
        assertArrayEquals(
                sjis("00000108"), captureOut(() -> CobolTerminal.display(true, false, binary)));
    }

    // ACCEPT

    @ParameterizedTest
    @EnumSource(CobolEncoding.class)
    void acceptReadsALineInTheEncodingOfTheTerminal(CobolEncoding encoding) throws Exception {
        CobolUtil.terminalEncoding = encoding;
        String input = "日本 x\nabcdefghij\n\n";
        typeLines(
                encoding == CobolEncoding.UTF8
                        ? input.getBytes(StandardCharsets.UTF_8)
                        : sjis(input));
        AbstractCobolField field = alnum("########");

        CobolTerminal.accept(field);
        assertEquals("日本 x  ", textOf(field));
        CobolTerminal.accept(field);
        assertEquals("abcdefgh", textOf(field));
        CobolTerminal.accept(field);
        assertEquals("        ", textOf(field));
    }

    @Test
    void acceptOfANumericItem() throws Exception {
        typeLines(sjis("42\n12345\n"));
        AbstractCobolField field = unsigned(0, 3);

        CobolTerminal.accept(field);
        assertEquals(42, field.getInt());
        CobolTerminal.accept(field);
        assertEquals("123", textOf(field), "characters beyond the item are discarded");
    }

    @Test
    void acceptAtTheEndOfTheInputKeepsTheItem() throws Exception {
        typeLines(new byte[0]);
        AbstractCobolField field = alnum("keep");

        captureErr(() -> CobolTerminal.accept(field));

        assertEquals("keep", textOf(field));
    }

    @Test
    void acceptDateAndDayUseTheExecutionDate() {
        CobolUtil.cobLocalTm = LocalDateTime.of(2026, 2, 7, 0, 0); // Saturday
        AbstractCobolField date = unsigned(0, 6);
        AbstractCobolField date8 = unsigned(0, 8);
        AbstractCobolField day = unsigned(0, 5);
        AbstractCobolField day7 = unsigned(0, 7);
        AbstractCobolField dayOfWeek = unsigned(0, 1);

        CobolTerminal.acceptDate(date);
        CobolTerminal.acceptDate_yyyymmdd(date8);
        CobolTerminal.acceptDay(day);
        CobolTerminal.acceptDay_yyyyddd(day7);
        CobolTerminal.acceptDayOfWeek(dayOfWeek);

        assertEquals("260207", textOf(date));
        assertEquals("20260207", textOf(date8));
        assertEquals("26038", textOf(day));
        assertEquals("2026038", textOf(day7));
        assertEquals("6", textOf(dayOfWeek));
    }

    @Test
    void acceptDateIsTodayByDefault() {
        CobolUtil.cobLocalTm = null;
        AbstractCobolField date = unsigned(0, 8);

        int before = basicDate();
        CobolTerminal.acceptDate_yyyymmdd(date);
        int after = basicDate();

        assertTrue(before <= date.getInt() && date.getInt() <= after, textOf(date));
    }

    private static int basicDate() {
        LocalDate today = LocalDate.now();
        return today.getYear() * 10000 + today.getMonthValue() * 100 + today.getDayOfMonth();
    }

    @Test
    void acceptTimeHasHundredthsOfASecond() {
        AbstractCobolField time = alnum("", 8);
        CobolTerminal.acceptTime(time);
        assertTrue(textOf(time).matches("([01][0-9]|2[0-3])[0-5][0-9][0-5][0-9][0-9]{2}"));
    }

    // Environment variables

    @Test
    void environmentVariableIsSelectedByNameAndThenSet() {
        AbstractCobolField value = alnum("####");

        CobolTerminal.displayEnvironment(alnum("HAGANE_TEST_VAR", 20));
        CobolTerminal.acceptEnvironment(value);
        assertEquals("    ", textOf(value));
        assertEquals(EC_IMP_ACCEPT, CobolExceptionInfo.getExceptionCode());
        CobolExceptionInfo.resetThreadState();

        CobolTerminal.displayEnvValue(alnum("RXW"));
        CobolTerminal.acceptEnvironment(value);
        assertEquals("RXW ", textOf(value));
        assertEquals("RXW", CobolUtil.getEnv("HAGANE_TEST_VAR"));
        assertEquals(0, CobolExceptionInfo.getExceptionCode());
    }

    @Test
    void environmentVariableWithoutANameIsAnError() {
        AbstractCobolField value = alnum("####");

        CobolTerminal.acceptEnvironment(value);
        assertEquals("    ", textOf(value));
        assertEquals(EC_IMP_ACCEPT, CobolExceptionInfo.getExceptionCode());

        CobolTerminal.displayEnvValue(alnum("x"));
        assertEquals(EC_IMP_DISPLAY, CobolExceptionInfo.getExceptionCode());

        CobolExceptionInfo.resetThreadState();
        CobolTerminal.displayEnvironment(alnum("   "));
        CobolTerminal.displayEnvValue(alnum("x"));
        assertEquals(EC_IMP_DISPLAY, CobolExceptionInfo.getExceptionCode());
    }

    // Command line

    @Test
    void commandLineIsJoinedWithSpacesUnlessReplaced() {
        CobolUtil.commandLineArgs = new String[] {"ab", "c"};
        AbstractCobolField line = alnum("######");

        CobolTerminal.acceptCommandLine(line);
        assertEquals("ab c  ", textOf(line));

        CobolTerminal.displayCommandLine(alnum("new"));
        CobolTerminal.acceptCommandLine(line);
        assertEquals("new   ", textOf(line));
    }

    @Test
    void argumentsAreReadInOrder() {
        CobolUtil.commandLineArgs = new String[] {"first", "2nd"};
        AbstractCobolField count = unsigned(0, 4);
        AbstractCobolField value = alnum("#####");

        CobolTerminal.acceptArgNumber(count);
        assertEquals("0002", textOf(count));

        CobolTerminal.acceptArgValue(value);
        assertEquals("first", textOf(value));
        CobolTerminal.acceptArgValue(value);
        assertEquals("2nd  ", textOf(value));
        assertEquals(0, CobolExceptionInfo.getExceptionCode());

        CobolTerminal.acceptArgValue(value);
        assertEquals("2nd  ", textOf(value));
        assertEquals(EC_IMP_ACCEPT, CobolExceptionInfo.getExceptionCode());
    }

    @ParameterizedTest
    @CsvSource({"1, a, 0", "3, c, 0", "4, a, 602"})
    void argumentIsSelectedByNumber(int number, String expected, String exceptionCode) {
        CobolUtil.commandLineArgs = new String[] {"a", "b", "c"};
        AbstractCobolField value = alnum("#");

        CobolTerminal.displayArgNumber(unsigned(number, 2));
        assertEquals(Integer.parseInt(exceptionCode, 16), CobolExceptionInfo.getExceptionCode());

        CobolTerminal.acceptArgValue(value);
        assertEquals(expected, textOf(value));
    }
}
