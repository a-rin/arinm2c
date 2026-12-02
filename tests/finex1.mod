MODULE finex1;
(* an example: a lock that every way out of a procedure has to give back *)
VAR
  locks, k: INTEGER;
  table: ARRAY [0..4] OF INTEGER;

PROCEDURE Lock;
BEGIN
  INC(locks)
END Lock;

PROCEDURE Unlock;
BEGIN
  DEC(locks)
END Unlock;

(* the index of x in the table, or -1 *)
PROCEDURE Find(x: INTEGER): INTEGER;
VAR i: INTEGER;
BEGIN
  Lock;
  FOR i := 0 TO 4 DO
    IF table[i] = x THEN RETURN i END   (* out of the loop and the procedure *)
  END;
  RETURN -1
FINALLY
  Unlock                                (* after every RETURN, and at the end *)
END Find;

BEGIN
  locks := 0;
  FOR k := 0 TO 4 DO table[k] := k * 10 END;
  WRITE(Find(30)); WRITE(" ");
  WRITE(Find(99)); WRITE(" ");
  WRITE(locks); WRITELN
END finex1.
