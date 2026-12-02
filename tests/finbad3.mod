MODULE finbad3;
(* a procedure has an ONLEAVE part, not a FINALLY part *)
PROCEDURE P;
BEGIN
  WRITE("p"); WRITELN
FINALLY
  WRITE("q"); WRITELN
END P;
BEGIN
  P
END finbad3.
