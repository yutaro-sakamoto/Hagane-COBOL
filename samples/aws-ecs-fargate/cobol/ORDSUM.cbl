      *****************************************************************
      * ORDSUM: reads the order master in the order of the stores and
      * prints the sales of each store (a control break).
      *****************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. ORDSUM.
       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.
           SELECT ORDMAST ASSIGN TO "ORDMAST"
               ORGANIZATION IS INDEXED
               ACCESS MODE IS SEQUENTIAL
               RECORD KEY IS OM-KEY.
           SELECT REPORT-FILE ASSIGN TO "REPORT"
               ORGANIZATION IS LINE SEQUENTIAL.
       DATA DIVISION.
       FILE SECTION.
       FD ORDMAST.
       01 ORDER-MASTER-REC.
           COPY "ORDERMST.cpy".
       FD REPORT-FILE.
       01 REPORT-REC             PIC X(41).
       WORKING-STORAGE SECTION.
       01 WS-EOF                 PIC X VALUE "N".
       01 WS-STORE               PIC X(4) VALUE SPACES.
       01 WS-STORE-ORDERS        PIC 9(7) VALUE 0.
       01 WS-STORE-AMOUNT        PIC 9(12) VALUE 0.
       01 HEADING-LINE.
           03 FILLER             PIC X(10) VALUE "STORE".
           03 FILLER             PIC X(10) VALUE "    ORDERS".
           03 FILLER             PIC X(21)
               VALUE "               AMOUNT".
       01 DETAIL-LINE.
           03 DL-STORE           PIC X(10).
           03 DL-ORDERS          PIC ZZ,ZZZ,ZZ9.
           03 FILLER             PIC X(4) VALUE SPACES.
           03 DL-AMOUNT          PIC Z,ZZZ,ZZZ,ZZZ,ZZ9.
       LINKAGE SECTION.
       01 JOB-TOTAL.
           COPY "JOBTOTAL.cpy".
       PROCEDURE DIVISION USING JOB-TOTAL.
       MAIN-PROC.
           OPEN INPUT ORDMAST.
           OPEN OUTPUT REPORT-FILE.
           WRITE REPORT-REC FROM HEADING-LINE.
           PERFORM UNTIL WS-EOF = "Y"
               READ ORDMAST NEXT RECORD
                   AT END
                       MOVE "Y" TO WS-EOF
                   NOT AT END
                       PERFORM ADD-ORDER
               END-READ
           END-PERFORM.
           PERFORM PRINT-STORE.
           MOVE "TOTAL" TO DL-STORE.
           MOVE JT-VALID TO DL-ORDERS.
           MOVE JT-AMOUNT TO DL-AMOUNT.
           WRITE REPORT-REC FROM DETAIL-LINE.
           CLOSE ORDMAST REPORT-FILE.
           GOBACK.
       ADD-ORDER.
           IF OM-STORE NOT = WS-STORE
               PERFORM PRINT-STORE
               MOVE OM-STORE TO WS-STORE
           END-IF.
           ADD 1 TO WS-STORE-ORDERS.
           ADD OM-AMOUNT TO WS-STORE-AMOUNT.
           ADD OM-AMOUNT TO JT-AMOUNT.
       PRINT-STORE.
           IF WS-STORE-ORDERS > 0
               MOVE WS-STORE TO DL-STORE
               MOVE WS-STORE-ORDERS TO DL-ORDERS
               MOVE WS-STORE-AMOUNT TO DL-AMOUNT
               WRITE REPORT-REC FROM DETAIL-LINE
           END-IF.
           MOVE 0 TO WS-STORE-ORDERS WS-STORE-AMOUNT.
