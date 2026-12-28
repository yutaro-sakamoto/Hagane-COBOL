      *> Ends the job if the last SQL statement failed
       CHECK-SQL.
           IF SQLCODE < 0
               CALL "SQLABEND" USING SQLCODE SQLSTATE SQLERRMC
           END-IF.
