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

import java.math.BigDecimal;
import java.util.Arrays;
import java.util.function.Function;
import java.util.stream.Stream;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.MethodSource;
import org.junit.jupiter.params.provider.ValueSource;

/** Intrinsic functions that calculate numeric values. */
class CobolIntrinsicNumericTest {

    private static final int EC_ARGUMENT_FUNCTION = 0x0101;

    @BeforeEach
    void setUp() {
        CobolUtil.ensureInitialized();
        CobolRunUnit.resetThreadState();
        pushModule("prog");
    }

    @AfterEach
    void tearDown() {
        CobolRunUnit.resetThreadState();
    }

    /** Parses arguments separated by spaces. */
    private static AbstractCobolField[] args(String literals) {
        return Arrays.stream(literals.split(" "))
                .map(RuntimeTestSupport::num)
                .toArray(AbstractCobolField[]::new);
    }

    private static void assertValue(String expected, AbstractCobolField actual) {
        assertEquals(dec(expected), valueOf(actual));
    }

    @ParameterizedTest(name = "{0} {1} {2} = {3}")
    @CsvSource({
        "1.5, +, 2.25, 3.75",
        "1.5, -, 2.25, -0.75",
        "-1.5, *, 0.05, -0.075",
        "7, /, 2, 3.5",
        "-7, /, 2, -3.5",
        "2, ^, 10, 1024",
        "0, *, 5, 0",
        "7, ?, 2, 7" // an unknown operator keeps the first operand
    })
    void binaryOperation(String left, char operator, String right, String expected)
            throws CobolStopRunException {
        assertValue(expected, CobolIntrinsic.intrBinop(num(left), operator, num(right)));
    }

    @ParameterizedTest(name = "INTEGER({0}) = {1}, INTEGER-PART({0}) = {2}")
    @CsvSource({"1.5, 1, 1", "-1.5, -2, -1", "-2, -2, -2", "0, 0, 0", "-0.001, -1, 0"})
    void integerRoundsDownAndIntegerPartTruncates(
            String argument, String integer, String integerPart) {
        assertValue(integer, CobolIntrinsic.funcInteger(num(argument)));
        assertValue(integerPart, CobolIntrinsic.funcIntegerPart(num(argument)));
    }

    @ParameterizedTest
    @CsvSource({"3.12345, 0.12345", "-3.12345, -0.12345", "7, 0"})
    void fractionPart(String argument, String expected) {
        assertValue(expected, CobolIntrinsic.funcFractionPart(num(argument)));
    }

    @ParameterizedTest
    @CsvSource({"-3.5, 3.5", "3.5, 3.5", "0, 0"})
    void absoluteValue(String argument, String expected) {
        assertValue(expected, CobolIntrinsic.funcAbs(num(argument)));
    }

    @ParameterizedTest
    @CsvSource({"3.12345, 1", "0.0, 0", "-3.12345, -1"})
    void sign(String argument, int expected) {
        assertEquals(expected, CobolIntrinsic.funcSign(num(argument)).getInt());
    }

    @ParameterizedTest
    @CsvSource({"0, 1", "1, 1", "5, 120", "19, 121645100408832000"})
    void factorial(String argument, String expected) {
        assertValue(expected, CobolIntrinsic.funcFactorial(num(argument)));
        assertEquals(0, CobolRuntimeException.getExceptionCode());
    }

    @Test
    void factorialOfNegativeNumberIsAnArgumentError() {
        assertValue("0", CobolIntrinsic.funcFactorial(num("-1")));
        assertEquals(EC_ARGUMENT_FUNCTION, CobolRuntimeException.getExceptionCode());
    }

    static Stream<Arguments> mathematicalFunctions() {
        return Stream.of(
                function("ACOS", CobolIntrinsic::funcAcos, "-0.2345", 1.8075005211082434),
                function("ASIN", CobolIntrinsic::funcAsin, "-0.2345", -0.23670419431334681),
                function("ATAN", CobolIntrinsic::funcAtan, "1", Math.PI / 4),
                function("COS", CobolIntrinsic::funcCos, "0", 1),
                function("SIN", CobolIntrinsic::funcSin, "0.5", 0.479425538604203),
                function("TAN", CobolIntrinsic::funcTan, "0.5", 0.5463024898437905),
                function("EXP", CobolIntrinsic::funcExp, "3", 20.085536923187668),
                function("EXP10", CobolIntrinsic::funcExp10, "4", 10000),
                function("LOG", CobolIntrinsic::funcLog, "1.5", 0.4054651081081644),
                function("LOG10", CobolIntrinsic::funcLog10, "0.01", -2),
                function("SQRT", CobolIntrinsic::funcSqrt, "2.25", 1.5));
    }

