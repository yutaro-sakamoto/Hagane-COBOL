      *****************************************************************
      * ORDCHECK: checks one order. The reason is returned in
      * LK-REASON, or spaces if the order is valid.
      *****************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. ORDCHECK.
       DATA DIVISION.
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
               WHEN OR-STORE = SPACES
                   MOVE "NO STORE" TO LK-REASON
               WHEN OR-QUANTITY IS NOT NUMERIC
                   MOVE "BAD QUANTITY" TO LK-REASON
               WHEN OR-QUANTITY = 0
                   MOVE "BAD QUANTITY" TO LK-REASON
               WHEN OR-PRICE IS NOT NUMERIC
                   MOVE "BAD PRICE" TO LK-REASON
           END-EVALUATE.
           GOBACK.
