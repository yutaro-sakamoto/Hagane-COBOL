      *****************************************************************
      * ORDLOAD: checks the orders and inserts them into the table
      * orders. Rejected orders go to the file REJECTS.
      *****************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. ORDLOAD.
       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT ORDERS ASSIGN TO "ORDERS"
               ORGANIZATION IS LINE SEQUENTIAL.
           SELECT REJECTS ASSIGN TO "REJECTS"
               ORGANIZATION IS LINE SEQUENTIAL.
       DATA DIVISION.
       FILE SECTION.
       FD ORDERS.
       01 ORDER-REC.
           COPY "ORDERREC.cpy".
       FD REJECTS.
       01 REJECT-REC.
           03 RJ-ORDER           PIC X(32).
           03 FILLER             PIC X.
           03 RJ-REASON          PIC X(20).
       WORKING-STORAGE SECTION.
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01 WS-EOF                 PIC X VALUE "N".
       01 WS-REASON              PIC X(20).
       01 WS-ORDER.
           COPY "ORDERREC.cpy" REPLACING LEADING ==OR-== BY ==WS-==.
       LINKAGE SECTION.
       01 JOB-TOTAL.
           COPY "JOBTOTAL.cpy".
       PROCEDURE DIVISION USING JOB-TOTAL.
       MAIN-PROC.
           OPEN INPUT ORDERS.
           OPEN OUTPUT REJECTS.
      *    Two runs at the same time must wait for each other
           EXEC SQL
               LOCK TABLE orders IN SHARE ROW EXCLUSIVE MODE
           END-EXEC.
           PERFORM CHECK-SQL.
      *    The batch may run again for the same day
           EXEC SQL
               DELETE FROM orders
                WHERE order_date = CAST(:JT-ORDER-DATE AS DATE)
           END-EXEC.
           PERFORM CHECK-SQL.
           PERFORM UNTIL WS-EOF = "Y"
               READ ORDERS
                   AT END
                       MOVE "Y" TO WS-EOF
                   NOT AT END
                       PERFORM LOAD-ORDER
               END-READ
           END-PERFORM.
           CLOSE ORDERS REJECTS.
           GOBACK.
       LOAD-ORDER.
           MOVE ORDER-REC TO WS-ORDER.
           CALL "ORDCHECK" USING WS-ORDER WS-REASON.
           IF WS-REASON = SPACES
               PERFORM INSERT-ORDER
           END-IF.
           IF WS-REASON = SPACES
               ADD 1 TO JT-VALID
           ELSE
               ADD 1 TO JT-REJECTED
               MOVE SPACES TO REJECT-REC
               MOVE ORDER-REC TO RJ-ORDER
               MOVE WS-REASON TO RJ-REASON
               WRITE REJECT-REC
           END-IF.
      * PostgreSQL ends the transaction at an error, unlike Db2. So a
      * duplicate is not caught as an error: ON CONFLICT skips the row,
      * and SQLERRD(3), the number of inserted rows, is 0.
       INSERT-ORDER.
           EXEC SQL
               INSERT INTO orders (order_date, order_id, store_code,
                                   item_code, quantity, price)
               VALUES (CAST(:JT-ORDER-DATE AS DATE), :WS-ORDER-ID,
                       :WS-STORE, :WS-ITEM, :WS-QUANTITY, :WS-PRICE)
               ON CONFLICT DO NOTHING
           END-EXEC.
           PERFORM CHECK-SQL.
           IF SQLERRD(3) = 0
               MOVE "DUPLICATE ORDER" TO WS-REASON
           END-IF.
           COPY "CHECKSQL.cpy".
