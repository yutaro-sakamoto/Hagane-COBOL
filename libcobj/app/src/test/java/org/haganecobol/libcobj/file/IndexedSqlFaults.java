package org.haganecobol.libcobj.file;

import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;
import java.lang.reflect.Proxy;
import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.SQLException;
import java.sql.Statement;
import org.sqlite.SQLiteErrorCode;

/**
 * Makes the SQL operations of an opened INDEXED file fail.
 *
 * <p>An operation is either the name of a method of {@link Connection} ({@code "commit"}) or the
 * beginning of the SQL text that is executed ({@code "insert into table0"}).
 */
final class IndexedSqlFaults {
    private String operation;
    private int remaining;
    private int errorCode;

    private IndexedSqlFaults() {}

    static IndexedSqlFaults install(CobolIndexedFile file) {
        IndexedSqlFaults faults = new IndexedSqlFaults();
        Connection connection = faults.wrap(Connection.class, file.filei.connection, null);
        file.filei.connection = connection;
        file.filei.statementCache = new IndexedStatementCache(connection);
        return faults;
    }

    void fail(String operation, SQLiteErrorCode code) {
        this.operation = operation;
        this.errorCode = code.code;
        this.remaining = Integer.MAX_VALUE;
    }

    void failOnce(String operation, SQLiteErrorCode code) {
        fail(operation, code);
        this.remaining = 1;
    }

    void clear() {
        this.operation = null;
    }

    private <T> T wrap(Class<T> type, T target, String sql) {
        return type.cast(
                Proxy.newProxyInstance(
                        IndexedSqlFaults.class.getClassLoader(),
                        new Class<?>[] {type},
                        (proxy, method, args) -> invoke(target, sql, method, args)));
    }

    private Object invoke(Object target, String sql, Method method, Object[] args)
            throws Throwable {
        String name = method.getName();
        String text = sql;
        if (target instanceof Statement && args != null && args[0] instanceof String) {
            text = (String) args[0];
        }
        boolean executes = target instanceof Statement && name.startsWith("execute");
        failIfRequested(executes && text != null ? text : name);
        try {
            Object result = method.invoke(target, args);
            if (result instanceof PreparedStatement) {
                return wrap(PreparedStatement.class, (PreparedStatement) result, (String) args[0]);
            }
            if (result instanceof Statement) {
                return wrap(Statement.class, (Statement) result, null);
            }
            return result;
        } catch (InvocationTargetException e) {
            throw e.getCause();
        }
    }

    private void failIfRequested(String attempted) throws SQLException {
        if (this.operation != null && this.remaining > 0 && attempted.startsWith(this.operation)) {
            --this.remaining;
            throw new SQLException("injected failure: " + attempted, null, this.errorCode);
        }
    }
}
