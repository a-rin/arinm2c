MODULE forend;
(* FOR ends when the variable would pass an end of its type *)
TYPE
  Color = (red, green, blue);
VAR
  c: CARDINAL;
  i: INTEGER;
  ch: CHAR;
  e: Color;
  n: INTEGER;
BEGIN
  FOR c := 2 TO 0 BY -1 DO WRITE(c) END;
  WRITE(" ");
  n := 0;
  FOR c := 4294967293 TO 4294967295 DO INC(n) END;
  WRITE(n, " ");
  n := 0;
  FOR i := 2147483643 TO 2147483647 BY 2 DO INC(n) END;
  WRITE(n, " ");
  n := 0;
  FOR i := -2147483646 TO -2147483647 - 1 BY -1 DO INC(n) END;
  WRITE(n, " ");
  n := 0;
  FOR ch := CHR(0) TO CHR(255) DO INC(n) END;
  WRITE(n, " ");
  n := 0;
  FOR ch := CHR(255) TO CHR(0) BY -100 DO INC(n) END;
  WRITE(n, " ");
  FOR e := blue TO red BY -1 DO WRITE(ORD(e)) END;
  WRITE(" ");
  (* a step larger than the range, and a loop that does not run *)
  FOR c := 1 TO 3 BY 10 DO WRITE(c) END;
  FOR c := 3 TO 1 DO WRITE(c) END;
  WRITELN
END forend.
