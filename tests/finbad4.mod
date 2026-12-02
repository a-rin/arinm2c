MODULE finbad4;
(* a module has a FINALLY part, not an ONLEAVE part *)
BEGIN
  WRITE("a"); WRITELN
ONLEAVE
  WRITE("b"); WRITELN
END finbad4.
