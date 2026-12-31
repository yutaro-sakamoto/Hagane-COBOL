package org.haganecobol.libcobj.file;

import java.nio.charset.StandardCharsets;
import java.nio.file.Path;
import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Statement;
import java.util.Arrays;
import org.haganecobol.libcobj.common.CobolModule;
import org.haganecobol.libcobj.data.AbstractCobolField;
import org.haganecobol.libcobj.data.CobolDataStorage;
import org.haganecobol.libcobj.data.CobolFieldAttribute;
import org.haganecobol.libcobj.data.CobolFieldFactory;
import org.haganecobol.libcobj.exceptions.CobolRuntimeException;
import org.haganecobol.libcobj.exceptions.CobolStopRunException;

/**
 * An INDEXED file with a fixed layout, driven like the code cobj generates.
 *
 * <pre>
 * 01 REC.
 *   03 PRIMARY-KEY  PIC X(3).
 *   03 UNIQUE-KEY   PIC X(2).  *&gt; ALTERNATE RECORD KEY
 *   03 DUP-KEY      PIC X(1).  *&gt; ALTERNATE RECORD KEY WITH DUPLICATES
 *   03 DATA-ITEM    PIC X(4).
 * </pre>
 */
final class IndexedTestFile {
    static final int PRIMARY = 0;
    static final int UNIQUE = 1;
    static final int DUP = 2;
    static final int RECORD_SIZE = 10;

    static final int SEQUENTIAL = CobolFile.COB_ACCESS_SEQUENTIAL;
    static final int DYNAMIC = CobolFile.COB_ACCESS_DYNAMIC;

    // The exception codes of EXCEPTION-STATUS
    static final int EC_I_O_AT_END = 0x0501;
    static final int EC_I_O_INVALID_KEY = 0x0506;
    static final int EC_I_O_PERMANENT_ERROR = 0x0509;
    static final int EC_I_O_RECORD_OPERATION = 0x050A;

    private static final int[][] KEY_LAYOUT = {{0, 3, 0}, {3, 2, 0}, {5, 1, 1}};

    final CobolIndexedFile file;
    private final CobolDataStorage storage;
    private final AbstractCobolField[] keyFields;

    IndexedTestFile(Path path, int accessMode, int lockMode, boolean optional, int keyCount) {
        this.storage = new CobolDataStorage(new byte[RECORD_SIZE]);
        this.storage.memset((byte) ' ', RECORD_SIZE);
        AbstractCobolField record = alphanumeric(RECORD_SIZE, this.storage);
        this.keyFields = new AbstractCobolField[keyCount];
        CobolFileKey[] keys = new CobolFileKey[keyCount];
        for (int i = 0; i < keyCount; ++i) {
            this.keyFields[i] =
                    alphanumeric(
                            KEY_LAYOUT[i][1], this.storage.getSubDataStorage(KEY_LAYOUT[i][0]));
            keys[i] = new CobolFileKey();
            keys[i].setOffset(KEY_LAYOUT[i][0]);
            keys[i].setField(this.keyFields[i]);
            keys[i].setFlag(KEY_LAYOUT[i][2]);
        }
        byte[] pathBytes = path.toString().getBytes(AbstractCobolField.charSetSJIS);
        this.file =
                (CobolIndexedFile)
                        CobolFileFactory.makeCobolFileInstance(
                                "IDX",
                                new byte[4],
                                alphanumeric(pathBytes.length, new CobolDataStorage(pathBytes)),
                                record,
                                null,
                                RECORD_SIZE,
                                RECORD_SIZE,
                                keyCount,
                                keys,
                                (char) CobolFile.COB_ORG_INDEXED,
                                (char) accessMode,
                                (char) lockMode,
                                (char) 0,
                                optional,
                                (char) 0,
                                (char) 0,
                                false,
                                false,
                                false,
                                (char) 0,
                                false,
                                (char) 1,
                                false,
                                false,
                                (char) 0);
    }

    IndexedTestFile(Path path, int accessMode, int keyCount) {
        this(path, accessMode, CobolFile.COB_LOCK_MANUAL, false, keyCount);
    }

    static AbstractCobolField alphanumeric(int size, CobolDataStorage storage) {
        return CobolFieldFactory.makeCobolField(
                size, storage, new CobolFieldAttribute(33, 0, 0, 0, null));
    }

