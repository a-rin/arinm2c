MODULE subok;
TYPE
  Digit = [0..9];
  Color = (red, orange, yellow, green);
  Warm = [red..yellow];
  Upper = ["A".."Z"];
VAR
  d, e: Digit;
  i: INTEGER;
  w: Warm;
  u: Upper;

PROCEDURE Next(x: Digit): Digit;
BEGIN
  RETURN x + 1
END Next;

BEGIN
  i := 9;
  d := i;
  e := d;
  d := Next(4);
  INC(d, 4);
  DEC(d, 9);
  WRITE(d, " ", e, " ");
  (* the limit 10 is not a value of d (a constant limit would be refused) *)  i := 10;
  FOR d := 0 TO i BY 3 DO WRITE(d) END;
  WRITE(" ");
  FOR d := 9 TO 4 BY -4 DO WRITE(d) END;
  (* a loop that does not run *)
  i := 20;
  FOR d := i TO 0 DO WRITE(d) END;
  w := yellow;
  DEC(w);
  u := "Y";
  INC(u);
  WRITE(" ", ORD(w), " ", u);
  WRITELN
END subok.
