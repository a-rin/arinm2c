MODULE charhi;
(* CHAR is 0..255, also above 127 *)
TYPE
  All = [MIN(CHAR)..MAX(CHAR)];
VAR
  c, d: CHAR;
  s: ARRAY [0..2] OF CHAR;
  n: ARRAY CHAR OF INTEGER;
  w: All;
  i: INTEGER;

PROCEDURE Show(x: ARRAY OF CHAR);
VAR k: INTEGER;
BEGIN
  FOR k := 0 TO HIGH(x) DO WRITE(" ", ORD(x[k])) END
END Show;

BEGIN
  c := CHR(200);
  WRITE(ORD(c), " ", VAL(INTEGER, c), " ", ORD(MAX(CHAR)));
  IF c > "A" THEN WRITE(" above") END;
  d := MAX(CHAR);
  IF (d > c) AND (d = CHR(255)) THEN WRITE(" max") END;
  n[c] := 7;
  WRITE(" ", n[c]);
  w := c;
  WRITE(" ", ORD(w));
  CASE d OF
    MAX(CHAR): WRITE(" case")
  ELSE
    WRITE(" else")
  END;
  i := 0;
  FOR c := CHR(126) TO CHR(130) DO INC(i) END;
  WRITE(" ", i);
  s[0] := CHR(128); s[1] := "a"; s[2] := CHR(255);
  Show(s);
  Show("é");
  Show(MAX(CHAR));
  WRITELN
END charhi.
