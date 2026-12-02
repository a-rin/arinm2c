# arinm2c

A translator from Modula-2 (PIM4) to C, written in C. It is a hobby project and
a work in progress.

The translator reads one module at a time and writes C. It checks the types as
it parses and reports the first error. The checks are not complete and have
not been tested against a large body of Modula-2 code.

## Build and test

    make          # builds ./arinm2c (needs a C11 compiler)
    make check    # translates, compiles and runs everything in tests/

## Use

The name of a module is the name of its file, with the same case: `Stack.def`,
`Stack.mod`, and `MODULE b1;` in `b1.mod`. The translator reports a difference.

A definition module `X.def` becomes a header, an implementation module `X.mod`
or a program module becomes a C file. `-I dir` adds a directory where the
definition modules of the imported modules are searched (the directory of the
source file is always searched).

    arinm2c -I lib Stack.def -o Stack.h
    arinm2c -I lib Stack.mod -o Stack.c
    arinm2c -I lib Main.mod  -o Main.c
    cc -fwrapv -o main Main.c Stack.c

### Build with make

`arinm2c -M` scans the imports (`IMPORT`, `FROM ... IMPORT`) of a program module
and writes a Makefile for it:

    arinm2c -I lib -M Main.mod > Makefile
    make                       # translates, compiles and links
    make CFLAGS="-std=c11 -fwrapv -g -DM2_ABORT"

The Makefile has a rule for every file: `X.def` to `X.h`, `X.mod` to `X.c`, the
C compiler for `X.c` and for a hand written `X.c` of a module that has no
implementation module, and the link of the program with the objects of all the
modules that the program needs (also those that only the implementation modules
import). A changed `.def` file builds again what depends on it. The rules are
plain (no pattern rules): they work with BSD make and GNU make. The paths are
those that you gave to `arinm2c -M`, so run `make` in the directory in which you
ran it. The generated files (`.h`, `.c`, `.o`) are written in the current
directory. A circular import is an error.

Every implementation module has a function `X_init()` that runs its body once
(also when it has no `BEGIN`); the program calls the ones of the imported modules
first. It is always called, so a missing implementation is a link error (`-M`
reports it when it writes the Makefile). What a definition module imports counts
as imported, too: those bodies run before the module (also when only types of
them are used), and `-M` links them.

A module can be written in C by hand. Either declare it `[NOIMPLEMENTATION]` (see
"Extensions"; `tests/lib/InOut.def` and `tests/lib/InOut.c`), or, when it needs
an initialization, do not declare it and define `void X_init(void)` in the C
(`tests/lib/CInit.c`). Every importer calls it, so it must do its work only once.

## Compile errors

The first error stops the translation:

    noend.mod:9:5: error: 'END' expected, found 'noend'
    END noend.
        ^
    note: the END at line 8 closes the IF of line 5, which is indented differently

The line and the column (in bytes) are followed by the line of the source. For a
definition module the lines `imported from FILE:LINE` follow. A wrong name is
marked at the name; other errors are often found after the expression has been
read, and the `^` is then at the next word. A missing `END` is found late: the
`note` names the first `END` that is not below its keyword (it is a hint from
the indentation).

## Debugging

The C that arinm2c writes has `#line` directives, so a debugger (and the
messages of the C compiler) show the lines of the `.mod` file:

    cc -g -fwrapv -o main Main.c Stack.c
    lldb ./main            # b Stack.mod:6

The names of the variables and procedures are those of the C (see "Names in C";
a local variable `x` is `v_x`). The file name in the directives is the path that
was given to `arinm2c`. Only `lldb` has been tried.

To look at a run time error afterwards, compile with `-DM2_ABORT`: the program
then ends with `abort()` and leaves a core dump.

    cc -g -fwrapv -DM2_ABORT -o main Main.c Stack.c
    ./main                 # Abort trap (core dumped)
    lldb -c main.core main # bt, frame select N, frame variable

A variable of a module is `Module_name` (`target variable Main_x`).

## Options

* `-R`: check at run time the values that are assigned to a subrange variable:
  assignments, value parameters, `RETURN`, `INC`, `DEC` and the values of a
  `FOR` variable. `arinm2c -R -M` puts `-R` into the Makefile. Without `-R` only
  an integer constant is checked (when it is translated). `-DM2_NOCHECK` removes the
  checks from the C, too. Give `-R` to every module that has to be checked.

## Extensions

* `DEFINITION MODULE X [NOIMPLEMENTATION];`: the module has no implementation
  module (in PIM4 definition and implementation modules exist in pairs): it
  declares only types and constants, or it is written in C. Nobody calls an
  `X_init`, and an `X.mod` is an error.
* `DISPOSE0(p)`: like `DISPOSE(p)`, and then `p := NIL`. Only the variable
  that is named is changed, not other pointers to the same memory. `DISPOSE` is
  not changed.
