MODULE finp6;
(* ONLEAVE after statements that have an END of their own *)
TYPE R = RECORD a: INTEGER END;
VAR r: R;

PROCEDURE P(n: INTEGER);
VAR i: INTEGER; x: R;
BEGIN
  x.a := n;
  IF n > 0 THEN
    FOR i := 1 TO 2 DO
      WHILE x.a > 5 DO x.a := x.a - 5 END;
      CASE x.a OF
        1: x.a := 10 |
        2: x.a := 20
      ELSE x.a := x.a + 1
      END
    END
  END;
  LOOP
    WITH x DO a := a + 1 END;
    EXIT
  END;
  r := x
ONLEAVE
  CASE n OF
    1: WRITE("one ") |
    2: WRITE("two ")
  ELSE WRITE("other ")
  END;
  IF n > 0 THEN WRITE("positive ") END;
  WRITE(r.a); WRITELN
END P;

BEGIN
  P(1); P(2); P(0)
END finp6.
