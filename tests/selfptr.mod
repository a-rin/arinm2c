MODULE selfptr;
(* a record may hold a pointer to itself, as in Pascal *)
TYPE
  Node = RECORD
    v: INTEGER;
    next: POINTER TO Node;
    kids: ARRAY [0..1] OF POINTER TO Node;
    inner: RECORD up: POINTER TO Node END
  END;
  TreePtr = POINTER TO Tree;
  Tree = RECORD v: INTEGER; left: TreePtr; right: POINTER TO Tree END;

VAR a: Node; t: Tree;

PROCEDURE Local;
(* the record that is being declared hides the global Node *)
TYPE Node = RECORD c: CHAR; next: POINTER TO Node END;
VAR n: Node;
BEGIN
  NEW(n.next);
  n.next^.c := "l";
  n.next^.next := NIL;
  WRITE(n.next^.c); WRITELN;
  DISPOSE(n.next)
END Local;

BEGIN
  NEW(a.next);
  a.next^.v := 2;
  NEW(a.next^.next);
  a.next^.next^.v := 3;
  a.next^.next^.next := NIL;
  NEW(a.kids[1]);
  a.kids[1]^.v := 5;
  NEW(a.inner.up);
  a.inner.up^.v := 6;
  WRITE(a.next^.next^.v); WRITE(" "); WRITE(a.kids[1]^.v); WRITE(" ");
  WRITE(a.inner.up^.v); WRITELN;
  NEW(t.right);
  t.right^.v := 4;
  t.left := NIL;
  WRITE(t.right^.v); WRITELN;
  Local
END selfptr.
