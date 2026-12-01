MODULE recanon;
IMPORT SYSTEM;
TYPE
  NodePtr = POINTER TO Node;
  Node = RECORD
    name: ARRAY [0..7] OF CHAR;
    kind: (leaf, branch);
    level: [0..9];
    next: NodePtr;
    ref: POINTER TO CHAR;
    flags: SET OF [0..7];
    show: PROCEDURE;
    pos: RECORD x, y: INTEGER; tag: ARRAY [0..1] OF CHAR END;
    CASE big: BOOLEAN OF
      TRUE: words: ARRAY [0..1] OF CARDINAL
    | FALSE: bytes: ARRAY [0..7] OF CHAR
    END
  END;
VAR
  a, b: Node;
  v: RECORD s: ARRAY [0..3] OF CHAR; r: RECORD q: ARRAY [0..1] OF INTEGER END END;

PROCEDURE Str(s: ARRAY OF CHAR);
VAR k: CARDINAL;
BEGIN
  k := 0;
  WHILE (k <= HIGH(s)) AND (s[k] # 0C) DO WRITE(s[k]); INC(k) END
END Str;

PROCEDURE Hello;
BEGIN WRITE("hello"); WRITELN END Hello;

PROCEDURE Local;
TYPE L = RECORD d: ARRAY [0..2] OF INTEGER END;
VAR l: L; w: RECORD e: ARRAY [0..2] OF CHAR END;
BEGIN
  l.d[2] := 7; w.e := "ok";
  WRITE(l.d[2]); WRITE(" "); Str(w.e); WRITELN
END Local;

BEGIN
  a.name := "one"; a.kind := branch; a.level := 3; a.next := SYSTEM.ADR(b);
  a.flags := {1, 2}; a.show := Hello; a.pos.x := 4; a.pos.tag := "ab";
  a.big := TRUE; a.words[1] := 9;
  b.name := "two"; b.next := NIL;
  v.s := "var"; v.r.q[1] := 5;
  Str(a.name); WRITE(" "); Str(a.next^.name); WRITE(" ");
  WRITE(a.pos.x); WRITE(" "); Str(a.pos.tag); WRITE(" ");
  WRITE(a.words[1]); WRITELN;
  IF (a.kind = branch) AND (2 IN a.flags) THEN a.show END;
  Str(v.s); WRITE(" "); WRITE(v.r.q[1]); WRITELN;
  Local
END recanon.
