MODULE strtest;
(* lib/pim Strings: Dodrill's StringEx, the other procedures, and bytes that are UTF-8 *)
FROM InOut IMPORT WriteString, WriteLn, WriteCard, WriteInt;
FROM Strings IMPORT Length, Assign, Concat, Insert, Delete, Pos, Copy, CompareStr,
                    RuneCount, Valid, DecodeRune, AppendRune, ByteIndex;

VAR a: ARRAY [0..11] OF CHAR; b: ARRAY [0..5] OF CHAR; c: ARRAY [0..3] OF CHAR;
    full: ARRAY [0..2] OF CHAR; bad: ARRAY [0..3] OF CHAR; r, sz: CARDINAL;

PROCEDURE Show(s: ARRAY OF CHAR);
BEGIN WriteString("["); WriteString(s); WriteString("] "); WriteCard(Length(s), 0); WriteLn END Show;

PROCEDURE YN(b: BOOLEAN);
BEGIN IF b THEN WriteString("Y") ELSE WriteString("N") END END YN;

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
  WriteInt(CompareStr("é", "z"), 0); WriteLn;
  (* the runes, as unicode/utf8 of Go *)
  WriteCard(RuneCount("あいう"), 0); WriteString(" ");
  WriteCard(RuneCount("aé"), 0); WriteString(" ");
  WriteCard(RuneCount("😀"), 0); WriteString(" ");
  WriteCard(RuneCount("👨‍👩‍👧"), 0); WriteLn;       (* 3 emoji and 2 joiners *)
  bad[0] := "a"; bad[1] := 377C; bad[2] := "b"; bad[3] := 0C;
  WriteCard(RuneCount(bad), 0); WriteString(" "); YN(Valid(bad)); WriteString(" ");
  YN(Valid("aあ😀")); WriteString(" ");
  bad[0] := 300C; bad[1] := 200C; bad[2] := 0C; YN(Valid(bad)); WriteString(" ");   (* overlong *)
  bad[0] := 355C; bad[1] := 240C; bad[2] := 200C; bad[3] := 0C; YN(Valid(bad)); WriteString(" ");   (* surrogate *)
  bad[0] := 343C; bad[1] := 201C; bad[2] := 0C; YN(Valid(bad)); WriteString(" ");   (* short *)
  bad[0] := 357C; bad[1] := 277C; bad[2] := 275C; bad[3] := 0C; YN(Valid(bad)); WriteLn;   (* U+FFFD itself *)
  DecodeRune("aあ", 1, r, sz); WriteCard(r, 0); WriteString(" "); WriteCard(sz, 0); WriteString(" ");
  DecodeRune("aあ", 0, r, sz); WriteCard(r, 0); WriteString(" "); WriteCard(sz, 0); WriteString(" ");
  DecodeRune("a😀", 1, r, sz); WriteCard(r, 0); WriteString(" "); WriteCard(sz, 0); WriteString(" ");
  DecodeRune("a", 1, r, sz); WriteCard(r, 0); WriteString(" "); WriteCard(sz, 0); WriteString(" ");
  bad[0] := 377C; bad[1] := 0C; DecodeRune(bad, 0, r, sz); WriteCard(r, 0); WriteString(" "); WriteCard(sz, 0); WriteLn;
  Assign("x", a); AppendRune(12354, a); AppendRune(128512, a); AppendRune(55296, a); Show(a);   (* U+3042, U+1F600, a surrogate *)
  AppendRune(121, a); Show(a);                    (* 12 bytes: full *)
  AppendRune(122, a); ShowLen(a);                 (* does not fit *)
  Assign("x", b); AppendRune(12354, b); AppendRune(12354, b); Show(b);   (* the second does not fit *)
  WriteCard(ByteIndex("aあい", 0), 0); WriteString(" ");
  WriteCard(ByteIndex("aあい", 2), 0); WriteString(" ");
  WriteCard(ByteIndex("aあい", 9), 0); WriteLn
END strtest.
