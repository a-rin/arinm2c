MODULE pim2;
FROM SYSTEM IMPORT ADDRESS, TSIZE;
FROM Storage IMPORT ALLOCATE, DEALLOCATE;
FROM InOut IMPORT WriteString, WriteLn, WriteInt, OpenOutput, CloseOutput, Done,
  OpenInput, CloseInput, Read;
FROM RealInOut IMPORT ReadReal, WriteReal, WriteRealOct;
IMPORT RealInOut;
FROM MathLib0 IMPORT sqrt, exp, ln, sin, cos, arctan, real, entier;
IMPORT Terminal;
TYPE Link = POINTER TO Node; Node = RECORD v: INTEGER; next: Link END;
VAR p, q: Link; a: ADDRESS; x: REAL; ch: CHAR; i: INTEGER;

PROCEDURE Flag;
BEGIN
  IF RealInOut.Done THEN WriteString(" ok") ELSE WriteString(" no") END; WriteLn
END Flag;

BEGIN
  (* Storage: NEW, and the procedures with a pointer and an ADDRESS *)
  NEW(p); p^.v := 1;
  ALLOCATE(q, TSIZE(Node)); q^.v := 2; q^.next := p;
  WriteInt(q^.v, 0); WriteInt(q^.next^.v, 2); WriteLn;
  DEALLOCATE(q, SIZE(q^)); DISPOSE(p);
  IF q = NIL THEN WriteString("nil"); WriteLn END;
  ALLOCATE(a, 16); DEALLOCATE(a, 16);
  (* RealInOut: 3.5 -2 1.25E+2 12. abc *)
  FOR i := 1 TO 5 DO
    x := 7.0; ReadReal(x); WriteReal(x, 14); Flag
  END;
  WriteRealOct(1.0); WriteLn;
  (* MathLib0 *)
  WriteReal(sqrt(2.0), 0); WriteLn;
  WriteReal(ln(exp(1.0)), 0); WriteLn;
  WriteReal(sin(0.0) + cos(0.0), 0); WriteLn;
  WriteReal(4.0 * arctan(1.0), 0); WriteLn;
  WriteReal(real(-3), 0); WriteLn;
  WriteInt(entier(2.7), 0); WriteInt(entier(-2.5), 3); WriteLn;
  (* RealInOut follows the output and the input of InOut *)
  OpenOutput("txt"); WriteReal(2.5, 0); WriteLn;
  Terminal.WriteString("on the terminal"); Terminal.WriteLn;
  CloseOutput;
  OpenInput("txt"); ReadReal(x); CloseInput; WriteReal(x, 0); Flag;
  (* Terminal: the rest of the standard input, "xyz" *)
  Terminal.Read(ch); Terminal.Write(ch);
  Terminal.ReadAgain; Terminal.Read(ch); Terminal.Write(ch);
  Terminal.BusyRead(ch); Terminal.Write(ch);
  Terminal.Read(ch); Terminal.Write(ch);
  Read(ch); IF ~Done THEN WriteString("|end") END;
  Terminal.Read(ch); IF ch = 0C THEN WriteString("|0C") END;
  Terminal.BusyRead(ch); IF ch = 0C THEN WriteString("|0C") END;
  WriteLn;
  WriteInt(entier(1.0E10), 0)
END pim2.
