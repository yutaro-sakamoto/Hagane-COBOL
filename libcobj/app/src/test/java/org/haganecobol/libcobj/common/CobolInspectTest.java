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
import org.haganecobol.libcobj.data.CobolFieldAttribute;
import org.haganecobol.libcobj.data.CobolFieldFactory;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;

/** The INSPECT statement. Each test makes the same calls as the generated code. */
class CobolInspectTest {

    private static final int EC_RANGE_INSPECT_SIZE = 0x0D03;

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

    private static void inspect(AbstractCobolField target, boolean replacing, Body phrases)
            throws Exception {
        CobolInspect.init(target, replacing);
        CobolInspect.start();
        phrases.run();
        CobolInspect.finish();
    }

    /** Runs the phrases of INSPECT REPLACING or CONVERTING and returns the new contents. */
    private static String replace(AbstractCobolField target, Body phrases) throws Exception {
        inspect(target, true, phrases);
        return textOf(target);
    }

    private static String convert(AbstractCobolField target, Body phrases) throws Exception {
        inspect(target, false, phrases);
        return textOf(target);
    }

    @ParameterizedTest(name = "[{0}] [{1}]: all {2}, leading {3}, trailing {4}")
    @CsvSource({
        "aabcaa, a, 4, 2, 2",
        "aabcaa, aa, 2, 1, 1",
        "aaaaa, aa, 2, 2, 2", // matches do not overlap
        "abcabc, bc, 2, 0, 1",
        "abc, x, 0, 0, 0",
        "ab, abc, 0, 0, 0" // longer than the inspected item
    })
    void tallying(String text, String search, int all, int leading, int trailing) throws Exception {
        AbstractCobolField target = alnum(text);
        AbstractCobolField allCount = unsigned(10, 3);
        AbstractCobolField leadingCount = unsigned(10, 3);
        AbstractCobolField trailingCount = unsigned(10, 3);

        inspect(target, false, () -> CobolInspect.all(allCount, alnum(search)));
        inspect(target, false, () -> CobolInspect.leading(leadingCount, alnum(search)));
        inspect(target, false, () -> CobolInspect.trailing(trailingCount, alnum(search)));

        // The counters are not initialized by the statement.
        assertEquals(10 + all, allCount.getInt());
        assertEquals(10 + leading, leadingCount.getInt());
        assertEquals(10 + trailing, trailingCount.getInt());
        assertEquals(text, textOf(target));
    }

    @Test
    void tallyingDoesNotCountTheSameCharacterTwice() throws Exception {
        AbstractCobolField ab = unsigned(0, 3);
        AbstractCobolField b = unsigned(0, 3);
        AbstractCobolField others = unsigned(0, 3);

        inspect(
                alnum("abbcabd"),
                false,
                () -> {
                    CobolInspect.all(ab, alnum("ab"));
                    CobolInspect.all(b, alnum("b"));
                    CobolInspect.characters(others);
                });

        assertEquals(2, ab.getInt());
        assertEquals(1, b.getInt());
        assertEquals(2, others.getInt());
    }

    @Test
    void trailingSkipsCharactersAlreadyCounted() throws Exception {
        AbstractCobolField count = unsigned(0, 3);
        inspect(
                alnum("xaa"),
                false,
                () -> {
                    CobolInspect.all(unsigned(0, 3), alnum("xa"));
                    CobolInspect.trailing(count, alnum("a"));
                });
        assertEquals(1, count.getInt());
    }

    @ParameterizedTest(name = "[{0}] before [{1}] {2}, after [{1}] {3}")
    @CsvSource({
        "'ABC ', ' ', 3, 0",
        "' ABC', ' ', 0, 3",
        "ab--cd--e, --, 2, 5", // the first occurrence delimits
        "abc, x, 3, 0"
    })
    void beforeAndAfterLimitTheRange(String text, String delimiter, int before, int after)
            throws Exception {
        AbstractCobolField beforeCount = unsigned(0, 3);
        AbstractCobolField afterCount = unsigned(0, 3);

        inspect(
                alnum(text),
                false,
                () -> {
                    CobolInspect.before(alnum(delimiter));
                    CobolInspect.characters(beforeCount);
                });
        inspect(
                alnum(text),
                false,
                () -> {
                    CobolInspect.after(alnum(delimiter));
                    CobolInspect.characters(afterCount);
                });

        assertEquals(before, beforeCount.getInt());
        assertEquals(after, afterCount.getInt());
    }

