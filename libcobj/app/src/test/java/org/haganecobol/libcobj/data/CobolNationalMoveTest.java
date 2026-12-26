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
package org.haganecobol.libcobj.data;

import static org.haganecobol.libcobj.data.TextFieldFixtures.*;
import static org.junit.jupiter.api.Assertions.*;

import java.util.stream.Stream;
import org.haganecobol.libcobj.common.CobolConstant;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.Arguments;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.MethodSource;

/** Tests of MOVE to national and national edited items. */
class CobolNationalMoveTest {
    private static final int EDITED = CobolFieldAttribute.COB_TYPE_NATIONAL_EDITED;

    @BeforeEach
    void useModule() {
        TextFieldFixtures.useModule(0, null);
    }

    @AfterEach
    void resetModule() {
        TextFieldFixtures.resetModule();
    }

    private static String toFullWidth(byte[] half) {
        return new String(CobolNationalField.han2zen(half, half.length), SJIS);
    }

    /** PIC N(size), optionally JUSTIFIED RIGHT. */
    private static AbstractCobolField target(int size, int flags) {
        byte[] data = new byte[size * 2];
        java.util.Arrays.fill(data, (byte) '#');
        return field(CobolFieldAttribute.COB_TYPE_NATIONAL, data, 0, 0, flags);
    }

    @ParameterizedTest
    @CsvSource(
            quoteCharacter = '~',
            value = {
                "0123456789,０１２３４５６７８９",
                "ABCDEFGHIJKLMNOPQRSTUVWXYZ,ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ",
                "abcdefghijklmnopqrstuvwxyz,ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗｘｙｚ",
                "!\"#$%&'()*+-./,！”＃＄％＆’（）＊＋－．／",
                ":;<=>?@[\\]^_`{|},：；＜＝＞？＠［￥］＾＿‘｛｜｝",
                "｡｢｣､･,。「」、・",
                "ｦｧｨｩｪｫｬｭｮｯｰ,ヲァィゥェォャュョッー",
                "ｱｲｳｴｵｶｷｸｹｺｻｼｽｾｿﾀﾁﾂﾃﾄ,アイウエオカキクケコサシスセソタチツテト",
                "ﾅﾆﾇﾈﾉﾊﾋﾌﾍﾎﾏﾐﾑﾒﾓﾔﾕﾖﾗﾘﾙﾚﾛﾜﾝ,ナニヌネノハヒフヘホマミムメモヤユヨラリルレロワン",
                "ｶﾞｷﾞｸﾞｹﾞｺﾞｻﾞｼﾞｽﾞｾﾞｿﾞ,ガギグゲゴザジズゼゾ",
                "ﾀﾞﾁﾞﾂﾞﾃﾞﾄﾞﾊﾞﾋﾞﾌﾞﾍﾞﾎﾞｳﾞ,ダヂヅデドバビブベボヴ",
                "ﾊﾟﾋﾟﾌﾟﾍﾟﾎﾟ,パピプペポ",
                "ﾞｱﾞﾅﾞﾟｶﾟﾏﾟ,゛ア゛ナ゛゜カ゜マ゜",
                "日本A語ｱ,日本Ａ語ア"
            })
    void halfWidthCharactersAreConvertedToFullWidth(String half, String full) {
        assertEquals(full, toFullWidth(sjis(half)));
    }

    @Test
    void charactersSpecialToCsvAreConvertedToFullWidth() {
        assertArrayEquals(bytes(0x81, 0x40, 0x81, 0x43, 0x81, 0x60), hanToZen(' ', ',', 0x7E));
    }

    private static byte[] hanToZen(int... data) {
        return CobolNationalField.han2zen(bytes(data), data.length);
    }

    @Test
    void controlCharactersAreConvertedToFullWidthSpaces() {
        assertArrayEquals(bytes(0x81, 0x40, 0x81, 0x40), hanToZen(0x01, 0x1F));
    }

    @Test
    void lowAndHighValuesFillWholeCharacters() {
        assertArrayEquals(bytes(0, 0), hanToZen(0));
        assertArrayEquals(bytes(0, 0), hanToZen(0, 0));
        assertArrayEquals(bytes(0xFF, 0xFF, 0x82, 0x60), hanToZen(0xFF, 'A'));
    }

    @Test
    void onlyTheGivenNumberOfBytesIsConverted() {
        assertArrayEquals(sjis("ＡＢ"), CobolNationalField.han2zen(sjis("ABC"), 2));
    }