* `FINALLY` and `ONLEAVE`: a module body may end with a `FINALLY` part (as in
  ISO Modula-2), and a procedure body with an `ONLEAVE` part (an extension):
  `BEGIN statements FINALLY statements END`, `BEGIN statements ONLEAVE
  statements END`. The words differ because a procedure is left when its body
  ends, but a module lives on after its body. Neither word is accepted in the
  other place. The part runs once, when
  the body is left: at the end, at `RETURN`, and at `HALT` or a run time
  error. Every part that has begun runs, the last one that began first; the
  part of a module that is imported runs after the one of the importer. A
  part cannot be called, and cannot contain `RETURN`; a `HALT` or an error in a
  part ends the program at once. The part sees the variables of its body; when
  the body stopped early, some may not be set yet. It is armed when
  the body begins. A procedure with `ONLEAVE` keeps its variables in a frame,
  as one that has nested procedures. With `-DM2_ABORT` the parts do not run at
  an error. `FINALLY` and `ONLEAVE` are reserved words.

## What it does

* Modules: definition, implementation, program and local modules (only the
  exported names are visible outside), `IMPORT`, `FROM ... IMPORT`, opaque types.
* Statements: all of those of PIM4, including `CASE`, `LOOP`/`EXIT`,
  `FOR ... BY` and `WITH`.
* Types: integers, `SHORTREAL`, `REAL` and `LONGREAL`, `BOOLEAN`, `CHAR`, enumerations,
  subranges, `SET OF`, `POINTER`, `RECORD` (with variants), `ARRAY` (also open
  arrays, up to three dimensions), procedure types.
* A string can be assigned (also as a value parameter and in `RETURN`) to an
  `ARRAY OF CHAR` that is at least as long; `0C` follows a shorter string.
* A record may hold a pointer to itself, as in Pascal: `TYPE Node = RECORD
  next: POINTER TO Node END`. (Every `POINTER TO Node` that is written is a type
  of its own.)
* A `VAR` parameter of type `ADDRESS` accepts a variable of any pointer type.
* Procedures may be nested. C has no nested functions: a procedure that has
  nested procedures keeps its variables in a struct (a frame), and the C
  function of a nested procedure gets a pointer to the frame of the procedure
  around it. A nested procedure cannot be used as a value.
* `SIZE` (also `SIZEOF`) of a type or a variable, in bytes.
* `SYSTEM`: `BYTE`, `ADDRESS`, `ADR`, `TSIZE` (of a type). `ARRAY OF BYTE` accepts a variable of any
  type.

### Integer types

`INTEGER` and `CARDINAL` are 32 bits, `LONGINT` and `LONGCARD` are 64 bits.
`INT8` ... `INT64` and `CARD8` ... `CARD64` are predeclared. Types of different
widths (or of the same width and different signs) cannot be mixed in an
expression: `VAL(INT64, a)` converts. An integer constant has no width of its
own and fits any integer type.

### Versions of definition modules

The header of a module that has code (`X.mod` or a hand written `X.c`) has the
MD5 of its definition module (of its tokens: a changed comment or layout is not
a new version) as `X_DEF_MD5`. Every C file that includes `X.h` refers to a
symbol `X__def_<md5>`, and only the implementation defines it (a hand written
`X.c` writes `#define M2_IMPLEMENTS_X` before it includes `X.h`). So objects
and libraries made with two different versions of `X.def` do not link: the
linker reports the undefined `X__def_<md5>`.

A module without code (only types and constants) has no such symbol, so the
linker cannot see a mix. Every C file that arinm2c makes lists the versions of
all the definition modules it read, in comments at its end;
`arinm2c -V a.c b.c ...` fails when a module has two versions in these files.
The Makefile that `-M` writes runs it before the link.

### Libraries

A library is a directory `DIR/NAME/` with `libNAME.a`, the `.def` and `.h` files
of its modules and `NAME.m2lib`. It is static (no shared libraries yet).

To make one, describe it (`#` starts a comment):

```
library foo
module Stack          # Stack.def, and Stack.mod or a hand written Stack.c
module Colors         # only types and constants: Colors.def [NOIMPLEMENTATION]
requires bar          # a library that foo uses
link m                # a C library that foo needs: -lm
```

```
arinm2c -I src -L /usr/local/lib/m2 -M foo.m2lib -o Makefile
make
make install PREFIX=/usr/local      # to $(PREFIX)/lib/m2/foo/
```

The modules that the library imports must be in it or in a required library.
`make install` writes the installed `foo.m2lib`: the versions (MD5) of its
modules, `uses` lines with the versions of all the other `.def` files that it
read, the `abi` of the translator.

To use one:

```
arinm2c -L /usr/local/lib/m2 -l foo -M Main.mod -o Makefile
```

`-l foo` adds `DIR/foo` to the search path of the `.def` files, and (with the
libraries that it requires) `-I`, `-L`, `-l` to the compilation and the link. The
Makefile builds nothing of the libraries. `arinm2c -V` reads the `.m2lib` files,
too: the `.def` files that you use must have the versions that the libraries were
built with. A module name is one name: a module of a library that is also found
in another directory, or in another library, is an error.

Limits:

- Only clang and the BSD make of FreeBSD have been tried. gcc and GNU make have
  not.
- The libraries are linked in the order found, depth first. If two libraries
  require a third one (a diamond), the order may be wrong for a static link.