    @Test
    void beforeAcceptsANumericDelimiter() throws Exception {
        AbstractCobolField count = unsigned(0, 3);
        inspect(
                alnum("ab12c"),
                false,
                () -> {
                    CobolInspect.before(unsigned(12, 2));
                    CobolInspect.characters(count);
                });
        assertEquals(2, count.getInt());
    }

    @Test
    void replacingAllLeadingFirstAndTrailing() throws Exception {
        assertEquals(
                "x.x.x", replace(alnum("a.a.a"), () -> CobolInspect.all(alnum("x"), alnum("a"))));
        assertEquals(
                "xxba", replace(alnum("aaba"), () -> CobolInspect.leading(alnum("x"), alnum("a"))));
        assertEquals(
                "bxaa", replace(alnum("baaa"), () -> CobolInspect.first(alnum("x"), alnum("a"))));
        assertEquals(
                "cabxyxy",
                replace(
                        alnum("cababab"),
                        () -> {
                            CobolInspect.all(alnum("c"), alnum("c"));
                            CobolInspect.first(alnum("ab"), alnum("ab"));
                            CobolInspect.trailing(alnum("xy"), alnum("ab"));
                        }));
    }

    @Test
    void replacingAppliesTheFirstMatchingPhrase() throws Exception {
        assertEquals(
                "ZZZYYCDXXXXX",
                replace(
                        alnum("AAABBCDCCCCC"),
                        () -> {
                            CobolInspect.all(alnum("Z"), alnum("A"));
                            CobolInspect.all(alnum("Y"), alnum("B"));
                            CobolInspect.trailing(alnum("X"), alnum("C"));
                        }));
    }

    @Test
    void replacingCharactersFillsWhatIsLeftInTheRange() throws Exception {
        assertEquals(
                "a**,c",
                replace(
                        alnum("abb,c"),
                        () -> {
                            CobolInspect.all(alnum("a"), alnum("a"));
                            CobolInspect.before(alnum(","));
                            CobolInspect.characters(alnum("*"));
                        }));
    }

    @Test
    void figurativeConstantIsRepeatedToTheSizeOfTheSearchString() throws Exception {
        assertEquals(
                "  A",
                replace(alnum("BCA"), () -> CobolInspect.all(CobolConstant.space, alnum("BC"))));
        AbstractCobolField allLiteral =
                field(CobolFieldAttribute.COB_TYPE_ALPHANUMERIC_ALL, sjis("xy"));
        assertEquals(
                "xyxA", replace(alnum("BCDA"), () -> CobolInspect.all(allLiteral, alnum("BCD"))));
    }

    @Test
    void replacingWithADifferentSizeIsAnError() throws Exception {
        assertEquals("abc", replace(alnum("abc"), () -> CobolInspect.all(alnum("xy"), alnum("a"))));
        assertEquals(EC_RANGE_INSPECT_SIZE, CobolRuntimeException.getExceptionCode());
    }

    @Test
    void omittedOperandIsLowValue() throws Exception {
        AbstractCobolField target = alnum("abc");
        inspect(target, true, () -> CobolInspect.all(null, alnum("b")));
        assertArrayEquals(new byte[] {'a', 0, 'c'}, bytesOf(target));

        inspect(target, true, () -> CobolInspect.all(alnum("-"), null));
        assertEquals("a-c", textOf(target));
    }

    @Test
    void signOfANumericItemIsKept() throws Exception {
        AbstractCobolField target = num("-1002");

        inspect(target, true, () -> CobolInspect.all(alnum("9"), alnum("0")));
        assertEquals(dec("-1992"), valueOf(target));

        AbstractCobolField count = unsigned(0, 2);
        inspect(target, false, () -> CobolInspect.all(count, alnum("2")));
        assertEquals(1, count.getInt(), "the sign must not hide the last digit");
        assertEquals(dec("-1992"), valueOf(target));
    }

