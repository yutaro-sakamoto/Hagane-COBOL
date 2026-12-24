/*
 * Copyright (C) 2026 TOKYO SYSTEM HOUSE Co., Ltd.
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
package org.haganecobol.libcobj.file;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;

import java.nio.file.Files;
import org.haganecobol.libcobj.common.CobolUtil;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.ValueSource;

/** The statements for ORGANIZATION RELATIVE. */
class CobolRelativeFileTest extends FileStatementTestBase {
    private static final int SEQUENTIAL = CobolFile.COB_ACCESS_SEQUENTIAL;
    private static final int RANDOM = CobolFile.COB_ACCESS_RANDOM;
    private static final int DYNAMIC = CobolFile.COB_ACCESS_DYNAMIC;

    private final AbstractCobolField key = num(4, 0);

    private FileSpec spec(int access) {
        return new FileSpec(CobolFile.COB_ORG_RELATIVE, path("r")).relativeKey(access, key);
    }

    private static String slot(String data) {
        return "\0\0\0\0\0\0\0\4" + data;
    }

    private void create(String... records) throws Exception {
        CobolFile file = spec(SEQUENTIAL).build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        for (String s : records) {
            assertEquals("00", write(file, s, 0));
        }
        close(file);
    }

    private String read(CobolFile file, int number) {
        key.setInt(number);
        file.read(key, status, 0);
        return get(status);
    }

    private String write(CobolFile file, int number, String value) throws Exception {
        key.setInt(number);
        return write(file, value, 0);
    }

    private String rewrite(CobolFile file, int number, String value) {
        key.setInt(number);
        set(file.record, value);
        file.rewrite(file.record, 0, status);
        return get(status);
    }

    private String delete(CobolFile file, int number) {
        key.setInt(number);
        file.delete(status);
        return get(status);
    }

    @Test
    void sequentialWriteNumbersTheRecordsFromOne() throws Exception {
        CobolFile file = spec(SEQUENTIAL).build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        for (int i = 1; i <= 3; i++) {
            assertEquals("00", write(file, "REC" + i, 0));
            assertEquals(i, key.getInt());
        }
        close(file);
        assertEquals(slot("REC1") + slot("REC2") + slot("REC3"), content("r"));
    }

    @Test
    void sequentialWriteWorksWithoutARelativeKey() throws Exception {
        CobolFile file =
                new FileSpec(CobolFile.COB_ORG_RELATIVE, path("r"))
                        .relativeKey(SEQUENTIAL, null)
                        .build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        assertEquals("00", write(file, "AAAA", 0));
        close(file);
        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", readNext(file));
        assertEquals("AAAA", get(file.record));
        assertEquals("10", readNext(file));
        close(file);
    }

    @Test
    void openExtendContinuesTheNumbering() throws Exception {
        create("AAAA", "BBBB");
        CobolFile file = spec(SEQUENTIAL).build();
        open(file, CobolFile.COB_OPEN_EXTEND);
        assertEquals("00", write(file, "CCCC", 0));
        assertEquals(3, key.getInt());
        close(file);
        assertEquals(slot("AAAA") + slot("BBBB") + slot("CCCC"), content("r"));
    }

    @Test
    void sequentialReadSkipsEmptySlotsAndSetsTheKey() throws Exception {
        CobolFile file = spec(RANDOM).build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        assertEquals("00", write(file, 2, "BBBB"));
        assertEquals("00", write(file, 5, "EEEE"));
        close(file);

        file = spec(SEQUENTIAL).build();
        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", readNext(file));
        assertEquals("BBBB", get(file.record));
        assertEquals(2, key.getInt());
        assertEquals("00", readNext(file));
        assertEquals("EEEE", get(file.record));
        assertEquals(5, key.getInt());
        assertEquals("10", readNext(file));
        assertEquals("46", readNext(file));
        close(file);
    }

    @Test
    void aRecordNumberTooLargeForTheKeyItemIsReported() throws Exception {
        create("1", "2", "3", "4", "5", "6", "7", "8", "9", "10");
        AbstractCobolField shortKey = num(1, 0);
        CobolFile file =
                new FileSpec(CobolFile.COB_ORG_RELATIVE, path("r"))
                        .relativeKey(SEQUENTIAL, shortKey)
                        .build();
        open(file, CobolFile.COB_OPEN_INPUT);
        for (int i = 1; i <= 9; i++) {
            assertEquals("00", readNext(file));
            assertEquals(i, shortKey.getInt());
        }
        assertEquals("14", readNext(file));
        close(file);
    }

