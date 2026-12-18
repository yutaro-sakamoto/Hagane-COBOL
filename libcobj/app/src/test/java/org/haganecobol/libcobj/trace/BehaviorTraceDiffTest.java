package org.haganecobol.libcobj.trace;

import static org.junit.jupiter.api.Assertions.*;

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.PrintStream;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

class BehaviorTraceDiffTest {

    private static final String ENTER = "{\"ev\":\"enter\",\"prog\":\"prog\"}";
    private static final String DISPLAY_A =
            "{\"ev\":\"display\",\"to\":\"stdout\",\"data\":\"410a\",\"text\":\"A\\n\"}";
    private static final String DISPLAY_B =
            "{\"ev\":\"display\",\"to\":\"stdout\",\"data\":\"420a\",\"text\":\"B\\n\"}";
    private static final String STORAGE_X1 =
            "{\"ev\":\"storage\",\"prog\":\"prog\",\"name\":\"X\",\"data\":\"303031\"}";
    private static final String STORAGE_X2 =
            "{\"ev\":\"storage\",\"prog\":\"prog\",\"name\":\"X\",\"data\":\"303032\"}";
    private static final String STORAGE_Y =
            "{\"ev\":\"storage\",\"prog\":\"prog\",\"name\":\"Y\",\"data\":\"20\"}";
    private static final String STOP = "{\"ev\":\"stop\",\"code\":0}";

    @TempDir Path dir;

    private String output;

    private int diff(String[] expected, String[] actual, String... options) throws IOException {
        Path e = dir.resolve("expected.jsonl");
        Path a = dir.resolve("actual.jsonl");
        Files.write(e, String.join("\n", expected).getBytes(StandardCharsets.UTF_8));
        Files.write(a, String.join("\n", actual).getBytes(StandardCharsets.UTF_8));
        String[] args = new String[options.length + 2];
        System.arraycopy(options, 0, args, 0, options.length);
        args[options.length] = e.toString();
        args[options.length + 1] = a.toString();
        ByteArrayOutputStream buffer = new ByteArrayOutputStream();
        int rc = BehaviorTraceDiff.run(args, new PrintStream(buffer, true, "UTF-8"));
        output = new String(buffer.toByteArray(), StandardCharsets.UTF_8);
        return rc;
    }

    @Test
    void identicalTracesMatch() throws IOException {
        String[] trace = {ENTER, DISPLAY_A, STORAGE_X1, STOP};
        assertEquals(BehaviorTraceDiff.EXIT_SAME, diff(trace, trace));
        assertTrue(output.contains("Traces match."));
    }

    @Test
    void displayTextIsNotCompared() throws IOException {
        String otherText =
                "{\"ev\":\"display\",\"to\":\"stdout\",\"data\":\"410a\",\"text\":\"?\"}";
        assertEquals(
                BehaviorTraceDiff.EXIT_SAME,
                diff(new String[] {DISPLAY_A}, new String[] {otherText}));
    }

    @Test
    void differentDisplayIsReported() throws IOException {
        int rc = diff(new String[] {ENTER, DISPLAY_A, STOP}, new String[] {ENTER, DISPLAY_B, STOP});
        assertEquals(BehaviorTraceDiff.EXIT_DIFFERENT, rc);
        assertTrue(output.contains("Event #2 differs"), output);
    }

    @Test
    void missingAndExtraEventsAreReported() throws IOException {
        assertEquals(
                BehaviorTraceDiff.EXIT_DIFFERENT,
                diff(new String[] {ENTER, DISPLAY_A}, new String[] {ENTER}));
        assertTrue(output.contains("ends early"), output);
        assertEquals(
                BehaviorTraceDiff.EXIT_DIFFERENT,
                diff(new String[] {ENTER}, new String[] {ENTER, DISPLAY_A}));
        assertTrue(output.contains("extra events"), output);
    }

    @Test
    void ignoredKindsAreSkipped() throws IOException {
        assertEquals(
                BehaviorTraceDiff.EXIT_SAME,
                diff(new String[] {ENTER, DISPLAY_A}, new String[] {DISPLAY_A}, "--ignore=enter"));
    }