    @Test
    void separateSignIsNotInspected() throws Exception {
        AbstractCobolField target =
                CobolFieldFactory.makeCobolField(
                        4,
                        new CobolDataStorage(sjis("101-")),
                        new CobolFieldAttribute(
                                CobolFieldAttribute.COB_TYPE_NUMERIC_DISPLAY,
                                3,
                                0,
                                CobolFieldAttribute.COB_FLAG_HAVE_SIGN
                                        | CobolFieldAttribute.COB_FLAG_SIGN_SEPARATE,
                                null));
        AbstractCobolField count = unsigned(0, 2);

        inspect(target, false, () -> CobolInspect.characters(count));

        assertEquals(3, count.getInt());
        assertEquals("101-", textOf(target));
    }

    @Test
    void convertingReplacesEachCharacterOnce() throws Exception {
        assertEquals(
                "CDB",
                convert(alnum("BCA"), () -> CobolInspect.converting(alnum("ABC"), alnum("BCD"))));
    }

    @Test
    void convertingToAFigurativeConstant() throws Exception {
        assertEquals(
                "a  b",
                convert(
                        alnum("a\r\nb"),
                        () -> CobolInspect.converting(alnum("\r\n"), CobolConstant.space)));
        assertEquals(
                "00c",
                convert(
                        alnum("abc"),
                        () -> CobolInspect.converting(alnum("ab"), CobolConstant.zero)));
        assertEquals(
                "\"\"c",
                convert(
                        alnum("abc"),
                        () -> CobolInspect.converting(alnum("ab"), CobolConstant.quote)));
    }

    @Test
    void convertingOnlyWithinTheRange() throws Exception {
        assertEquals(
                "a(X)a",
                convert(
                        alnum("a(a)a"),
                        () -> {
                            CobolInspect.after(alnum("("));
                            CobolInspect.before(alnum(")"));
                            CobolInspect.converting(alnum("a"), alnum("X"));
                        }));
    }

    @Test
    void nationalItemsAreCountedInCharacters() throws Exception {
        AbstractCobolField characters = unsigned(0, 3);
        AbstractCobolField spaces = unsigned(0, 3);
        AbstractCobolField zeros = unsigned(0, 3);
        AbstractCobolField quotes = unsigned(0, 3);
        AbstractCobolField target = national("あ　０”　");

        inspect(target, false, () -> CobolInspect.characters(characters));
        inspect(target, false, () -> CobolInspect.all(spaces, national("　")));
        inspect(target, false, () -> CobolInspect.all(zeros, national("０")));
        inspect(target, false, () -> CobolInspect.all(quotes, national("”")));

        assertEquals(5, characters.getInt());
        assertEquals(2, spaces.getInt());
        assertEquals(1, zeros.getInt());
        assertEquals(1, quotes.getInt());
    }

    @Test
    void nationalReplacementAcceptsFigurativeConstants() throws Exception {
        assertEquals(
                "あ　０”",
                replace(
                        national("あいうえ"),
                        () -> {
                            CobolInspect.all(CobolConstant.space, national("い"));
                            CobolInspect.all(CobolConstant.zero, national("う"));
                            CobolInspect.all(CobolConstant.quote, national("え"));
                        }));
        assertEquals(
                "あいうえ",
                replace(
                        national("あ　０”"),
                        () -> {
                            CobolInspect.all(national("い"), CobolConstant.space);
                            CobolInspect.all(national("う"), CobolConstant.zero);
                            CobolInspect.all(national("え"), CobolConstant.quote);
                        }));
    }

    @Test
    void nationalCharactersAreReplacedAndConverted() throws Exception {
        assertEquals("＊＊", replace(national("あい"), () -> CobolInspect.characters(national("＊"))));
        assertEquals(
                "ＸＢＸ",
                convert(
                        national("ＡＢＡ"),
                        () -> CobolInspect.converting(national("Ａ"), national("Ｘ"))));
    }

    @Test
    @SuppressWarnings("deprecation")
    void deprecatedInitTakesTheReplacingFlagAsAnInteger() throws Exception {
        AbstractCobolField target = alnum("aba");
        CobolInspect.init(target, 1);
        CobolInspect.start();
        CobolInspect.all(alnum("x"), alnum("a"));
        CobolInspect.finish();
        assertEquals("xbx", textOf(target));

        AbstractCobolField count = unsigned(0, 1);
        CobolInspect.init(target, 0);
        CobolInspect.start();
        CobolInspect.all(count, alnum("x"));
        CobolInspect.finish();
        assertEquals(2, count.getInt());
    }
}
