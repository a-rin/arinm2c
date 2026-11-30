MODULE minmax;
CONST
  Top = MAX(INTEGER);
  Last = MAX(CHAR);
  Big = MAX(REAL);
TYPE
  Color = (red, orange, yellow, green);
  Warm = [orange..yellow];
  Digit = [3..8];
  Byte = [MIN(INT8)..MAX(INT8)];
  Upper = ["A".."Z"];
VAR
  i: INTEGER;
  c: CARDINAL;
  l: LONGINT;
  u: LONGCARD;
  ch: CHAR;
  e: Color;
  b: Byte;
  d: Digit;
  a: ARRAY [MIN(Digit)..MAX(Digit)] OF INTEGER;
  r: REAL;
  n: INTEGER;
BEGIN
  WRITELN(MIN(INTEGER), " ", Top);
  WRITELN(MIN(CARDINAL), " ", MAX(CARDINAL));
  WRITELN(MIN(INT8), " ", MAX(INT8), " ", MIN(CARD16), " ", MAX(CARD16));
  l := MIN(LONGINT);
  WRITE(l, " ");
  l := MAX(LONGINT);
  u := MAX(LONGCARD);
  WRITELN(l, " ", u);
  WRITE(ORD(MIN(CHAR)), " ", MIN(Upper), MAX(Upper));
  IF Last = CHR(255) THEN WRITE(" 255") END;
  WRITELN;
  WRITELN(ORD(MIN(Color)), ORD(MAX(Color)), ORD(MIN(Warm)), ORD(MAX(Warm)),
          " ", MIN(BOOLEAN), " ", MAX(BOOLEAN));
  b := MIN(Byte);
  d := MAX(Digit);
  a[d] := 1;
  a[MIN(Digit)] := 2;
  WRITELN(b, " ", d, " ", a[8] + a[3], " ", MIN(Digit));
  n := 0;
  FOR i := MAX(INTEGER) - 2 TO MAX(INTEGER) DO INC(n) END;
  FOR c := MIN(CARDINAL) + 1 TO MIN(CARDINAL) BY -1 DO INC(n) END;
  FOR ch := MIN(CHAR) TO MAX(CHAR) DO INC(n) END;
  FOR e := MIN(Color) TO MAX(Color) DO INC(n) END;
  WRITELN(n);
  CASE e OF
    MAX(Color): WRITE("last")
  ELSE
    WRITE("?")
  END;
  r := Big;
  IF (r > 1000000.0) AND (MIN(REAL) < -1000000.0) AND
     (MIN(SHORTREAL) < MAX(SHORTREAL)) AND (MIN(LONGREAL) < MAX(LONGREAL))
  THEN WRITE(" reals") END;
  WRITELN
END minmax.