    @Test
    void storageIsComparedPerItemRegardlessOfInterleaving() throws IOException {
        assertEquals(
                BehaviorTraceDiff.EXIT_SAME,
                diff(
                        new String[] {STORAGE_X1, STORAGE_Y, DISPLAY_A},
                        new String[] {DISPLAY_A, STORAGE_Y, STORAGE_X1}));
    }

    @Test
    void differentStorageReportsByteOffset() throws IOException {
        int rc = diff(new String[] {STORAGE_X1}, new String[] {STORAGE_X2});
        assertEquals(BehaviorTraceDiff.EXIT_DIFFERENT, rc);
        assertTrue(output.contains("prog.X differs"), output);
        assertTrue(output.contains("byte offset 2"), output);
    }

    @Test
    void storageOnlyInOneTraceIsANoteUnlessStrict() throws IOException {
        String[] expected = {STORAGE_X1, STORAGE_Y};
        String[] actual = {STORAGE_X1};
        assertEquals(BehaviorTraceDiff.EXIT_SAME, diff(expected, actual));
        assertTrue(output.contains("Note: Storage of prog.Y"), output);
        assertEquals(BehaviorTraceDiff.EXIT_DIFFERENT, diff(expected, actual, "--strict-storage"));
    }

    @Test
    void programWithoutAnyStorageIsADifference() throws IOException {
        assertEquals(
                BehaviorTraceDiff.EXIT_DIFFERENT,
                diff(new String[] {ENTER, STORAGE_X1}, new String[] {ENTER}));
        assertTrue(output.contains("No storage of program prog"), output);
        assertEquals(
                BehaviorTraceDiff.EXIT_DIFFERENT,
                diff(new String[] {ENTER}, new String[] {ENTER, STORAGE_X1}));
        assertEquals(
                BehaviorTraceDiff.EXIT_SAME,
                diff(new String[] {ENTER, STORAGE_X1}, new String[] {ENTER}, "--ignore=storage"));
    }

    @Test
    void ignoredStorageIsSkipped() throws IOException {
        assertEquals(
                BehaviorTraceDiff.EXIT_SAME,
                diff(
                        new String[] {STORAGE_X1},
                        new String[] {STORAGE_X2},
                        "--ignore-storage=prog.X"));
    }

    @Test
    void differentDumpCountIsReported() throws IOException {
        assertEquals(
                BehaviorTraceDiff.EXIT_DIFFERENT,
                diff(new String[] {STORAGE_X1, STORAGE_X1}, new String[] {STORAGE_X1}));
        assertTrue(output.contains("dumped 2 time(s)"), output);
    }

    @Test
    void badArgumentsAndBrokenFilesAreErrors() throws IOException {
        ByteArrayOutputStream buffer = new ByteArrayOutputStream();
        assertEquals(
                BehaviorTraceDiff.EXIT_ERROR,
                BehaviorTraceDiff.run(new String[] {"only-one"}, new PrintStream(buffer)));
        assertEquals(
                BehaviorTraceDiff.EXIT_ERROR,
                diff(new String[] {ENTER}, new String[] {ENTER}, "--unknown"));
        assertEquals(
                BehaviorTraceDiff.EXIT_ERROR,
                diff(new String[] {"not json"}, new String[] {ENTER}));
    }

    @Test
    void lineSeparatorIsNormalized() {
        byte[] crlf = {'A', '\r', '\n'};
        assertArrayEquals(
                new byte[] {'A', '\n'}, BehaviorTrace.normalizeLineSeparator(crlf, "\r\n"));
        byte[] lf = {'A', '\n'};
        assertArrayEquals(lf, BehaviorTrace.normalizeLineSeparator(lf, "\n"));
        assertArrayEquals(lf, BehaviorTrace.normalizeLineSeparator(lf, "\r\n"));
        byte[] empty = {};
        assertArrayEquals(empty, BehaviorTrace.normalizeLineSeparator(empty, "\r\n"));
    }

    @Test
    void hexRoundTrip() {
        byte[] bytes = {0, 1, 0x7f, (byte) 0x80, (byte) 0xff};
        assertEquals("00017f80ff", BehaviorTrace.toHex(bytes));
        assertArrayEquals(bytes, BehaviorTrace.fromHex("00017f80ff"));
    }
}
