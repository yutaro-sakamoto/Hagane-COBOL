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

import java.time.LocalDateTime;
import java.time.OffsetDateTime;
import java.time.format.DateTimeFormatter;
import java.util.Locale;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;

/** Intrinsic functions that handle dates and times. */
class CobolIntrinsicDateTest {

    private static final int EC_ARGUMENT_FUNCTION = 0x0101;

    private LocalDateTime savedLocalTime;
    private Locale savedLocale;

    @BeforeEach
    void setUp() {
        CobolUtil.ensureInitialized();
        CobolRunUnit.resetThreadState();
        pushModule("prog");
        savedLocalTime = CobolUtil.cobLocalTm;
        savedLocale = Locale.getDefault();
    }

    @AfterEach
    void tearDown() {
        CobolUtil.cobLocalTm = savedLocalTime;
        Locale.setDefault(savedLocale);
        CobolRunUnit.resetThreadState();
    }

    private static void assertArgumentError(String expectedText, AbstractCobolField actual) {
        assertEquals(expectedText, textOf(actual));
        assertEquals(EC_ARGUMENT_FUNCTION, CobolRuntimeException.getExceptionCode());
    }

    private static void assertArgumentErrorZero(AbstractCobolField actual) {
        assertEquals(0, actual.getInt());
        assertEquals(EC_ARGUMENT_FUNCTION, CobolRuntimeException.getExceptionCode());
        CobolRuntimeException.clearExceptionCode();
    }

    @ParameterizedTest(name = "day {0} = {1} = {2}")
    @CsvSource({
        "1, 16010101, 1601001", // the epoch of the integer date
        "59, 16010228, 1601059",
        "365, 16011231, 1601365",
        "366, 16020101, 1602001",
        "1461, 16041231, 1604366",
        "109207, 18991231, 1899365",
        "145791, 20000229, 2000060",
        "146000, 20000925, 2000269",
        "3067671, 99991231, 9999365"
    })
    void integerDateConversions(int integer, int yyyymmdd, int yyyyddd) {
        AbstractCobolField days = unsigned(integer, 7);

        assertEquals("" + yyyymmdd, textOf(CobolIntrinsic.funcDateOfInteger(days)));
        assertEquals("" + yyyyddd, textOf(CobolIntrinsic.funcDayOfInteger(days)));
        assertEquals(integer, CobolIntrinsic.funcIntegerOfDate(unsigned(yyyymmdd, 8)).getInt());
        assertEquals(integer, CobolIntrinsic.funcIntegerOfDay(unsigned(yyyyddd, 7)).getInt());
        assertEquals(0, CobolRuntimeException.getExceptionCode());
    }

    @ParameterizedTest
    @ValueSource(strings = {"0", "-1", "3067672"})
    void integerOutOfRangeIsAnArgumentError(String days) {
        assertArgumentError("00000000", CobolIntrinsic.funcDateOfInteger(num(days)));
        CobolRuntimeException.clearExceptionCode();
        assertArgumentError("0000000", CobolIntrinsic.funcDayOfInteger(num(days)));
    }

    @ParameterizedTest
    @ValueSource(
            ints = {16001231, 20000001, 20001301, 20000100, 20000132, 20000230, 20010229, 20010431})
    void invalidDateIsAnArgumentError(int yyyymmdd) {
        assertArgumentErrorZero(CobolIntrinsic.funcIntegerOfDate(unsigned(yyyymmdd, 8)));
        assertArgumentError(
                "0000000000", CobolIntrinsic.funcLocaleDate(0, 0, unsigned(yyyymmdd, 8), 0));
    }

    @ParameterizedTest
    @ValueSource(ints = {1600365, 2000000, 2000367, 2001366})
    void invalidDayIsAnArgumentError(int yyyyddd) {
        assertArgumentErrorZero(CobolIntrinsic.funcIntegerOfDay(unsigned(yyyyddd, 7)));
    }

