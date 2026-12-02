MODULE finp5;
(* the parameters in a FINALLY part *)
VAR n: INTEGER;

PROCEDURE Q(VAR v: INTEGER; w: INTEGER; s: ARRAY OF CHAR);
BEGIN
  v := 1;
  w := 2
FINALLY
  WRITE(s[0]); WRITE(" "); WRITE(v); WRITE(" "); WRITE(w); WRITE(" "); WRITE(HIGH(s)); WRITELN
END Q;

BEGIN
  n := 0;
  Q(n, 5, "hello");
  WRITE(n); WRITELN
END finp5.
