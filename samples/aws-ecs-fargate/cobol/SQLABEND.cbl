      *****************************************************************
      * SQLABEND: displays an SQL error, undoes the work of the job
      * and ends it with return code 12.
      *****************************************************************
       IDENTIFICATION DIVISION.
       PROGRAM-ID. SQLABEND.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
           EXEC SQL INCLUDE SQLCA END-EXEC.
       01 WS-CODE                PIC -(9)9.
       LINKAGE SECTION.
       01 LK-CODE                PIC S9(9) COMP-5.
       01 LK-STATE               PIC X(5).
       01 LK-MESSAGE             PIC X(70).
       PROCEDURE DIVISION USING LK-CODE LK-STATE LK-MESSAGE.
       MAIN-PROC.
           MOVE LK-CODE TO WS-CODE.
           DISPLAY "SQL ERROR: SQLCODE " FUNCTION TRIM(WS-CODE)
               " SQLSTATE " LK-STATE.
           DISPLAY LK-MESSAGE.
           EXEC SQL ROLLBACK END-EXEC.
           EXEC SQL DISCONNECT ALL END-EXEC.
           MOVE 12 TO RETURN-CODE.
           STOP RUN.
