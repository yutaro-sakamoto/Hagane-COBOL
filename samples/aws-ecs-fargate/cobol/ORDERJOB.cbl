      *****************************************************************
      * ORDERJOB: the main program of the nightly order batch.
      *
      * Step 1 (ORDLOAD) checks the orders of the day and loads them
      * into an indexed file. Step 2 (ORDSUM) prints the sales of
      * each store.
      *
      * Return code: 0 = all orders were valid
      *              4 = finished, but some orders were rejected
      *****************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. ORDERJOB.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       01 JOB-TOTAL.
           COPY "JOBTOTAL.cpy".
       01 WS-COUNT               PIC Z(6)9.
       01 WS-AMOUNT              PIC Z(11)9.
       PROCEDURE DIVISION.
       MAIN-PROC.
           DISPLAY "ORDERJOB STARTED".
           INITIALIZE JOB-TOTAL.
           CALL "ORDLOAD" USING JOB-TOTAL.
           CALL "ORDSUM" USING JOB-TOTAL.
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
