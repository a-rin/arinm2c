MODULE strtest;
(* lib/pim Strings: Dodrill's StringEx, the other procedures, and bytes that are UTF-8 *)
FROM InOut IMPORT WriteString, WriteLn, WriteCard, WriteInt;
FROM Strings IMPORT Length, Assign, Concat, Insert, Delete, Pos, Copy, CompareStr;

VAR a: ARRAY [0..11] OF CHAR; b: ARRAY [0..5] OF CHAR; c: ARRAY [0..3] OF CHAR;
    full: ARRAY [0..2] OF CHAR;

PROCEDURE Show(s: ARRAY OF CHAR);
BEGIN WriteString("["); WriteString(s); WriteString("] "); WriteCard(Length(s), 0); WriteLn END Show;

PROCEDURE ShowLen(s: ARRAY OF CHAR);   (* only the length: s may end inside a character *)
BEGIN WriteCard(Length(s), 0); WriteLn END ShowLen;

BEGIN
  Assign("Neat", a); Show(a);
  Assign("ABCDEFGHIJKLMNOP", a); Show(a);          (* cut to fit: 12 *)
  Assign("ab", a); Concat(a, "cd", a); Show(a);    (* result is a source *)
  Concat("123456", "789", a); Show(a);
  Concat("abc", a, a); Show(a);                    (* result is the second source *)
  Assign("hello", b); Insert("XY", b, 2); Show(b); (* heXYl: cut to fit *)
  Assign("hello", a); Insert("XY", a, 2); Show(a);
  Insert("!", a, 99); Show(a);
  Delete(a, 2, 2); Show(a);
  Delete(a, 5, 99); Show(a);
  Delete(a, 99, 1); Show(a);
  WriteCard(Pos("lo", "hello"), 0); WriteString(" ");
  WriteCard(Pos("zz", "hello"), 0); WriteString(" ");
  WriteCard(Pos("", "hello"), 0); WriteLn;
  Copy("abcdef", 2, 3, c); Show(c);
  Copy("abcdef", 4, 99, a); Show(a);
  full := "abc"; Show(full);                        (* fills the array: no 0C *)
  WriteInt(CompareStr("abc", "abd"), 0); WriteString(" ");
  WriteInt(CompareStr("abc", "abc"), 0); WriteString(" ");
  WriteInt(CompareStr("abd", "abc"), 0); WriteString(" ");
  WriteInt(CompareStr("ab", "abc"), 0); WriteString(" ");
  WriteInt(CompareStr(full, "abc"), 0); WriteLn;
  (* bytes, as in Go: あ is 3 bytes, an emoji 4, a family of 3 emoji 18 *)
  WriteCard(Length("あいう"), 0); WriteString(" ");
  WriteCard(Length("é"), 0); WriteString(" ");
  WriteCard(Length("😀"), 0); WriteString(" ");
  WriteCard(Length("👨‍👩‍👧"), 0); WriteLn;
  Assign("あいう", b); Show(b);                      (* 6 bytes: 2 characters *)
  Assign("ああ", c); ShowLen(c);                     (* cut inside the second あ *)
  Assign("a😀", c); ShowLen(c);
  Assign("😀😀😀😀", a); Show(a);                (* 16 bytes: 3 emoji *)
  Assign("aあb", a); Show(a);
  Assign("あう", a); Insert("い", a, 3); Show(a);
  Assign("a😀b", a); Delete(a, 1, 4); Show(a);
  WriteCard(Pos("う", "あいう"), 0); WriteString(" ");
  WriteCard(Pos("😀", "a😀b"), 0); WriteString(" ");
  WriteCard(Pos("b", "a😀b"), 0); WriteString(" ");
  WriteCard(Pos("zz", "あいう"), 0); WriteLn;
  Copy("あいうえお", 3, 6, a); Show(a);
  Assign("👨‍👩‍👧", a); ShowLen(a);
  WriteInt(CompareStr("あ", "い"), 0); WriteString(" ");
  WriteInt(CompareStr("😀", "あ"), 0); WriteString(" ");
  WriteInt(CompareStr("é", "z"), 0); WriteLn
END strtest.
