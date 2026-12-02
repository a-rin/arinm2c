MODULE fin1;
(* FINALLY of a program module and of a local module: the last one that began
   is the first one that ends *)
MODULE Inner;
BEGIN
  WRITE("inner begin"); WRITELN
FINALLY
  WRITE("inner finally"); WRITELN
END Inner;

VAR n: CARDINAL;

BEGIN
  n := 3;
  WRITE("main "); WRITE(n); WRITELN
FINALLY
  WRITE("main finally "); WRITE(n); WRITELN
END fin1.
