      *****************************************************************
      * ORDSUM: prints the sales of each store on the order date.
      *****************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. ORDSUM.
       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT REPORT-FILE ASSIGN TO "REPORT"
               ORGANIZATION IS LINE SEQUENTIAL.
       DATA DIVISION.
       FILE SECTION.
       FD REPORT-FILE.
       01 REPORT-REC             PIC X(48).
       WORKING-STORAGE SECTION.
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01 WS-STORE-CODE          PIC X(4).
       01 WS-STORE-NAME          PIC X(12).
       01 WS-ORDERS              PIC 9(7).
       01 WS-AMOUNT              PIC 9(12).
       01 HEADING-LINE.
           03 FILLER             PIC X(17) VALUE "STORE".
           03 FILLER             PIC X(10) VALUE "    ORDERS".
           03 FILLER             PIC X(21)
               VALUE "               AMOUNT".
       01 DETAIL-LINE.
           03 DL-STORE-CODE      PIC X(5).
           03 DL-STORE-NAME      PIC X(12).
           03 DL-ORDERS          PIC ZZ,ZZZ,ZZ9.
           03 FILLER             PIC X(4) VALUE SPACES.
           03 DL-AMOUNT          PIC Z,ZZZ,ZZZ,ZZZ,ZZ9.
       LINKAGE SECTION.
       01 JOB-TOTAL.
           COPY "JOBTOTAL.cpy".
       PROCEDURE DIVISION USING JOB-TOTAL.
       MAIN-PROC.
           OPEN OUTPUT REPORT-FILE.
           WRITE REPORT-REC FROM HEADING-LINE.
           EXEC SQL
               DECLARE sales CURSOR FOR
                SELECT s.store_code, s.store_name, COUNT(*),
                       SUM(CAST(o.quantity AS BIGINT) * o.price)
                  FROM orders o
                  JOIN stores s ON s.store_code = o.store_code
                 WHERE o.order_date = CAST(:JT-ORDER-DATE AS DATE)
                 GROUP BY s.store_code, s.store_name
                 ORDER BY s.store_code
           END-EXEC.
           EXEC SQL OPEN sales END-EXEC.
           PERFORM CHECK-SQL.
           PERFORM FETCH-STORE.
           PERFORM UNTIL SQLCODE = 100
               PERFORM PRINT-STORE
               PERFORM FETCH-STORE
           END-PERFORM.
           EXEC SQL CLOSE sales END-EXEC.
           PERFORM CHECK-SQL.
           MOVE "TOTAL" TO DL-STORE-CODE.
           MOVE SPACES TO DL-STORE-NAME.
           MOVE JT-VALID TO DL-ORDERS.
           MOVE JT-AMOUNT TO DL-AMOUNT.
           WRITE REPORT-REC FROM DETAIL-LINE.
           CLOSE REPORT-FILE.
           GOBACK.
       FETCH-STORE.
           EXEC SQL
               FETCH sales INTO :WS-STORE-CODE, :WS-STORE-NAME,
                                :WS-ORDERS, :WS-AMOUNT
           END-EXEC.
           PERFORM CHECK-SQL.
       PRINT-STORE.
           MOVE WS-STORE-CODE TO DL-STORE-CODE.
           MOVE WS-STORE-NAME TO DL-STORE-NAME.
           MOVE WS-ORDERS TO DL-ORDERS.
           MOVE WS-AMOUNT TO DL-AMOUNT.
           WRITE REPORT-REC FROM DETAIL-LINE.
           ADD WS-AMOUNT TO JT-AMOUNT.
           COPY "CHECKSQL.cpy".