    /** Prepares the current thread as a run unit. */
    static void enterRunUnit() {
        CobolModule.push(
                new CobolModule(null, null, null, null, 0, '.', '$', ',', 1, 1, 1, 0, null));
    }

    /** Drops everything the current thread holds as a run unit. */
    static void leaveRunUnit() {
        CobolFile.resetThreadState();
        CobolModule.resetThreadState();
        CobolRuntimeException.resetThreadState();
        CobolIndexedFile.resetRunUnitId();
    }

    /** Creates the file with the records, and leaves it closed. */
    static void create(Path path, int keyCount, String... records) {
        IndexedTestFile f = new IndexedTestFile(path, DYNAMIC, keyCount);
        requireSuccess(f.open(CobolFile.COB_OPEN_OUTPUT));
        for (String record : records) {
            requireSuccess(f.write(record));
        }
        requireSuccess(f.close());
    }

    private static void requireSuccess(String status) {
        if (!"00".equals(status)) {
            throw new IllegalStateException("unexpected FILE STATUS " + status);
        }
    }

    /** Runs a query from another connection and returns the first column of the first row. */
    static String query(Path path, String sql) throws SQLException {
        try (Connection c = DriverManager.getConnection("jdbc:sqlite:" + path);
                Statement st = c.createStatement();
                ResultSet rs = st.executeQuery(sql)) {
            return rs.next() ? rs.getString(1) : null;
        }
    }

    static void execute(Path path, String... statements) throws SQLException {
        try (Connection c = DriverManager.getConnection("jdbc:sqlite:" + path);
                Statement st = c.createStatement()) {
            for (String sql : statements) {
                st.executeUpdate(sql);
            }
        }
    }

    String status() {
        return new String(this.file.file_status, 0, 2, StandardCharsets.US_ASCII);
    }

    String record() {
        return new String(this.storage.getByteArray(0, RECORD_SIZE), StandardCharsets.ISO_8859_1);
    }

    void setRecord(String record) {
        byte[] bytes = Arrays.copyOf(record.getBytes(StandardCharsets.ISO_8859_1), RECORD_SIZE);
        this.storage.memcpy(bytes, RECORD_SIZE);
    }

    AbstractCobolField key(int index, String value) {
        this.keyFields[index].getDataStorage().memcpy(value.getBytes(StandardCharsets.ISO_8859_1));
        return this.keyFields[index];
    }

    /** A key field that covers only the head of the key (START with a shorter data item). */
    AbstractCobolField keyHead(int index, String head) {
        CobolDataStorage keyStorage = this.keyFields[index].getDataStorage();
        keyStorage.memcpy(head.getBytes(StandardCharsets.ISO_8859_1));
        return alphanumeric(head.length(), keyStorage);
    }

    String open(int mode) {
        this.file.open(mode, 0, null);
        return status();
    }

    String close() {
        this.file.close(CobolFile.COB_CLOSE_NORMAL, null);
        return status();
    }

    String write(String record) {
        setRecord(record);
        try {
            this.file.write(this.file.record, 0, null);
        } catch (CobolStopRunException e) {
            throw new IllegalStateException(e);
        }
        return status();
    }

    String rewrite(String record) {
        setRecord(record);
        this.file.rewrite(this.file.record, 0, null);
        return status();
    }

    String delete() {
        this.file.delete(null);
        return status();
    }

    String delete(String primaryKey) {
        key(PRIMARY, primaryKey);
        return delete();
    }

    String read(int index, String value, int readOpts) {
        this.file.read(key(index, value), null, readOpts);
        return status();
    }

    String read(int index, String value) {
        return read(index, value, 0);
    }

    String start(int cond, AbstractCobolField key) {
        this.file.start(cond, key, null);
        return status();
    }

    /** READ NEXT. Returns the record if it succeeds, the FILE STATUS otherwise. */
    String next() {
        return sequentialRead(CobolFile.COB_READ_NEXT);
    }

    /** READ PREVIOUS. Returns the record if it succeeds, the FILE STATUS otherwise. */
    String previous() {
        return sequentialRead(CobolFile.COB_READ_PREVIOUS);
    }

    String sequentialRead(int readOpts) {
        this.file.read(0, null, readOpts);
        return "00".equals(status()) ? record() : status();
    }
}
