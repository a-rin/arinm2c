MODULE octal;
(* PIM4: octal numbers (B), character codes (C) and hexadecimal numbers (H) *)
CONST Mask = 17B;
VAR n: CARDINAL; c: CHAR;
BEGIN
  n := 177B; WRITE(n); WRITE(" "); WRITE(0B); WRITE(" "); WRITE(Mask + 1B);
  WRITELN;
  n := 0BH; WRITE(n); WRITE(" "); WRITE(1BH); WRITE(" "); WRITE(7BCH);
  WRITE(" "); WRITE(0FFH); WRITELN;
  c := 101C; WRITE(c); WRITE(" "); WRITE(ORD(377C)); WRITELN;
  CASE n OF
    13B: WRITE("case"); WRITELN
  ELSE
  END
END octal.
