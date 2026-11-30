MODULE line;
VAR i, s: INTEGER;

PROCEDURE Add(n: INTEGER);
BEGIN
  s := s + n
END Add;

BEGIN
  s := 0;
  FOR i := 1 TO 3 DO
    IF i = 2 THEN
      Add(10)
    ELSIF i = 3 THEN
      Add(100)
    ELSE
      Add(i)
    END
  END;
  REPEAT
    DEC(s)
  UNTIL s < 109;
  WRITE(s);
  WRITELN
END line.
