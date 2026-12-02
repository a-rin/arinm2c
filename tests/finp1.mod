MODULE finp1;
(* ONLEAVE of a function: it runs after the value of RETURN is known *)
PROCEDURE Work(n: CARDINAL): CARDINAL;
VAR r: CARDINAL;
BEGIN
  WRITE("work "); WRITE(n); WRITELN;
  IF n = 0 THEN RETURN 100 END;
  r := n * 2;
  RETURN r
ONLEAVE
  r := 0;
  WRITE("done "); WRITE(n); WRITELN
END Work;

BEGIN
  WRITE(Work(0)); WRITELN;
  WRITE(Work(4)); WRITELN
END finp1.