    @Test
    void randomAccessUsesTheRelativeKey() throws Exception {
        create("AAAA", "BBBB", "CCCC");
        CobolFile file = spec(RANDOM).build();
        open(file, CobolFile.COB_OPEN_I_O);
        assertEquals("00", read(file, 3));
        assertEquals("CCCC", get(file.record));
        assertEquals("00", read(file, 1));
        assertEquals("AAAA", get(file.record));
        assertEquals("23", read(file, 4));
        assertEquals("23", read(file, 0));

        assertEquals("22", write(file, 2, "XXXX"), "the slot is in use");
        assertEquals("21", write(file, 0, "XXXX"), "the number must be positive");
        assertEquals("00", write(file, 4, "DDDD"));

        assertEquals("00", rewrite(file, 2, "bbbb"));
        assertEquals("23", rewrite(file, 9, "XXXX"));
        assertEquals("23", rewrite(file, 0, "XXXX"));
        close(file);
        assertEquals(slot("AAAA") + slot("bbbb") + slot("CCCC") + slot("DDDD"), content("r"));
    }

    @Test
    void aDeletedSlotCanBeReused() throws Exception {
        create("AAAA", "BBBB", "CCCC");
        CobolFile file = spec(DYNAMIC).build();
        open(file, CobolFile.COB_OPEN_I_O);
        assertEquals("00", delete(file, 2));
        assertEquals("23", read(file, 2));
        assertEquals("23", delete(file, 9));
        assertEquals("23", delete(file, 0));
        assertEquals("00", write(file, 2, "bbbb"));
        assertEquals("00", read(file, 2));
        assertEquals("bbbb", get(file.record));
        close(file);
    }

    @Test
    void sequentialAccessUpdatesTheRecordReadLast() throws Exception {
        create("AAAA", "BBBB", "CCCC");
        CobolFile file = spec(SEQUENTIAL).build();
        open(file, CobolFile.COB_OPEN_I_O);
        file.delete(status);
        assertStatus("43", file);
        readNext(file);
        file.delete(status);
        assertStatus("00", file);
        assertEquals("00", readNext(file));
        assertEquals("BBBB", get(file.record));
        set(file.record, "bbbb");
        file.rewrite(file.record, 0, status);
        assertStatus("00", file);
        assertEquals("00", readNext(file));
        assertEquals("CCCC", get(file.record));
        close(file);

        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", readNext(file));
        assertEquals("bbbb", get(file.record));
        assertEquals("00", readNext(file));
        assertEquals("CCCC", get(file.record));
        close(file);
    }

    @ParameterizedTest
    @CsvSource({
        CobolFile.COB_EQ + ",2,BBBB",
        CobolFile.COB_GE + ",2,BBBB",
        CobolFile.COB_GT + ",2,CCCC",
        CobolFile.COB_LE + ",2,BBBB",
        CobolFile.COB_LT + ",2,AAAA"
    })
    void startPositionsTheNextRead(int condition, int number, String expected) throws Exception {
        create("AAAA", "BBBB", "CCCC");
        CobolFile file = spec(DYNAMIC).build();
        open(file, CobolFile.COB_OPEN_INPUT);
        key.setInt(number);
        file.start(condition, key, status);
        assertStatus("00", file);
        assertEquals("00", readNext(file));
        assertEquals(expected, get(file.record));
        close(file);
    }

    @ParameterizedTest
    @CsvSource({CobolFile.COB_EQ + ",4", CobolFile.COB_GE + ",4", CobolFile.COB_GT + ",3"})
    void startBeyondTheLastRecordFails(int condition, int number) throws Exception {
        create("AAAA", "BBBB", "CCCC");
        CobolFile file = spec(DYNAMIC).build();
        open(file, CobolFile.COB_OPEN_INPUT);
        key.setInt(number);
        file.start(condition, key, status);
        assertStatus("23", file);
        close(file);
    }

    @Test
    void anOpenFileIsProtectedFromOtherRunUnits() throws Exception {
        create("AAAA");
        CobolFile file = spec(DYNAMIC).build();
        FileSpec other = spec(DYNAMIC);
        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("00", openInOtherRunUnit(other, CobolFile.COB_OPEN_INPUT, 0));
        assertEquals("61", openInOtherRunUnit(other, CobolFile.COB_OPEN_OUTPUT, 0));
        assertEquals("61", openInOtherRunUnit(other, CobolFile.COB_OPEN_INPUT, 1));
        assertEquals("00", readNext(file));
        assertEquals("AAAA", get(file.record), "the rejected OPEN OUTPUT keeps the records");
        close(file);
        assertEquals("00", openInOtherRunUnit(other, CobolFile.COB_OPEN_OUTPUT, 0));
        assertEquals("", content("r"));
    }