    private static Arguments function(
            String name,
            Function<AbstractCobolField, AbstractCobolField> function,
            String argument,
            double expected) {
        return Arguments.of(name, function, argument, expected);
    }

    @ParameterizedTest(name = "{0}({2}) = {3}")
    @MethodSource("mathematicalFunctions")
    void mathematicalFunction(
            String name,
            Function<AbstractCobolField, AbstractCobolField> function,
            String argument,
            double expected) {
        assertEquals(expected, valueOf(function.apply(num(argument))).doubleValue(), 1e-13);
    }

    @Test
    void argumentOutsideTheDomainReturnsZero() {
        assertValue("0", CobolIntrinsic.funcAcos(num("2")));
        assertValue("0", CobolIntrinsic.funcAsin(num("-2")));
        assertValue("0", CobolIntrinsic.funcSqrt(num("-1")));
        assertValue("0", CobolIntrinsic.funcLog(num("0")));
        assertValue("0", CobolIntrinsic.funcExp10(num("999")));
    }

    @ParameterizedTest(name = "[{0}] = {1}")
    @CsvSource({
        "' -9876.1234 ', -9876.1234",
        "'+12', 12",
        "'12.5-', -12.5",
        "'1,234.50', 1234.5",
        "' 12.5 CR', -12.5",
        "'12db', -12",
        "'.25', 0.25",
        "'    ', 0",
        "'123456789012345678', 123456789012345678"
    })
    void numval(String text, String expected) {
        assertValue(expected, CobolIntrinsic.funcNumval(alnum(text)));
    }

    @Test
    void numvalFollowsDecimalPointIsComma() {
        pushModule("euro", ',', '$');

        assertValue("1234.5", CobolIntrinsic.funcNumval(alnum("1.234,5")));
        assertValue("1234.5", CobolIntrinsic.funcNumvalC(alnum("$1.234,5"), null));
    }

    @ParameterizedTest(name = "[{0}] currency [{1}] = {2}")
    @CsvSource({
        "' % -9876.1234 ', %, -9876.1234",
        "'EUR 1,234.50 ', EUR, 1234.5",
        "'$ 12.50CR', $, -12.5",
        "'+EUR 7 DB', EUR, -7",
        "'12', EUR, 12" // the currency string is longer than the argument
    })
    void numvalCWithCurrencyString(String text, String currency, String expected) {
        assertValue(expected, CobolIntrinsic.funcNumvalC(alnum(text), alnum(currency)));
    }

    @Test
    void numvalCUsesTheCurrencySignOfTheProgramByDefault() {
        assertValue("-1234.5", CobolIntrinsic.funcNumvalC(alnum("$1,234.50-"), 0));
        pushModule("yen", '.', '\\');
        assertValue("500", CobolIntrinsic.funcNumvalC(alnum("\\500"), 0));
    }

    @ParameterizedTest
    @CsvSource({"3, 5, 3.0029325513196481", "0, 4, 0.25", "0.1, 2, 0.5761904761904762"})
    void annuity(String rate, String periods, double expected) {
        AbstractCobolField result = CobolIntrinsic.funcAnnuity(num(rate), num(periods));
        assertEquals(expected, valueOf(result).doubleValue(), 1e-14);
    }

    @ParameterizedTest(name = "SUM({0}) = {1}")
    @CsvSource({
        "'3 -14 0 8 -3', -6",
        "'0.10 0.250 1', 1.35",
        "'5', 5",
        "'999999999999999999.5 0.5', 1000000000000000000",
        "'-9999999999999999999 -1', -10000000000000000000",
        "'1234567890123.123456 1', 1234567890124.123456"
    })
    void sum(String arguments, String expected) {
        AbstractCobolField[] fields = args(arguments);
        assertValue(expected, CobolIntrinsic.funcSum(fields.length, fields));
    }

    @ParameterizedTest(name = "{0}: min {1} (#{2}), max {3} (#{4})")
    @CsvSource({
        "'3 -14 0 8 -3', -14, 2, 8, 4",
        "'3 8 0 8 0', 0, 3, 8, 2", // the leftmost one is chosen
        "'1.5 1.25', 1.25, 2, 1.5, 1"
    })
    void minimumAndMaximum(String arguments, String min, int ordMin, String max, int ordMax) {
        AbstractCobolField[] fields = args(arguments);

        assertValue(min, CobolIntrinsic.funcMin(fields.length, fields));
        assertValue(max, CobolIntrinsic.funcMax(fields.length, fields));
        assertEquals(ordMin, CobolIntrinsic.funcOrdMin(fields.length, fields).getInt());
        assertEquals(ordMax, CobolIntrinsic.funcOrdMax(fields.length, fields).getInt());
    }

