MODULE defimp;
(* the bodies of the modules that only definition modules import run, first *)
FROM Dy IMPORT v;
FROM Dt IMPORT T;
VAR t: T;
BEGIN
  t := 2;
  WRITELN(v + t)
END defimp.
