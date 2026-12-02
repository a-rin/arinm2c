MODULE finp7;
(* a run time error (not HALT) in a procedure: the ONLEAVE parts run *)
VAR a, b: INTEGER;

PROCEDURE P;
BEGIN
  WRITE("p"); WRITELN;
  a := a DIV b;
  WRITE("not reached"); WRITELN
ONLEAVE
  WRITE("p finally"); WRITELN
END P;

BEGIN
  a := 5; b := 0;
  P
FINALLY
  WRITE("main finally"); WRITELN
END finp7.
