MODULE cdump;
VAR
  x: ARRAY [0..9] OF INTEGER;

PROCEDURE Store(i: INTEGER);
VAR n: INTEGER;
BEGIN
  n := i * 2;
  x[i] := n
END Store;

PROCEDURE Fill(last: INTEGER);
VAR k: INTEGER;
BEGIN
  FOR k := 0 TO last DO
    Store(k)
  END
END Fill;

BEGIN
  Fill(10)
END cdump.
