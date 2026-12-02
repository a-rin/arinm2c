MODULE finp2;
(* a procedure that ends by itself, and a recursive one: one ONLEAVE for
   each call, the innermost call first *)
VAR total: INTEGER;

PROCEDURE Add(n: INTEGER);
VAR x: INTEGER;
BEGIN
  x := n * 2;
  total := total + x
ONLEAVE
  WRITE("add "); WRITE(x); WRITELN
END Add;

PROCEDURE Down(n: CARDINAL);
BEGIN
  WRITE("in "); WRITE(n); WRITELN;
  IF n > 0 THEN Down(n - 1) END
ONLEAVE
  WRITE("out "); WRITE(n); WRITELN
END Down;

BEGIN
  total := 0;
  Add(3); Add(4);
  WRITE(total); WRITELN;
  Down(2)
END finp2.
