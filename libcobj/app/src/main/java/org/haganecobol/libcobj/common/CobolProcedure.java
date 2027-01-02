/*
 * Copyright (C) 2021-2022 TOKYO SYSTEM HOUSE Co., Ltd.
 * Copyright (C) 2027 Yutaro Sakamoto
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

import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;

/**
 * COBOLの手続き部を表すインターフェース<br>
 * COBOLプログラムから変換されたクラスが実装する。各段落・節は1つのメソッドに変換され、記述順に1から始まるラベル番号を持つ。<br>
 * 段落・節のメソッドは続けて実行すべきラベル番号を返すことで、段落の連続実行(フォールスルー)とGO TO文を表現する。
 */
public interface CobolProcedure {
    /** 続けて実行すべき段落・節が無いことを表すラベル番号 */
    int NO_NEXT_LABEL = -1;

    /**
     * 指定された段落・節を1つだけ実行する。
     *
     * @param label 実行する段落・節のラベル番号
     * @return 続けて実行すべき段落・節のラベル番号。続きがない場合は{@link #NO_NEXT_LABEL}
     * @throws CobolRuntimeException 実行中に実行時例外が発生した場合
     * @throws CobolStopRunException 実行中にSTOP RUNが実行された場合
     */
    int runLabel(int label) throws CobolRuntimeException, CobolStopRunException;

    /**
     * 指定された段落・節から、続けて実行すべき段落・節が無くなるまで実行する。
     *
     * @param start 実行を開始する段落・節のラベル番号
     * @throws CobolRuntimeException 実行中に実行時例外が発生した場合
     * @throws CobolStopRunException 実行中にSTOP RUNが実行された場合
     */
    default void execEntry(int start) throws CobolRuntimeException, CobolStopRunException {
        int next = start;
        while (next != NO_NEXT_LABEL) {
            next = runLabel(next);
        }
    }

    /**
     * 段落を対象とするPERFORM文に相当し、指定された段落を実行する。
     *
     * @param paragraph 実行する段落のラベル番号
     * @throws CobolRuntimeException 実行中に実行時例外が発生した場合
     * @throws CobolStopRunException 実行中にSTOP RUNが実行された場合
     */
    default void perform(int paragraph) throws CobolRuntimeException, CobolStopRunException {
        performThrough(paragraph, paragraph);
    }

    /**
     * 段落を終端とするPERFORM ... THRU ...文に相当し、beginからendまでの段落・節を順に実行する。
     *
     * @param begin 実行を開始する段落・節のラベル番号
     * @param end 実行を終了する段落のラベル番号
     * @throws CobolRuntimeException 実行中に実行時例外が発生した場合
     * @throws CobolStopRunException 実行中にSTOP RUNが実行された場合
     */
    default void performThrough(int begin, int end)
            throws CobolRuntimeException, CobolStopRunException {
        int current;
        int next = begin;
        do {
            current = next;
            next = runLabel(current);
        } while (next != NO_NEXT_LABEL && current != end);
    }

    /**
     * 節を終端とするPERFORM文に相当し、beginから節の終わりまでの段落・節を順に実行する。<br>
     * 節の最後の段落から次へ落ちたときだけ復帰する。GO TO文で節の外や前の段落へ移ったときは、行先の実行を続ける。
     *
     * @param begin 実行を開始する段落・節のラベル番号
     * @param last 終端の節の最後の段落のラベル番号。段落が無い節の場合は節自身のラベル番号
     * @throws CobolRuntimeException 実行中に実行時例外が発生した場合
     * @throws CobolStopRunException 実行中にSTOP RUNが実行された場合
     */
    default void performSection(int begin, int last)
            throws CobolRuntimeException, CobolStopRunException {
        int current;
        int next = begin;
        do {
            current = next;
            next = runLabel(current);
        } while (next != NO_NEXT_LABEL && !(current == last && next == last + 1));
    }
}