- `-V` reads only the C that arinm2c writes. A hand written C module is not
  checked, and a build that does not use the Makefile of `-M` must run
  `arinm2c -V` itself.

### Real numbers

`SHORTREAL` is a C `float`, `REAL` a `double`, `LONGREAL` a `long double` (the
width of a `long double` depends on the platform: 80 bits on x86, 128 on
aarch64 Linux). As for the integers, the three cannot be mixed in an expression:
`VAL(LONGREAL, x)` converts. A real literal (`2.5`, `1.5E3`) fits all of them.
`FLOAT(i)` makes a `REAL` of an integer and `TRUNC(x)` an integer of a real number.

`MAX(T)` and `MIN(T)` are the largest and the smallest value of a type: an
integer type, `CHAR`, `BOOLEAN`, an enumeration, a subrange or a real type. They
are constants (but `MAX` of `CARD64` and `LONGCARD` cannot be used where the
translator needs the value, as in `CONST`). An integer result is like a literal.

### Built in for tests

`WRITE` and `WRITELN` print integers, characters, strings and booleans. They are
not part of Modula-2; they are there so that a test needs no library.

## The library pim

`lib/pim` has library modules of the book (PIM), written in C: `InOut`,
`RealInOut`, `MathLib0`, `Storage` and `Terminal`, and `Strings`, which is not
in the book but in the Modula-2 systems of the time (each `lib/pim/NAME.def` says
what the procedures do). Build and install it once, then use it with `-l pim`:

```
mkdir build && cd build
arinm2c -I ../lib/pim -M ../lib/pim/pim.m2lib -o Makefile
make install PREFIX=$HOME/m2            # to $HOME/m2/lib/m2/pim/

arinm2c -L $HOME/m2/lib/m2 -l pim -M Hello.mod -o Makefile
make
```

The definitions follow the `.def` files of ACK (`lang/m2/libm2`), which name the
third edition of the book; they have not been compared with the book itself.

## Not done

Modula-2 features that are not listed above, and these (all are plans, with no
date):

* **More than one compile error**: the translation stops at the first one. It is
  not planned (the translator writes the C while it reads).
* **Fixed limits of the translator** that should be lists: the variables of one
  declaration (32), the fields of one declaration (16), the parameters of a
  procedure (16), the exported names of a local module (32), the local modules
  (16), the dimensions of an array (8) and of an open array (3), the depth of
  nested procedures (7), of `WITH` (16) and of `LOOP` (32), and the elements of a
  set (0..63). Each is a message that says what is too many.

## Limits

Only clang and the `make` of FreeBSD have been tried. gcc and GNU make have not,
for the translator, the C that it writes, and the Makefiles.

## Not tried

* A module and a procedure that make the name of a function of the C library (a
  module `pthread` with a procedure `create`): see "Names in C" below. What
  happens at the link has not been tried.

## What the C code decides

* **Run time errors** stop the program with a message that has the file and the
  line of the Modula-2 source (the exit status is 1): an array index outside of
  the bounds, a division by zero (`DIV`, `MOD`), a `CASE` without a matching label
  and without `ELSE`, `HALT`, and no memory for `NEW`. Compile the C with
  `-DM2_ABORT` to call `abort()` instead of `exit(1)`: the program then ends with
  a signal and leaves a core dump (see `ulimit -c`) for a debugger. Compile with
  `-DM2_NOCHECK` to remove the checks of the indices and of the divisors.
* **`DIV` and `MOD`** are `/` and `%` of C. The Report (PIM4, 8.2.1) says that
  `x DIV y` is the truncated quotient and that
  `x = (x DIV y)*y + (x MOD y)` with `0 <= (x MOD y) < y`; for a negative `x`
  these two statements disagree, so the Report defines the operators for
  non-negative operands only. For a negative operand the C code does what C does:
  `-7 DIV 3 = -2`, `-7 MOD 3 = -1`. A division by zero is a run time error (see above).
* **Overflow of a signed integer** is undefined in C. Compile the C with
  `-fwrapv`: the value then wraps. There is no run time error for an overflow.
* **A value assigned to a subrange variable** is checked at run time only with
  `-R` (see "Options"); an integer constant is always checked when it is translated.
* **`CHAR`** is `unsigned char`: its values are 0..255. A module that is written
  in C has to use `unsigned char` for `CHAR` (and `unsigned char *` for
  `ARRAY OF CHAR`).
* **Names in C**: a procedure `P` of a module `M` is the C function `M_P`, a
  variable is `M_x`. The names are the symbols of the link, so `M_P` must not be
  the name of another function. A module `pthread` with a procedure `create` is
  `pthread_create`, which is a function of the C library: the program does not
  link, or calls the wrong function. Give such a module another name (for
  example `Pthread`; the case counts). Only the names with the prefix of a
  module have been tried against the C library (a program with the names
  `accept`, `exit`, `malloc` and `printf` for its own variables and procedures
  builds and runs); the case of a module that is named like a C library has not.

## Source

`src/arinm2c.h` describes the modules. The tests in `tests/` give the expected
output of each program (`.out`) or the message of the error that the translator
must report (`.err`).

## License

MIT; see `LICENSE`.
