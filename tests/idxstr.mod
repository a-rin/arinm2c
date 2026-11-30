MODULE idxstr;
PROCEDURE P(x: ARRAY OF CHAR; i: INTEGER);
BEGIN
  WRITE(x[i])
END P;
BEGIN
  P("ab", 5)
END idxstr.