    @ParameterizedTest(name = "{0} {1} {2}")
    @CsvSource({
        "98, -10, 1994, 1898",
        "95, -10, 2013, 1995",
        "84, -10, 1994, 1984",
        "85, -10, 1994, 1885",
        "0, 50, 2026, 2000"
    })
    void twoDigitYearIsExpandedByTheSlidingWindow(int yy, String interval, int year, int expected) {
        AbstractCobolField date =
                CobolIntrinsic.funcDateToYyyymmdd(
                        3, unsigned(yy * 10000 + 1002, 6), num(interval), unsigned(year, 4));
        assertEquals(expected * 10000 + 1002, date.getInt());

        AbstractCobolField day =
                CobolIntrinsic.funcDayToYyyyddd(
                        3, unsigned(yy * 1000 + 5, 5), num(interval), unsigned(year, 4));
        assertEquals(expected * 1000 + 5, day.getInt());
    }

    @Test
    void omittedYearIsTheExecutionYear() {
        CobolUtil.cobLocalTm = LocalDateTime.of(2026, 8, 15, 0, 0);

        assertEquals(20260815, CobolIntrinsic.funcDateToYyyymmdd(1, unsigned(260815, 6)).getInt());
        assertEquals(19981002, CobolIntrinsic.funcDateToYyyymmdd(1, unsigned(981002, 6)).getInt());
        assertEquals(2026227, CobolIntrinsic.funcDayToYyyyddd(1, unsigned(26227, 5)).getInt());
        assertEquals(1995005, CobolIntrinsic.funcDayToYyyyddd(1, unsigned(95005, 5)).getInt());
        // The window of the interval 70 ends in 2096.
        assertEquals(
                2095005,
                CobolIntrinsic.funcDayToYyyyddd(2, unsigned(95005, 5), num("70")).getInt());
        assertEquals(
                20951002,
                CobolIntrinsic.funcDateToYyyymmdd(2, unsigned(951002, 6), num("70")).getInt());
    }

    @ParameterizedTest(name = "{0}/{1}, {2}, {3}")
    @CsvSource({
        "-981002, -98005, 50, 2000", // negative date
        "981002, 98005, 50, 1600", // the year is before 1601
        "981002, 98005, 50, 10000",
        "981002, 98005, 50, 1601", // the window ends before 1700
        "981002, 98005, 9000, 2000"
    })
    void invalidSlidingWindowIsAnArgumentError(
            String yymmdd, String yyddd, String interval, String year) {
        assertArgumentErrorZero(
                CobolIntrinsic.funcDateToYyyymmdd(3, num(yymmdd), num(interval), num(year)));
        assertArgumentErrorZero(
                CobolIntrinsic.funcDayToYyyyddd(3, num(yyddd), num(interval), num(year)));
    }

    @Test
    void combinedDatetimePutsTheTimeInTheFraction() {
        assertEquals(
                dec("987.00345"),
                valueOf(CobolIntrinsic.funcCombinedDatetime(num("987"), num("345"))));
        assertEquals(
                dec("3067671.86400"),
                valueOf(CobolIntrinsic.funcCombinedDatetime(num("3067671"), num("86400"))));
        assertEquals(0, CobolRuntimeException.getExceptionCode());
    }

    @ParameterizedTest
    @CsvSource({"0, 1", "3067672, 1", "1, 0", "1, 86401"})
    void combinedDatetimeOutOfRangeIsAnArgumentError(String days, String seconds) {
        AbstractCobolField result = CobolIntrinsic.funcCombinedDatetime(num(days), num(seconds));
        assertEquals(12, result.getSize());
        assertEquals(EC_ARGUMENT_FUNCTION, CobolRuntimeException.getExceptionCode());
    }

    @Test
    void currentDateUsesTheDateGivenByCobDate() {
        CobolUtil.cobLocalTm = LocalDateTime.of(2026, 8, 15, 0, 0);

        String current = textOf(CobolIntrinsic.funcCurrentDate(0, 0));

        assertTrue(current.matches("20260815[0-9]{8}[+-][0-9]{4}"), current);
        assertEquals("08", textOf(CobolIntrinsic.funcCurrentDate(5, 2)));
    }

    @Test
    void currentDateIsTheCurrentTimeWithItsOffset() {
        CobolUtil.cobLocalTm = null;
        DateTimeFormatter formatter =
                DateTimeFormatter.ofPattern("yyyyMMddHHmmssSSxx", Locale.ROOT);

        OffsetDateTime before = OffsetDateTime.now();
        String current = textOf(CobolIntrinsic.funcCurrentDate(0, 0));
        OffsetDateTime after = OffsetDateTime.now();

        assertTrue(before.format(formatter).compareTo(current) <= 0, current);
        assertTrue(after.format(formatter).compareTo(current) >= 0, current);
    }

