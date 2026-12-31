package org.haganecobol.libcobj.user_util.indexed_file;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.io.ByteArrayInputStream;
import java.io.InputStream;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Optional;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;
import org.junit.jupiter.params.provider.EnumSource;

/** Readers of the input data of {@code cobj-idx load}. The record size is 3 in all tests. */
class RecordReaderTest {
    private static final int RECORD_SIZE = 3;

    @TempDir Path tempDir;

    private final InputStream originalIn = System.in;

    @AfterEach
    void tearDown() {
        System.setIn(originalIn);
    }

    /** Reads all records, and returns them and the result that ended the loop. */
    private static String readAll(RecordReader reader) {
        StringBuilder result = new StringBuilder();
        CobolDataStorage record = new CobolDataStorage(new byte[RECORD_SIZE]);
        reader.open();
        LoadResult last = reader.read(record);
        while (last == LoadResult.LoadResultSuccess) {
            result.append(
                            new String(
                                    record.getByteArray(0, RECORD_SIZE),
                                    StandardCharsets.ISO_8859_1))
                    .append('/');
            last = reader.read(record);
        }
        reader.close();
        return result.append(last).toString();
    }

    private static String unescape(String s) {
        return s.replace("\\n", "\n").replace("\\r", "\r");
    }

    private String readFile(UserDataFormat format, String content) throws Exception {
        Path file = tempDir.resolve("input");
        Files.write(file, content.getBytes(StandardCharsets.ISO_8859_1));
        return readAll(RecordReader.getInstance(format, RECORD_SIZE, Optional.of(file.toString())));
    }

    private static String readStdin(UserDataFormat format, String content) {
        System.setIn(new ByteArrayInputStream(content.getBytes(StandardCharsets.ISO_8859_1)));
        return readAll(RecordReader.getInstance(format, RECORD_SIZE, Optional.empty()));
    }

    @ParameterizedTest
    @CsvSource({
        "'', AtEnd",
        "abc\\nd f\\n, abc/d f/AtEnd",
        "abc\\r\\ndef, abc/def/AtEnd",
        "abc\\nde\\n, abc/LoadResultDataSizeMismatch",
        "abcd\\n, LoadResultDataSizeMismatch",
        "abc\\n\\n, abc/LoadResultDataSizeMismatch",
    })
    void lineSequential(String content, String expected) throws Exception {
        assertEquals(expected, readFile(UserDataFormat.LINE_SEQUENTIAL, unescape(content)));
        assertEquals(expected, readStdin(UserDataFormat.LINE_SEQUENTIAL, unescape(content)));
    }

    @ParameterizedTest
    @CsvSource({
        "'', AtEnd",
        "abcdef, abc/def/AtEnd",
        // a line break at the end of the data is not a part of a record
        "abcdef\\n, abc/def/AtEnd",
        "abcdef\\r\\n, abc/def/AtEnd",
    })
    void sequential(String content, String expected) throws Exception {
        assertEquals(expected, readFile(UserDataFormat.SEQUENTIAL, unescape(content)));
        assertEquals(expected, readStdin(UserDataFormat.SEQUENTIAL, unescape(content)));
    }

    @ParameterizedTest
    @CsvSource({
        "abcd, abc/LoadResultDataSizeMismatch",
        "abcde, abc/LoadResultDataSizeMismatch",
        "'a\\nb  c', 'a\nb/  c/AtEnd'",
    })
    void sequentialFile(String content, String expected) throws Exception {
        assertEquals(expected, readFile(UserDataFormat.SEQUENTIAL, unescape(content)));
    }

    @Test
    void sequentialStandardInputKeepsFailingAfterASizeMismatch() {
        System.setIn(new ByteArrayInputStream("abcd".getBytes(StandardCharsets.ISO_8859_1)));
        RecordReader reader =
                RecordReader.getInstance(UserDataFormat.SEQUENTIAL, RECORD_SIZE, Optional.empty());
        CobolDataStorage record = new CobolDataStorage(new byte[RECORD_SIZE]);
        reader.open();
        assertEquals(LoadResult.LoadResultDataSizeMismatch, reader.read(record));
        assertEquals(LoadResult.LoadResultDataSizeMismatch, reader.read(record));
        assertEquals(0, record.getByte(0), "the record is not changed");
        reader.close();
    }

    @ParameterizedTest
    @EnumSource(UserDataFormat.class)
    void aFileThatCannotBeOpenedCannotBeRead(UserDataFormat format) {
        RecordReader reader =
                RecordReader.getInstance(
                        format, RECORD_SIZE, Optional.of(tempDir.resolve("missing").toString()));
        reader.open();
        assertEquals(
                LoadResult.LoadResultOther,
                reader.read(new CobolDataStorage(new byte[RECORD_SIZE])));
    }

    @ParameterizedTest
    @EnumSource(UserDataFormat.class)
    void aClosedFileCannotBeRead(UserDataFormat format) throws Exception {
        Path file = Files.write(tempDir.resolve("input"), new byte[] {'a', 'b', 'c'});
        RecordReader reader =
                RecordReader.getInstance(format, RECORD_SIZE, Optional.of(file.toString()));
        reader.open();
        reader.close();
        assertEquals(
                LoadResult.LoadResultOther,
                reader.read(new CobolDataStorage(new byte[RECORD_SIZE])));
    }
}
