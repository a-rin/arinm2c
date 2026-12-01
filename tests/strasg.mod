MODULE strasg;
CONST hello = "hello"; q = "q";
TYPE S = ARRAY [0..4] OF CHAR; T = ARRAY [1..3] OF CHAR;
  R = RECORD name: S END;
VAR c: CHAR; s: S; t: T; r: R; a: ARRAY [0..1] OF S;

PROCEDURE Show(v: S);
VAR i: CARDINAL;
BEGIN
  i := 0;
  WHILE (i <= 4) & (v[i] # 0C) DO WRITE(v[i]); INC(i) END;
  WRITE("|"); WRITELN
END Show;

PROCEDURE Name(): S;
BEGIN
  RETURN "ret"
END Name;

PROCEDURE Local;
VAR l: S;
  PROCEDURE Set;
  BEGIN l := "nest" END Set;
BEGIN
  Set; Show(l)
END Local;

BEGIN
  s := 0C; Show(s); c := 0C; IF c = 0C THEN WRITE("nul"); WRITELN END;
  s := hello; Show(s);
  s := "ab"; Show(s);                 (* the rest is cleared *)
  IF (s[2] = 0C) & (s[4] = 0C) THEN WRITE("cleared"); WRITELN END;
  s := q; Show(s);
  s := ""; Show(s);
  t := "xyz"; WRITE(t[1]); WRITE(t[3]); WRITELN;
  r.name := "a?"; Show(r.name);
  a[1] := 'say"'; Show(a[1]);
  Show("param");
  Show("");
  Show(Name());
  Local
END strasg.
