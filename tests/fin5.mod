MODULE fin5;
(* HALT in a FINALLY part: the program ends at once, the others do not run *)
MODULE Inner;
BEGIN
FINALLY
  WRITE("inner finally"); WRITELN
END Inner;

BEGIN
  WRITE("body"); WRITELN
FINALLY
  WRITE("main finally"); WRITELN;
  HALT;
  WRITE("not reached"); WRITELN
END fin5.
