MODULE fin2;
(* HALT in the body: the FINALLY parts run, the last one first *)
MODULE Inner;
BEGIN
FINALLY
  WRITE("inner finally"); WRITELN
END Inner;

BEGIN
  WRITE("body"); WRITELN;
  HALT;
  WRITE("not reached"); WRITELN
FINALLY
  WRITE("main finally"); WRITELN
END fin2.
