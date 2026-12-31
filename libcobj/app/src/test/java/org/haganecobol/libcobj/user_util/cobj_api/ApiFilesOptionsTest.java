package org.haganecobol.libcobj.user_util.cobj_api;

import static org.junit.jupiter.api.Assertions.*;

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

/** The options of cobj-api and the files generated with them. */
class ApiFilesOptionsTest {
    private static final String JSON =
            "{\"program_id\": \"%s\", \"procedure_division_using_parameters\": ["
                    + "{\"variable_name\": \"IN-CODE\", \"java_type\": \"int\"},"
                    + "{\"variable_name\": \"OUT-NAME\", \"java_type\": \"String\"}]}";

    @TempDir Path directory;

    @BeforeEach
    @AfterEach
    void resetOptions() {
        ApiFilesOptions.packageName = null;
        ApiFilesOptions.outputDir = null;
        ApiFilesOptions.filePath = null;
    }

    private static void assertOptions(String packageName, String outputDir, String filePath) {
        assertEquals(packageName, ApiFilesOptions.packageName);
        assertEquals(outputDir, ApiFilesOptions.outputDir);
        assertEquals(filePath, ApiFilesOptions.filePath);
    }

    @Test
    void fileIsTheOnlyRequiredArgument() {
        ApiFilesOptions.getOptions(new String[] {"a.json"});
        assertOptions(null, null, "a.json");
    }

    @Test
    void longOptionsTakeTheirValuesAfterEqualSigns() {
        ApiFilesOptions.getOptions(
                new String[] {"-java-package=com.example", "--output-dir=out", "a.json"});
        assertOptions("com.example", "out", "a.json");
    }

    @Test
    void shortOptionTakesTheNextArgument() {
        ApiFilesOptions.getOptions(
                new String[] {"-o", "out", "-java-package=com.example", "a.json"});
        assertOptions("com.example", "out", "a.json");
    }

    @Test
    void filesAreGeneratedInTheOutputDirectory() throws IOException {
        Path json = directory.resolve("SAMPLE.json");
        Files.write(json, String.format(JSON, "SAMPLE").getBytes(StandardCharsets.US_ASCII));
        ApiFiles.main(
                new String[] {
                    "-java-package=com.example.api", "-o", directory.toString(), json.toString()
                });

        String controller = read("SAMPLEController.java");
        assertTrue(controller.startsWith("package com.example.api;"));
        assertTrue(controller.contains("@RequestMapping(\"/SAMPLE\")"));
        assertTrue(controller.contains("public class SAMPLEController {"));
        assertTrue(
                controller.contains(
                        "@RequestParam(value = \"IN_CODE\", defaultValue = \"0\") int IN_CODE,"));
        assertTrue(
                controller.contains(
                        "@RequestParam(value = \"OUT_NAME\", defaultValue = \"\") String"
                                + " OUT_NAME"));
        assertTrue(
                controller.contains(
                        "return SAMPLEExecute(SAMPLERecord.IN_CODE(), SAMPLERecord.OUT_NAME());"));
        assertTrue(controller.contains("SAMPLECobol.execute(IN_CODE, OUT_NAME);"));
        assertTrue(controller.contains("IN_CODE = result.getInt(1);"));
        assertTrue(controller.contains("OUT_NAME = result.getString(2);"));

        String record = read("SAMPLERecord.java");
        assertTrue(record.startsWith("package com.example.api;"));
        assertTrue(
                record.contains(
                        "public record SAMPLERecord(int statuscode, int IN_CODE, String"
                                + " OUT_NAME)"));
        assertTrue(record.contains("this(200, 0, \"\");"));
    }

    private String read(String name) throws IOException {
        return new String(Files.readAllBytes(directory.resolve(name)), StandardCharsets.US_ASCII);
    }
}
