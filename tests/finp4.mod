MODULE finp4;
(* HALT in a procedure: the ONLEAVE parts of the calls that are open run, the
   innermost first, then the one of the module *)
PROCEDURE B;
BEGIN
  WRITE("B"); WRITELN;
  HALT;
  WRITE("not reached"); WRITELN
ONLEAVE
  WRITE("B finally"); WRITELN
END B;

PROCEDURE A;
BEGIN
  B;
  WRITE("not reached"); WRITELN
ONLEAVE
  WRITE("A finally"); WRITELN
END A;

BEGIN
  WRITE("main"); WRITELN;
  A
FINALLY
  WRITE("main finally"); WRITELN
END finp4.
