IMPLEMENTATION MODULE Log;
VAR count: CARDINAL; sum: INTEGER;

PROCEDURE Entry(n: INTEGER);
BEGIN
  INC(count);
  sum := sum + n
END Entry;

BEGIN
  count := 0;
  sum := 0
FINALLY
  WRITE("log: "); WRITE(count); WRITE(" entries, sum "); WRITE(sum); WRITELN
END Log.
