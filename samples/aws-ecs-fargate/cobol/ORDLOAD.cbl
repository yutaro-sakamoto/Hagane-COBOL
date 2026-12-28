      *****************************************************************
      * ORDLOAD: checks the orders and loads them into the order
      * master, an indexed file. Rejected orders go to REJECTS.
      *****************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. ORDLOAD.
       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT ORDERS ASSIGN TO "ORDERS"
               ORGANIZATION IS LINE SEQUENTIAL.
           SELECT ORDMAST ASSIGN TO "ORDMAST"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS RANDOM
               RECORD KEY IS OM-KEY.
           SELECT REJECTS ASSIGN TO "REJECTS"
               ORGANIZATION IS LINE SEQUENTIAL.
       DATA DIVISION.
       FILE SECTION.
       FD ORDERS.
       01 ORDER-REC.
           COPY "ORDERREC.cpy".
       FD ORDMAST.
       01 ORDER-MASTER-REC.
           COPY "ORDERMST.cpy".
       FD REJECTS.
       01 REJECT-REC.
           03 RJ-ORDER           PIC X(32).
           03 FILLER             PIC X.
           03 RJ-REASON          PIC X(20).
       WORKING-STORAGE SECTION.
       01 WS-EOF                 PIC X VALUE "N".
       01 WS-REASON              PIC X(20).
       LINKAGE SECTION.
       01 JOB-TOTAL.
           COPY "JOBTOTAL.cpy".
       PROCEDURE DIVISION USING JOB-TOTAL.
       MAIN-PROC.
           OPEN INPUT ORDERS.
           OPEN OUTPUT ORDMAST.
           OPEN OUTPUT REJECTS.
           PERFORM UNTIL WS-EOF = "Y"
               READ ORDERS
                   AT END
                       MOVE "Y" TO WS-EOF
                   NOT AT END
                       PERFORM LOAD-ORDER
               END-READ
           END-PERFORM.
           CLOSE ORDERS ORDMAST REJECTS.
           GOBACK.
       LOAD-ORDER.
           CALL "ORDCHECK" USING ORDER-REC WS-REASON.
           IF WS-REASON = SPACES
               MOVE OR-STORE TO OM-STORE
               MOVE OR-ORDER-ID TO OM-ORDER-ID
               MOVE OR-ITEM TO OM-ITEM
               MOVE OR-QUANTITY TO OM-QUANTITY
               MOVE OR-PRICE TO OM-PRICE
               MULTIPLY OR-QUANTITY BY OR-PRICE GIVING OM-AMOUNT
               WRITE ORDER-MASTER-REC
                   INVALID KEY
                       MOVE "DUPLICATE ORDER" TO WS-REASON
               END-WRITE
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
