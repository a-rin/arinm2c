MODULE openproc;
FROM Open IMPORT Show, Len, Fill, Sum, Apply;
TYPE Change = PROCEDURE(VAR ARRAY OF CHAR, CHAR);
VAR
  show: PROCEDURE(ARRAY OF CHAR);
  change: Change;
  total: PROCEDURE(ARRAY OF ARRAY OF INTEGER): INTEGER;
  buf: ARRAY [0..3] OF CHAR;
  m: ARRAY [0..1], [0..2] OF INTEGER;
  i, j: CARDINAL;

PROCEDURE Put(s: ARRAY OF CHAR);
VAR k: CARDINAL;
BEGIN
  FOR k := 1 TO Len(s) DO WRITE(s[k - 1]) END;
  WRITE(" "); WRITE(Len(s)); WRITELN
END Put;

PROCEDURE Use(c: Change);
BEGIN c(buf, "y") END Use;

BEGIN
  show := Put;
  show("direct");
  Apply(Put, "passed");
  Apply(show, "again");
  change := Fill;
  change(buf, "x");
  show(buf);
  Use(change);
  show(buf);
  FOR i := 0 TO 1 DO
    FOR j := 0 TO 2 DO m[i][j] := VAL(INTEGER, i * 3 + j) END
  END;
  total := Sum;
  WRITE(total(m)); WRITELN
END openproc.
