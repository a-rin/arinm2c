MODULE pim;
FROM InOut IMPORT Done, termCH, EOL, OpenInput, OpenOutput, CloseInput,
  CloseOutput, Read, ReadString, ReadInt, ReadCard, Write, WriteLn,
  WriteString, WriteInt, WriteCard, WriteOct, WriteHex;
VAR i, sum: INTEGER; c: CARDINAL; ch: CHAR;
  short: ARRAY [0..3] OF CHAR; word: ARRAY [0..15] OF CHAR;

PROCEDURE Flag;
BEGIN
  IF Done THEN WriteString(" ok") ELSE WriteString(" no") END; WriteLn
END Flag;

BEGIN
  (* the loop of the book: numbers until one is not a number *)
  sum := 0; ReadInt(i);
  WHILE Done DO sum := sum + i; ReadInt(i) END;
  WriteString("sum"); WriteInt(sum, 6); WriteLn;
  ReadString(short); WriteString(short); Write("|"); WriteLn;
  ReadString(word); WriteString(word); Write("|");
  IF termCH = EOL THEN WriteString("eol") END; WriteLn;
  ReadCard(c); Flag; WriteCard(c, 0); WriteLn;
  c := 7; ReadCard(c); WriteCard(c, 3); Flag;      (* -1 *)
  i := 7; ReadInt(i); WriteInt(i, 3); Flag;        (* 2147483648 *)
  ReadInt(i); WriteInt(i, 0); Flag;                (* -2147483648 *)
  i := 7; ReadInt(i); WriteInt(i, 3); Flag;        (* 12x *)
  WriteOct(8, 4); WriteHex(255, 4); WriteString(""); WriteLn;
  (* files: the names come from standard input *)
  OpenOutput("txt"); WriteString("in the file"); WriteLn; CloseOutput; Flag;
  OpenInput("txt"); Flag;
  Read(ch); WHILE Done DO Write(ch); Read(ch) END;
  CloseInput;
  OpenInput("txt"); Flag;                          (* no such file *)
  ReadString(word); WriteString(word); Write("|"); WriteLn;
  Read(ch); Flag
END pim.
