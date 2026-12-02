MODULE finex2;
(* an example: the program stops at a HALT, and Log still writes its summary *)
FROM Log IMPORT Entry;
VAR i: INTEGER;
BEGIN
  FOR i := 1 TO 5 DO
    Entry(i);
    IF i = 4 THEN HALT END
  END
END finex2.