    @Test
    void secondsPastMidnightIsWithinADay() {
        int before = LocalDateTime.now().toLocalTime().toSecondOfDay();
        int seconds = CobolIntrinsic.funcSecondsPastMidnight().getInt();
        int after = LocalDateTime.now().toLocalTime().toSecondOfDay();

        // The day may change between the calls.
        assertTrue(
                before <= after
                        ? before <= seconds && seconds <= after
                        : before <= seconds && seconds < 86400 || 0 <= seconds && seconds <= after,
                before + " <= " + seconds + " <= " + after);
    }

    @ParameterizedTest(name = "{0} {1} = {2}")
    @CsvSource({
        "hhmmss, 010203, 3723",
        "mmhhss, 010203, 7263",
        "ssmmhh, 010203, 10921",
        "hh:mm:ss, 23:59:59, 86399",
        "'Hours(hh), Minutes(mm), Seconds(ss)', 'HHHHH(01), MMMMMMM<02>, SSSSSSS{03}', 3723"
    })
    void secondsFromFormattedTime(String format, String value, int expected) {
        assertEquals(
                expected,
                CobolIntrinsic.funcSecondsFromFormattedTime(alnum(format), alnum(value)).getInt());
        assertEquals(0, CobolRuntimeException.getExceptionCode());
    }

    @ParameterizedTest
    @CsvSource({
        "sshhhm, 010203", // no minutes
        "hhmm, 0102", // no seconds
        "mmss, 0102", // no hours
        "hhmmss, 0102" // the value is shorter than the format
    })
    void incompleteTimeFormatIsAnArgumentError(String format, String value) {
        assertArgumentErrorZero(
                CobolIntrinsic.funcSecondsFromFormattedTime(alnum(format), alnum(value)));
    }

    @Test
    void localeDateUsesTheDefaultLocaleWhenOmitted() {
        Locale.setDefault(Locale.US);

        assertEquals("9/25/00", textOf(CobolIntrinsic.funcLocaleDate(0, 0, alnum("20000925"), 0)));
        assertEquals(
                "2/29/00", textOf(CobolIntrinsic.funcLocaleDate(0, 0, unsigned(20000229, 8), 0)));
    }

    @Test
    void localeDateUsesTheGivenLocale() {
        assertEquals(
                "2000/09/25",
                textOf(CobolIntrinsic.funcLocaleDate(0, 0, alnum("20000925"), alnum("ja"))));
    }

    @ParameterizedTest
    @ValueSource(strings = {"2000092", "2000-925", "20001325"})
    void localeDateRejectsMalformedText(String date) {
        assertArgumentError("0000000000", CobolIntrinsic.funcLocaleDate(0, 0, alnum(date), 0));
    }

    @Test
    void localeTimeFormatsHoursMinutesAndSeconds() {
        assertEquals("23:30:12", textOf(CobolIntrinsic.funcLocaleTime(0, 0, alnum("233012"), 0)));
        assertEquals(
                "01:02:03",
                textOf(CobolIntrinsic.funcLocaleTime(0, 0, unsigned(10203, 6), alnum("en"))));
    }

    @ParameterizedTest
    @ValueSource(strings = {"23301", "23:012", "250000", "236000", "230060"})
    void localeTimeRejectsInvalidText(String time) {
        assertArgumentError("0000000000", CobolIntrinsic.funcLocaleTime(0, 0, alnum(time), 0));
    }

    @Test
    void localeTimeFromSecondsConvertsTheNumberOfSeconds() {
        AbstractCobolField noLocale = null;
        assertEquals(
                "09:10:12",
                textOf(
                        CobolIntrinsic.funcLocaleTimeFromSeconds(
                                0, 0, unsigned(33012, 5), noLocale)));
        assertEquals(
                "23:59:59",
                textOf(
                        CobolIntrinsic.funcLocaleTimeFromSeconds(
                                0, 0, unsigned(86399, 5), alnum("ja"))));
        assertArgumentError(
                "0000000000",
                CobolIntrinsic.funcLocaleTimeFromSeconds(0, 0, alnum("33012"), noLocale));
    }
}
