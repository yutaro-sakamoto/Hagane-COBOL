      *****************************************************************
      * ORDCHECK: checks one order. The reason is returned in
      * LK-REASON, or spaces if the order is valid.
      *****************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. ORDCHECK.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01 WS-STORE-NAME          PIC X(12).
       LINKAGE SECTION.
       01 LK-ORDER.
           COPY "ORDERREC.cpy".
       01 LK-REASON              PIC X(20).
       PROCEDURE DIVISION USING LK-ORDER LK-REASON.
       MAIN-PROC.
           MOVE SPACES TO LK-REASON.
           EVALUATE TRUE
               WHEN OR-ORDER-ID IS NOT NUMERIC
                   MOVE "BAD ORDER ID" TO LK-REASON
               WHEN OR-QUANTITY IS NOT NUMERIC
                   MOVE "BAD QUANTITY" TO LK-REASON
               WHEN OR-QUANTITY = 0
                   MOVE "BAD QUANTITY" TO LK-REASON
               WHEN OR-PRICE IS NOT NUMERIC
                   MOVE "BAD PRICE" TO LK-REASON
               WHEN OTHER
                   PERFORM CHECK-STORE
           END-EVALUATE.
           GOBACK.
       CHECK-STORE.
           EXEC SQL
               SELECT store_name INTO :WS-STORE-NAME
                 FROM stores
                WHERE store_code = :OR-STORE
           END-EXEC.
           PERFORM CHECK-SQL.
           IF SQLCODE = 100
               MOVE "UNKNOWN STORE" TO LK-REASON
           END-IF.
           COPY "CHECKSQL.cpy".
