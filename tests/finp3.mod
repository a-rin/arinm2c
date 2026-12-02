MODULE finp3;
(* a nested procedure and its ONLEAVE: the variable of the procedure around *)
PROCEDURE Outer;
VAR a: INTEGER;

  PROCEDURE Inner;
  VAR b: INTEGER;
  BEGIN
    b := a + 1;
    WRITE("inner "); WRITE(b); WRITELN
  ONLEAVE
    a := a + 10;
    WRITE("inner finally a="); WRITE(a); WRITELN
  END Inner;

BEGIN
  a := 1;
  Inner;
  WRITE("outer a="); WRITE(a); WRITELN
ONLEAVE
  WRITE("outer finally a="); WRITE(a); WRITELN
END Outer;

BEGIN
  Outer
END finp3.
