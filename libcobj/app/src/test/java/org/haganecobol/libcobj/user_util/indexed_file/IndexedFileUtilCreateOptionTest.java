package org.haganecobol.libcobj.user_util.indexed_file;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import java.util.stream.Collectors;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;
import org.junit.jupiter.params.ParameterizedTest;
import org.junit.jupiter.params.provider.CsvSource;

/** The options {@code --size} and {@code --key} of {@code cobj-idx create}. */
class IndexedFileUtilCreateOptionTest {
    @TempDir Path tempDir;

    private static String describe(List<CobolFileKeyInfo> keys) {
        return keys.stream()
                .map(k -> k.offset + "+" + k.size + (k.duplicate ? " dup" : ""))
                .collect(Collectors.joining(" "));
    }

    private void assertRejected(String expected, String... options) {
        String path = tempDir.resolve("a.idx").toString();
        String[] args = new String[options.length + 2];
        args[0] = "create";
        args[1] = path;
        System.arraycopy(options, 0, args, 2, options.length);
        Exception e =
                assertThrows(
                        IllegalArgumentException.class, () -> IndexedFileUtilHarness.create(args));
        assertEquals(expected, e.getMessage());
        assertFalse(Files.exists(Path.of(path)));
    }

    @ParameterizedTest
    @CsvSource(
            delimiter = '|',
            value = {
                "1,2 | 1+2",
                "2,2:5,4:d15,5 | 2+2 5+4 15+5 dup",
                "10,20:d30,1:31,9 | 10+20 30+1 dup 31+9",
            })
    void parseKeys(String option, String expected) throws Exception {
        assertEquals(
                expected,
                describe(
                        IndexedFileUtilHarness.parseKeys(
                                IndexedFileUtilHarness.parse("-k", option))));
    }

    @ParameterizedTest
    @CsvSource(
            delimiter = '|',
            value = {
                "0,2 | key offsets must be greater than 0: 0,2",
                "01,2 | key offsets must not start with 0: 01,2",
                "1,0 | key sizes must be greater than 0: 1,0",
                "1,02 | key sizes must not start with 0: 1,02",
                "1,2:d0,2 | key offsets must be greater than 0: 1,2:d0,2",
                "1,2:3,0 | key sizes must be greater than 0: 1,2:3,0",
                "d1,2:3,1 | the first key (primary key) must not be a duplicate key.",
                "1 | invalid key information: 1",
                "1,2:x3,1 | invalid key information: 1,2:x3,1",
                "1,2, | invalid key information: 1,2,",
                "1,11 | invalid key information: offset=1, size=11, record size=10",
                "1,2:10,2 | invalid key information: offset=10, size=2, record size=10",
                "1,3:3,1 | keys overlap: 3,1 and 1,3",
                "4,2:1,4 | keys overlap: 1,4 and 4,2",
            })
    void invalidKeys(String option, String expected) {
        assertRejected(expected, "-s", "10", "-k", option);
    }

    @Test
    void theLastKeyMayEndAtTheEndOfTheRecord() throws Exception {
        Path path = tempDir.resolve("a.idx");
        try (IndexedFileUtilHarness harness = new IndexedFileUtilHarness()) {
            IndexedFileUtilHarness.create("create", path.toString(), "-s", "10", "-k", "1,2:3,8");
            IndexedFileUtilHarness.info(path);
            assertEquals(
                    "Size of a record: 10\n"
                            + "Number of records: 0\n"
                            + "Primary key position: 1-2\n"
                            + "Alternate key position (No duplicate): 3-10\n",
                    harness.out());
        }
    }

    @ParameterizedTest
    @CsvSource({"0", "-1", "abc", "1.5", "99999999999"})
    void invalidRecordSizes(String size) {
        assertRejected("invalid record size: " + size, "-k", "1,1", "--size=" + size);
    }

    @Test
    void missingArguments() {
        assertRejected("no record size is specified.", "-k", "1,1");
        assertRejected("no key information is specified.", "-s", "10");
        Exception e =
                assertThrows(
                        IllegalArgumentException.class,
                        () -> IndexedFileUtilHarness.create("create", "-s", "10", "-k", "1,1"));
        assertEquals("no indexed file is specified.", e.getMessage());
    }
}
