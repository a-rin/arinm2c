/* symbols: expressions, symbols, scopes and the predeclared names */
#ifndef ARINM2C_SYMBOLS_H
#define ARINM2C_SYMBOLS_H

#include "types.h"

typedef struct Expr {
    char *c;            /* the C text */
    Type *t;
    int isconst;        /* an integer constant with the value v */
    int rconst;         /* a constant real expression */
    long long v;
    int lvalue;
    int istype;         /* a type name (only as an argument of SIZEOF, VAL) */
    char *sraw;         /* the bytes of a string or CHAR constant */
    char *highs[4];     /* an open array: the C text of HIGH of each dimension */
} Expr;

typedef struct Param {
    char *name;
    Type *t;
    int isvar;
} Param;

typedef struct Proc {
    int n;
    Param p[16];        /* ponytail: 16 parameters at most; upgrade: a list */
    Type *ret;
} Proc;

typedef enum { S_VAR, S_CONST, S_TYPE, S_PROC, S_MODULE } SKind;

struct Module;

typedef struct Sym {
    char *name;
    SKind k;
    Type *t;
    char *cname;
    int isvarparam;
    Expr ce;            /* S_CONST */
    Proc *proc;         /* S_PROC */
    struct Module *mod; /* S_MODULE */
    int exported;       /* declared in a definition module */
    int defined;        /* an exported procedure that has its body */
    int imported;       /* copied by FROM m IMPORT x */
    int level;          /* the nesting of the procedure that declares it, 0: module */
    int framed;         /* a variable that lives in the frame of its procedure */
    struct Sym *next;
} Sym;

typedef struct Module {
    char *name;
    Sym *syms;          /* what the definition module declares */
    int noimpl;         /* declared [NOIMPLEMENTATION]: no X_init */
    char md5[33];       /* the version of the definition module */
    int builtin;        /* SYSTEM */
    struct Module **deps;   /* what the definition module imports */
    int ndeps;
    struct Module *next;
} Module;

extern Sym *globals, *locals, *predef;

extern int inproc;

/* the nesting level of the procedure being read (0: module level), whether
   its variables are in a frame, and the lists of the local names of the
   enclosing procedures */
extern int plevel;
extern int cur_framed;
extern Sym *lstack[8];
extern int nl;

extern char *modname;

extern Proc *curproc;

extern int indef;

extern int impl_mode;

extern int mainbody;

extern Module *mods;

Sym *lookup_in(Sym *l, const char *n);

Sym *find(const char *n);

Sym *resolve(Sym *s);

Sym *declare(const char *name, SKind k, Type *t);

void init_predef(void);

#endif
