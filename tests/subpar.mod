MODULE subpar;
VAR i: INTEGER;
PROCEDURE P(x: [1..5]);
END P;
BEGIN
  i := 0;
  P(i)
END subpar.