    @Test
    void emptyDataIsNotConverted() {
        assertNull(CobolNationalField.judge_hankakujpn_exist(alnum("")));
        assertNull(CobolNationalField.judge_hankakujpn_exist(field(0x21, new byte[2], 0, 0, 0)));
        assertArrayEquals(sjis("Ａ"), CobolNationalField.judge_hankakujpn_exist(alnum("A")));
    }

    static Stream<Arguments> sources() {
        return Stream.of(
                Arguments.of("X", alnum("AB1"), 0, "ＡＢ１　"),
                Arguments.of("X truncated", alnum("ABCDEF"), 0, "ＡＢＣＤ"),
                Arguments.of("X justified", alnum("AB1"), JUSTIFIED, "　ＡＢ１"),
                Arguments.of("X justified truncated", alnum("ABCDEF"), JUSTIFIED, "ＣＤＥＦ"),
                Arguments.of("N", national("日本"), 0, "日本　　"),
                Arguments.of("N justified", national("日本"), JUSTIFIED, "　　日本"),
                Arguments.of("9(3)", display("012", 0, 0), 0, "０１２　"),
                Arguments.of("packed", packed(3, 0, 0, 0x12, 0x3F), 0, "１２３　"),
                Arguments.of("binary", binary(4, 0, 12), 0, "００１２"),
                Arguments.of("group", group("ABCD"), 0, "ABCD    "),
                Arguments.of("group justified", group("ABCD"), JUSTIFIED, "    ABCD"),
                Arguments.of("SPACE", CobolConstant.space, 0, "　　　　"),
                Arguments.of("ZERO", CobolConstant.zero, 0, "００００"),
                Arguments.of("QUOTE", CobolConstant.quote, 0, "””””"),
                Arguments.of("ALL", all("ABC"), 0, "ＡＢＣＡ"),
                Arguments.of("national ALL", nationalAll("日本語"), 0, "日本語日"));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("sources")
    void valueIsMovedToNational(String name, AbstractCobolField src, int flags, String expected) {
        AbstractCobolField dst = target(4, flags);
        dst.moveFrom(src);
        assertEquals(expected, str(dst));
    }

    @Test
    void lowAndHighValuesAreMovedToNational() {
        AbstractCobolField dst = target(2, 0);
        dst.moveFrom(CobolConstant.low);
        assertArrayEquals(new byte[4], raw(dst));
        dst.moveFrom(CobolConstant.high);
        assertArrayEquals(bytes(0xFF, 0xFF, 0xFF, 0xFF), raw(dst));
    }

    @Test
    void stringsAndBytesAreMovedToNational() {
        AbstractCobolField dst = target(3, 0);
        dst.moveFrom("日1");
        assertEquals("日１　", dst.getString());
        dst.moveFrom(sjis("本"));
        assertArrayEquals(sjis("本１　"), raw(dst));
        assertThrows(CobolRuntimeException.class, () -> dst.addPackedInt(1));
    }

    static Stream<Arguments> editedSources() {
        return Stream.of(
                Arguments.of("N", national("日本中国文字"), "日本／中国　文字０"),
                Arguments.of("X", alnum("ABCD"), "ＡＢ／ＣＤ　　　０"),
                Arguments.of("9(4)", display("1234", 0, 0), "１２／３４　　　０"),
                Arguments.of("packed", packed(3, 0, 0, 0x12, 0x3F), "１２／３　　　　０"),
                Arguments.of("binary", binary(4, 0, 12), "００／１２　　　０"),
                Arguments.of("ALL", all("A"), "ＡＡ／ＡＡ　ＡＡ０"),
                Arguments.of("group is not edited", group("ABCD"), "ABCD              "));
    }

    @ParameterizedTest(name = "{0}")
    @MethodSource("editedSources")
    void valueIsMovedToNationalEdited(String name, AbstractCobolField src, String expected) {
        // PIC NN/NNBNN0
        AbstractCobolField dst = edited(EDITED, 18, 'N', 2, '/', 1, 'N', 2, 'B', 1, 'N', 2, '0', 1);
        dst.moveFrom(src);
        assertEquals(expected, str(dst));
    }

    @Test
    void unknownEditingSymbolIsShownAsAQuestionMark() {
        AbstractCobolField dst = edited(EDITED, 3, 'N', 1, '!', 1);
        dst.moveFrom(national("日"));
        assertEquals("日?", str(dst));
    }
}
