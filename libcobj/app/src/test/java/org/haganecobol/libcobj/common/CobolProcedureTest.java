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

import static org.junit.jupiter.api.Assertions.*;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import org.junit.jupiter.api.Test;

class CobolProcedureTest {

    /** 実行されたラベル番号を記録する手続き部。GO TO文が無いラベルは次のラベルへ落ちる。 */
    private static class Procedure implements CobolProcedure {
        private final int count;
        private final List<Integer> executed = new ArrayList<>();
        private final Map<Integer, List<Integer>> goTos = new HashMap<>();

        Procedure(int count) {
            this.count = count;
        }

        /** ラベルの実行後の行先を、実行する回ごとに順に指定する。使い切った後は次のラベルへ落ちる。 */
        Procedure goTo(int label, Integer... targets) {
            goTos.put(label, new ArrayList<>(Arrays.asList(targets)));
            return this;
        }

        @Override
        public int runLabel(int label) {
            executed.add(label);
            List<Integer> targets = goTos.get(label);
            if (targets != null && !targets.isEmpty()) {
                return targets.remove(0);
            }
            return label < count ? label + 1 : NO_NEXT_LABEL;
        }
    }

    @Test
    void execEntryRunsUntilTheEndOfTheProcedure() throws Exception {
        Procedure procedure = new Procedure(5).goTo(2, 4);

        procedure.execEntry(2);

        assertEquals(Arrays.asList(2, 4, 5), procedure.executed);
    }

    @Test
    void performRunsOnlySpecifiedParagraph() throws Exception {
        Procedure procedure = new Procedure(3);

        procedure.perform(2);

        assertEquals(Arrays.asList(2), procedure.executed);
    }

    @Test
    void performThroughRunsRangeInclusive() throws Exception {
        Procedure procedure = new Procedure(4);

        procedure.performThrough(2, 3);

        assertEquals(Arrays.asList(2, 3), procedure.executed);
    }

    @Test
    void performThroughStopsWhenControlEndsBeforeEnd() throws Exception {
        Procedure procedure = new Procedure(3).goTo(2, CobolProcedure.NO_NEXT_LABEL);

        procedure.performThrough(1, 3);

        assertEquals(Arrays.asList(1, 2), procedure.executed);
    }

    @Test
    void performSectionReturnsAtTheEndOfTheSection() throws Exception {
        Procedure procedure = new Procedure(5);

        procedure.performSection(1, 3);

        assertEquals(Arrays.asList(1, 2, 3), procedure.executed);
    }

    @Test
    void performSectionRunsASectionWithoutParagraphs() throws Exception {
        Procedure procedure = new Procedure(3);

        procedure.performSection(2, 2);

        assertEquals(Arrays.asList(2), procedure.executed);
    }

    @Test
    void performSectionReturnsAtTheEndOfTheProcedure() throws Exception {
        Procedure procedure = new Procedure(3);

        procedure.performSection(2, 3);

        assertEquals(Arrays.asList(2, 3), procedure.executed);
    }

    @Test
    void performSectionContinuesWhenTheLastParagraphGoesBack() throws Exception {
        Procedure procedure = new Procedure(5).goTo(3, 2);

        procedure.performSection(1, 3);

        assertEquals(Arrays.asList(1, 2, 3, 2, 3), procedure.executed);
    }

    @Test
    void performSectionFollowsGoToOutOfTheSection() throws Exception {
        Procedure procedure = new Procedure(7).goTo(2, 5);

        procedure.performSection(1, 3);

        assertEquals(Arrays.asList(1, 2, 5, 6, 7), procedure.executed);
    }
}
