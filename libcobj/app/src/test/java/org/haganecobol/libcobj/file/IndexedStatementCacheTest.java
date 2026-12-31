package org.haganecobol.libcobj.file;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotSame;
import static org.junit.jupiter.api.Assertions.assertSame;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.io.ByteArrayOutputStream;
import java.io.PrintStream;
import java.lang.reflect.Proxy;
import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.PreparedStatement;
import java.sql.SQLException;
import org.junit.jupiter.api.AfterEach;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

class IndexedStatementCacheTest {
    private Connection connection;

    @BeforeEach
    void setUp() throws SQLException {
        SqliteNativeLibrary.prepare();
        connection = DriverManager.getConnection("jdbc:sqlite::memory:");
    }

    @AfterEach
    void tearDown() throws SQLException {
        connection.close();
    }

    @Test
    void theSameSqlSharesAStatementUntilTheCacheIsClosed() throws SQLException {
        IndexedStatementCache cache = new IndexedStatementCache(connection);
        PreparedStatement first = cache.get("select 1");
        PreparedStatement another = cache.get("select 2");
        assertSame(first, cache.get("select 1"));
        assertNotSame(first, another);

        cache.closeAll();
        assertTrue(first.isClosed());
        assertTrue(another.isClosed());
        PreparedStatement reopened = cache.get("select 1");
        assertNotSame(first, reopened);
        assertTrue(reopened.executeQuery().next());
        cache.closeAll();
    }

    @Test
    void anInvalidSqlIsNotCached() throws SQLException {
        IndexedStatementCache cache = new IndexedStatementCache(connection);
        assertThrows(SQLException.class, () -> cache.get("select * from later"));
        connection.createStatement().execute("create table later (a integer)");
        assertEquals(1, cache.get("select * from later").getMetaData().getColumnCount());
        cache.closeAll();
    }

    @Test
    void aFailureToCloseAStatementIsReportedToStandardError() throws SQLException {
        PreparedStatement broken =
                (PreparedStatement)
                        Proxy.newProxyInstance(
                                getClass().getClassLoader(),
                                new Class<?>[] {PreparedStatement.class},
                                (proxy, method, args) -> {
                                    throw new SQLException("cannot close");
                                });
        Connection brokenConnection =
                (Connection)
                        Proxy.newProxyInstance(
                                getClass().getClassLoader(),
                                new Class<?>[] {Connection.class},
                                (proxy, method, args) -> broken);
        IndexedStatementCache cache = new IndexedStatementCache(brokenConnection);
        cache.get("select 1");
        PrintStream originalErr = System.err;
        ByteArrayOutputStream err = new ByteArrayOutputStream();
        System.setErr(new PrintStream(err, true));
        try {
            cache.closeAll();
        } finally {
            System.setErr(originalErr);
        }
        assertEquals("Failed to close a prepared statement", err.toString().trim());
    }
}
