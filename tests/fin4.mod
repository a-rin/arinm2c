MODULE fin4;
(* the FINALLY part of an imported module runs after the one of the importer *)
FROM Fin IMPORT Hello;
BEGIN
  Hello;
  WRITE("main"); WRITELN
FINALLY
  WRITE("main finally"); WRITELN
END fin4.
