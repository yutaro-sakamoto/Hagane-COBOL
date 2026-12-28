      *****************************************************************
      * ORDERJOB: the main program of the nightly order batch.
      *
      * ORDINIT creates the tables if there are none, ORDLOAD checks
      * the orders of the day and inserts them, and ORDSUM prints the
      * sales of each store. All of it is one transaction: if a
      * program or an SQL statement fails, the database stays as it
      * was. A second run for the same date replaces the first one.
      *
      * Return code: 0  = all orders were valid
      *              4  = finished, but some orders were rejected
      *              12 = an SQL statement failed
      *****************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. ORDERJOB.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01 JOB-TOTAL.
           COPY "JOBTOTAL.cpy".
      * Left empty: the runtime takes the values from the environment
      * variables OCDB_DB_NAME, OCDB_DB_USER and OCDB_DB_PASS
       01 DB-NAME                PIC X(8) VALUE SPACES.
       01 DB-USER                PIC X(8) VALUE SPACES.
       01 DB-PASS                PIC X(8) VALUE SPACES.
       01 WS-TRIES               PIC 9(2) VALUE 0.
       01 WS-COUNT               PIC Z(6)9.
       01 WS-AMOUNT              PIC Z(11)9.
       PROCEDURE DIVISION.
       MAIN-PROC.
           INITIALIZE JOB-TOTAL.
           ACCEPT JT-ORDER-DATE FROM ENVIRONMENT "ORDER_DATE".
           DISPLAY "ORDERJOB STARTED FOR " JT-ORDER-DATE.
           PERFORM CONNECT-DB.
           PERFORM CHECK-DATE.
           CALL "ORDINIT".
           CALL "ORDLOAD" USING JOB-TOTAL.
           CALL "ORDSUM" USING JOB-TOTAL.
           EXEC SQL COMMIT END-EXEC.
           PERFORM CHECK-SQL.
           EXEC SQL DISCONNECT ALL END-EXEC.
      *    The CloudWatch metrics are made from the next three lines
           MOVE JT-VALID TO WS-COUNT.
           DISPLAY "ORDERS-VALID " FUNCTION TRIM(WS-COUNT).
           MOVE JT-REJECTED TO WS-COUNT.
           DISPLAY "ORDERS-REJECTED " FUNCTION TRIM(WS-COUNT).
           MOVE JT-AMOUNT TO WS-AMOUNT.
           DISPLAY "SALES-AMOUNT " FUNCTION TRIM(WS-AMOUNT).
           IF JT-REJECTED > 0
               MOVE 4 TO RETURN-CODE
           END-IF.
           DISPLAY "ORDERJOB ENDED".
           STOP RUN.
      * Tries for about two minutes, because a database that was paused
      * needs some seconds to start.
       CONNECT-DB.
           PERFORM WITH TEST AFTER
                   UNTIL SQLCODE = 0 OR WS-TRIES >= 24
               IF WS-TRIES > 0
                   CALL "C$SLEEP" USING 5
               END-IF
               EXEC SQL
                   CONNECT :DB-USER IDENTIFIED BY :DB-PASS
                     USING :DB-NAME
               END-EXEC
               ADD 1 TO WS-TRIES
           END-PERFORM.
           PERFORM CHECK-SQL.
      * Lets the database check the date. The inner CAST passes it as
      * a string: as a DATE, 02-30 would silently become 03-02.
       CHECK-DATE.
           EXEC SQL
               SELECT CAST(CAST(:JT-ORDER-DATE AS VARCHAR) AS DATE)
                 INTO :JT-ORDER-DATE
           END-EXEC.
           PERFORM CHECK-SQL.
           COPY "CHECKSQL.cpy".