    @ParameterizedTest
    @ValueSource(ints = {CobolFile.COB_OPEN_INPUT, CobolFile.COB_OPEN_I_O})
    void openOfAMissingFileFails(int mode) {
        CobolFile file = spec(DYNAMIC).build();
        file.open(mode, 0, status);
        assertStatus("35", file);
        assertFalse(Files.exists(tempDir.resolve("r")));
    }

    @Test
    void openOfADirectoryIsDenied() throws Exception {
        Files.createDirectory(tempDir.resolve("r"));
        CobolFile file = spec(DYNAMIC).build();
        file.open(CobolFile.COB_OPEN_I_O, 0, status);
        assertStatus("37", file);
    }

    @Test
    void anOptionalMissingFileBehavesAsEmpty() {
        CobolFile file = spec(DYNAMIC).optional().build();
        file.open(CobolFile.COB_OPEN_INPUT, 0, status);
        assertStatus("05", file);
        assertEquals("10", readNext(file));
        file.start(CobolFile.COB_EQ, key, status);
        assertStatus("23", file);
        close(file);
    }

    @ParameterizedTest
    @CsvSource({
        "OC_IO_CREATES," + CobolFile.COB_OPEN_I_O,
        "OC_EXTEND_CREATES," + CobolFile.COB_OPEN_EXTEND
    })
    void missingFilesAreCreatedIfConfigured(String variable, int mode) throws Exception {
        CobolUtil.setEnv(variable, "yes");
        CobolFile file = spec(DYNAMIC).build();
        open(file, mode);
        close(file);
        assertEquals("", content("r"));
    }

    @ParameterizedTest
    @CsvSource({
        CobolFile.COB_CLOSE_LOCK + ",00,38",
        CobolFile.COB_CLOSE_NO_REWIND + ",07,00",
        CobolFile.COB_CLOSE_UNIT + ",07,41"
    })
    void closeOptionsDecideWhetherTheFileCanBeReopened(int opt, String closed, String reopened)
            throws Exception {
        create("AAAA");
        CobolFile file = spec(DYNAMIC).build();
        open(file, CobolFile.COB_OPEN_INPUT);
        file.close(opt, status);
        assertStatus(closed, file);
        file.open(CobolFile.COB_OPEN_INPUT, 0, status);
        assertStatus(reopened, file);
        file.close(CobolFile.COB_CLOSE_NORMAL, status);
    }

    @Test
    void invalidLinageValuesAreRejected() {
        FileSpec spec = spec(DYNAMIC);
        spec.features = CobolFile.COB_SELECT_LINAGE;
        CobolFile file = spec.build();
        Linage linage = new Linage();
        linage.setLinage(num(3, 0));
        linage.setLinageCtr(num(3, 9));
        file.setLinorkeyptr(linage);
        file.open(CobolFile.COB_OPEN_OUTPUT, 0, status);
        assertStatus("57", file);
        linage.getLinage().setInt(10);
        open(file, CobolFile.COB_OPEN_OUTPUT);
        assertEquals(1, linage.getLinageCtr().getInt());
        close(file);
    }

    @Test
    void ioErrorsArePermanentErrors() throws Exception {
        create("AAAA", "BBBB");
        CobolFile file = spec(DYNAMIC).build();
        open(file, CobolFile.COB_OPEN_I_O);
        ((CobolRelativeFile) file).fp.close();
        assertEquals("30", readNext(file));
        file.start(CobolFile.COB_EQ, key, status);
        assertStatus("30", file);
        close(file);

        file = spec(SEQUENTIAL).build();
        open(file, CobolFile.COB_OPEN_OUTPUT);
        ((CobolRelativeFile) file).fp.close();
        assertEquals("30", write(file, "AAAA", 0));
        close(file);
    }

    @Test
    void aTruncatedRecordIsAPermanentError() throws Exception {
        put("r", slot("AAAA") + slot("BB"));
        CobolFile file = spec(DYNAMIC).build();
        open(file, CobolFile.COB_OPEN_INPUT);
        assertEquals("30", read(file, 2));
        assertEquals("00", read(file, 1));
        assertEquals("30", readNext(file));
        close(file);
    }
}
