MODULE abs;
(* ABS evaluates its argument once, and keeps the type of it *)
VAR
  calls: CARDINAL; i: INTEGER; l: LONGINT; r: REAL; x: LONGREAL;
  s: SHORTREAL; b: INT8; sub: [-9..9];

PROCEDURE Next(): INTEGER;
BEGIN
  INC(calls);
  IF ODD(calls) THEN RETURN -3 END;
  RETURN 5
END Next;

PROCEDURE NextReal(): REAL;
BEGIN
  INC(calls);
  RETURN -2.5
END NextReal;

BEGIN
  calls := 0;
  i := ABS(Next()); WRITE(i); WRITE(" "); WRITE(calls); WRITELN;
  i := ABS(Next()); WRITE(i); WRITE(" "); WRITE(calls); WRITELN;
  r := ABS(NextReal()); WRITE(r); WRITE(" "); WRITE(calls); WRITELN;
  l := -5000000000; WRITE(ABS(l)); WRITE(" ");
  x := -1.25; WRITE(ABS(x)); WRITE(" ");
  s := 0.5; WRITE(ABS(s)); WRITE(" ");
  b := -100; WRITE(ABS(b)); WRITE(" ");
  sub := -7; WRITE(ABS(sub)); WRITE(" ");
  WRITE(ABS(-42)); WRITELN
END abs.
