MODULE fin6;
(* FINALLY without BEGIN, and a module without FINALLY next to one with it *)
MODULE A;
BEGIN
  WRITE("A")
END A;
MODULE B;
FINALLY
  WRITE("B finally"); WRITELN
END B;
BEGIN
  WRITELN
END fin6.