    @Test
    void minimumAndMaximumOfStrings() {
        AbstractCobolField[] fields = {alnum("bbb"), alnum("abc"), alnum("c")};

        assertEquals("abc", textOf(CobolIntrinsic.funcMin(3, fields)));
        assertEquals("c", textOf(CobolIntrinsic.funcMax(3, fields)));
        assertEquals(2, CobolIntrinsic.funcOrdMin(3, fields).getInt());
        assertEquals(3, CobolIntrinsic.funcOrdMax(3, fields).getInt());
    }

    @ParameterizedTest(name = "{0}: midrange {1}, median {2}, mean {3}, range {4}")
    @CsvSource({
        "'3 -14 0 8 -3', -3, 0, -1.2, 22",
        "'2 2 3 9', 5.5, 2.5, 4, 7",
        "'1.25 -2.5 3.5', 0.5, 1.25, 0.75, 6",
        "'3 1 2.25', 2, 2.25, 2.08333333333333333, 2",
        "'0 0', 0, 0, 0, 0",
        "'5', 5, 5, 5, 0"
    })
    void statistics(String arguments, String midrange, String median, String mean, String range)
            throws CobolStopRunException {
        AbstractCobolField[] fields = args(arguments);
        int n = fields.length;

        assertValue(midrange, CobolIntrinsic.funcMidrange(n, fields));
        assertValue(median, CobolIntrinsic.funcMedian(n, fields));
        assertValue(mean, CobolIntrinsic.funcMean(n, fields));
        assertValue(range, CobolIntrinsic.funcRange(n, fields));
    }

    @ParameterizedTest(name = "{0}: variance {1}")
    @CsvSource({"'3 -14 0 8 -3', 54.16", "'3 3', 0", "'1 3', 1", "'7', 0"})
    void varianceAndStandardDeviation(String arguments, String variance)
            throws CobolStopRunException {
        AbstractCobolField[] fields = args(arguments);

        assertValue(variance, CobolIntrinsic.funcVariance(fields.length, fields));
        BigDecimal deviation = valueOf(CobolIntrinsic.funcStandardDeviation(fields.length, fields));
        assertEquals(Math.sqrt(Double.parseDouble(variance)), deviation.doubleValue(), 1e-13);
    }

    @ParameterizedTest(name = "MOD({0}, {1}) = {2}, REM({0}, {1}) = {3}")
    @CsvSource({"11, 5, 1, 1", "-11, 5, 4, -1", "11, -5, -4, 1", "-11, -5, -1, -1", "10, 5, 0, 0"})
    void modAndRemDifferInTheSign(String dividend, String divisor, String mod, String rem)
            throws CobolStopRunException {
        assertValue(mod, CobolIntrinsic.funcMod(num(dividend), num(divisor)));
        assertValue(rem, CobolIntrinsic.funcRem(num(dividend), num(divisor)));
    }

    @ParameterizedTest
    @CsvSource({"7.5, 2, 1.5", "7, 0.25, 0", "7.1, 0.25, 0.10"})
    void remKeepsDecimalPlaces(String dividend, String divisor, String expected)
            throws CobolStopRunException {
        assertValue(expected, CobolIntrinsic.funcRem(num(dividend), num(divisor)));
    }

    @ParameterizedTest
    @CsvSource({"'3 2 1', 0.5625", "'0 1 2 3', 6", "'1 8', 4"})
    void presentValue(String arguments, String expected) throws CobolStopRunException {
        AbstractCobolField[] fields = args(arguments);
        assertValue(expected, CobolIntrinsic.funcPresentValue(fields.length, fields));
    }

    @Test
    void presentValueRequiresAnAmount() throws Exception {
        String message =
                captureErr(() -> assertValue("0", CobolIntrinsic.funcPresentValue(1, num("0.1"))));
        assertTrue(message.contains("PRESENT-VALUE"), message);
    }

    @ParameterizedTest
    @ValueSource(strings = {"0", "1", "12345"})
    void randomWithTheSameSeedIsReproducible(String seed) {
        BigDecimal first = valueOf(CobolIntrinsic.funcRandom(1, num(seed)));
        BigDecimal second = valueOf(CobolIntrinsic.funcRandom(0));

        assertEquals(first, valueOf(CobolIntrinsic.funcRandom(1, num(seed))));
        assertEquals(second, valueOf(CobolIntrinsic.funcRandom(0)));
        assertNotEquals(first, second);
        for (BigDecimal value : Arrays.asList(first, second)) {
            assertTrue(value.signum() >= 0 && value.compareTo(BigDecimal.ONE) <= 0, "" + value);
        }
    }

    @Test
    void randomTreatsNegativeSeedAsZero() {
        assertEquals(
                valueOf(CobolIntrinsic.funcRandom(1, num("0"))),
                valueOf(CobolIntrinsic.funcRandom(1, num("-7"))));
    }
}
