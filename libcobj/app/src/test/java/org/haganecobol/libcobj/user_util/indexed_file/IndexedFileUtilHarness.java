package org.haganecobol.libcobj.user_util.indexed_file;

import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.PrintStream;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;
import java.nio.charset.StandardCharsets;
import java.nio.file.Path;
import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Statement;
import java.util.List;
import java.util.Optional;
import org.apache.commons.cli.CommandLine;
import org.apache.commons.cli.DefaultParser;
import org.apache.commons.cli.Options;
import org.apache.commons.cli.ParseException;
import org.haganecobol.libcobj.common.CobolModule;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.file.CobolFile;
import org.haganecobol.libcobj.file.CobolIndexedFile;
import org.haganecobol.libcobj.file.SqliteNativeLibrary;

/**
 * Runs the sub commands of cobj-idx in the JVM of the tests.
 *
 * <p>The methods of {@link IndexedFileUtilMain} are called by reflection, because its only entry
 * point, {@code main}, always ends with {@link System#exit}.
 */
final class IndexedFileUtilHarness implements AutoCloseable {
    private final PrintStream originalOut = System.out;
    private final PrintStream originalErr = System.err;
    private final InputStream originalIn = System.in;
    private final ByteArrayOutputStream out = new ByteArrayOutputStream();
    private final ByteArrayOutputStream err = new ByteArrayOutputStream();

    IndexedFileUtilHarness() {
        SqliteNativeLibrary.prepare();
        System.setOut(new PrintStream(out, true));
        System.setErr(new PrintStream(err, true));
    }

    @Override
    public void close() {
        System.setOut(originalOut);
        System.setErr(originalErr);
        System.setIn(originalIn);
        CobolFile.resetThreadState();
        CobolModule.resetThreadState();
        CobolRuntimeException.resetThreadState();
        CobolIndexedFile.resetRunUnitId();
    }

    String out() {
        return new String(out.toByteArray(), StandardCharsets.ISO_8859_1);
    }

    /** The error messages, one per line. */
    String err() {
        return err.toString().replace(System.lineSeparator(), "\n");
    }

    void setIn(String input) {
        System.setIn(new ByteArrayInputStream(input.getBytes(StandardCharsets.ISO_8859_1)));
    }

    static CommandLine parse(String... args) throws ParseException {
        Options options = new Options();
        options.addOption("n", "new", false, "");
        options.addOption("s", "size", true, "");
        options.addOption("k", "key", true, "");
        return new DefaultParser().parse(options, args);
    }

    private static Object call(String name, Class<?>[] types, Object... args) throws Exception {
        Method method = IndexedFileUtilMain.class.getDeclaredMethod(name, types);
        method.setAccessible(true);
        try {
            return method.invoke(null, args);
        } catch (InvocationTargetException e) {
            if (e.getCause() instanceof Exception) {
                throw (Exception) e.getCause();
            }
            throw e;
        }
    }

    /** The {@code create} sub command. Its errors are exceptions, which main turns into messages. */
    static void create(String... args) throws Exception {
        CommandLine cmd = parse(args);
        String[] rest = cmd.getArgs();
        call(
                "validateCreateCommandArgs",
                new Class<?>[] {String[].class, CommandLine.class},
                rest,
                cmd);
        int size = (int) call("parseRecordSize", new Class<?>[] {CommandLine.class}, cmd);
        List<CobolFileKeyInfo> keys = parseKeys(cmd);
        call("validateKeyInfoList", new Class<?>[] {List.class, int.class}, keys, size);
        call(
                "processCreateIndexedFile",
                new Class<?>[] {String.class, int.class, List.class, CommandLine.class},
                rest[1],
                size,
                keys,
                cmd);
    }

    @SuppressWarnings("unchecked")
    static List<CobolFileKeyInfo> parseKeys(CommandLine cmd) throws Exception {
        return (List<CobolFileKeyInfo>)
                call("parseKeyOptions", new Class<?>[] {CommandLine.class}, cmd);
    }

    static void help() throws Exception {
        call("printHelpMessage", new Class<?>[] {});
    }

    static int info(Path file) throws Exception {
        return (int) call("processInfoCommand", new Class<?>[] {String.class}, file.toString());
    }

    static void migrate(Path file) throws Exception {
        call("migrateIndexedFile", new Class<?>[] {String.class}, file.toString());
    }

    static void unlock(Path file) throws Exception {
        call("unlockIndexedFile", new Class<?>[] {String.class}, file.toString());
    }

    /** The {@code load} sub command. {@code input} is null to read the standard input. */
    static int load(Path file, boolean deleteBeforeLoading, UserDataFormat format, Path input)
            throws Exception {
        return (int)
                call(
                        "processLoadCommand",
                        new Class<?>[] {
                            String.class, boolean.class, UserDataFormat.class, Optional.class
                        },
                        file.toString(),
                        deleteBeforeLoading,
                        format,
                        Optional.ofNullable(input).map(Path::toString));
    }

    /** The {@code unload} sub command. {@code output} is null to write the standard output. */
    static int unload(Path file, UserDataFormat format, Path output) throws Exception {
        return (int)
                call(
                        "processUnloadCommand",
                        new Class<?>[] {String.class, UserDataFormat.class, Optional.class},
                        file.toString(),
                        format,
                        Optional.ofNullable(output).map(Path::toString));
    }

    static String query(Path file, String sql) throws SQLException {
        try (Connection c = DriverManager.getConnection("jdbc:sqlite:" + file);
                Statement st = c.createStatement();
                ResultSet rs = st.executeQuery(sql)) {
            return rs.next() ? rs.getString(1) : null;
        }
    }

    static void execute(Path file, String... statements) throws SQLException {
        try (Connection c = DriverManager.getConnection("jdbc:sqlite:" + file);
                Statement st = c.createStatement()) {
            for (String sql : statements) {
                st.executeUpdate(sql);
            }
        }
    }
}
