      *****************************************************************
      * ORDINIT: creates the tables and the store master if there are
      * none, so that the sample runs in an empty database.
      *****************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. ORDINIT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
           EXEC SQL INCLUDE SQLCA END-EXEC.
       PROCEDURE DIVISION.
       MAIN-PROC.
           EXEC SQL
               CREATE TABLE IF NOT EXISTS stores (
                   store_code CHAR(4)     PRIMARY KEY,
                   store_name VARCHAR(12) NOT NULL
               )
           END-EXEC.
           PERFORM CHECK-SQL.
           EXEC SQL
               CREATE TABLE IF NOT EXISTS orders (
                   order_date DATE    NOT NULL,
                   order_id   INTEGER NOT NULL,
                   store_code CHAR(4) NOT NULL REFERENCES stores,
                   item_code  CHAR(8) NOT NULL,
                   quantity   INTEGER NOT NULL,
                   price      INTEGER NOT NULL,
                   PRIMARY KEY (order_date, order_id)
               )
           END-EXEC.
           PERFORM CHECK-SQL.
           EXEC SQL
               INSERT INTO stores VALUES
                   ('NGY1', 'NAGOYA'),
                   ('OSK1', 'OSAKA'),
                   ('TKY1', 'TOKYO EAST'),
                   ('TKY2', 'TOKYO WEST')
               ON CONFLICT DO NOTHING
           END-EXEC.
           PERFORM CHECK-SQL.
           GOBACK.
           COPY "CHECKSQL.cpy".
