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
package org.haganecobol.libcobj.ui;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.ValueSource;

class CobolResultSetTest {

    private final CobolResultSet results =
            new CobolResultSet(
                    7,
                    new CobolResultInt(-3),
                    new CobolResultDouble(1.5),
                    new CobolResultString("abc"));

    @Test
    void resultsAreNumberedFromOne() throws Exception {
        assertEquals(7, results.getReturnCode());
        assertEquals(-3, results.getInt(1));
        assertEquals(1.5, results.getDouble(2));
        assertEquals("abc", results.getString(3));
    }

    @ParameterizedTest
    @ValueSource(ints = {-1, 0, 4})
    void indexOutOfRangeIsRejected(int index) {
        assertThrows(CobolResultSetException.class, () -> results.getInt(index));
        assertThrows(CobolResultSetException.class, () -> results.getDouble(index));
        assertThrows(CobolResultSetException.class, () -> results.getString(index));
        assertThrows(CobolResultSetException.class, () -> new CobolResultSet(0).getInt(index));
    }

    @Test
    void resultOfAnotherTypeIsRejected() {
        assertMessage("'int'", () -> results.getInt(2));
        assertMessage("'double'", () -> results.getDouble(3));
        assertMessage("'String'", () -> results.getString(1));
    }

    private static void assertMessage(
            String type, org.junit.jupiter.api.function.Executable executable) {
        CobolResultSetException e = assertThrows(CobolResultSetException.class, executable);
        assertTrue(e.getMessage().contains(type), e.getMessage());
    }
}
