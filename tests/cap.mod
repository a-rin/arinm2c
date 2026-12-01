MODULE cap;
VAR s: ARRAY [0..9] OF CHAR; i, calls: CARDINAL; c: CHAR;

PROCEDURE Next(): CHAR;
BEGIN
  INC(calls);
  RETURN "n"
END Next;

BEGIN
  s := "aZm09 {`";
  FOR i := 0 TO 7 DO WRITE(CAP(s[i])) END;
  WRITELN;
  c := CAP("q");
  calls := 0;
  WRITE(c); WRITE(CAP(Next())); WRITE(" "); WRITE(calls); WRITELN;
  IF CAP(s[2]) = "M" THEN WRITE("ok"); WRITELN END
END cap.
