MODULE fin3;
(* RETURN in the body of the program: the FINALLY part still runs *)
VAR n: CARDINAL;
BEGIN
  n := 0;
  WRITE("body"); WRITELN;
  IF n = 0 THEN RETURN END;
  WRITE("not reached"); WRITELN
FINALLY
  WRITE("finally"); WRITELN
END fin3.
