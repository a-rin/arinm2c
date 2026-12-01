/* types: the types of Modula-2 and the rules of the integer widths */
#include "arinm2c.h"

Type *mk(Kind k, int size, int sign, const char *cn)
{
    Type *t = calloc(1, sizeof *t);
    t->k = k;
    t->size = size;
    t->sign = sign;
    t->cname = (char *)cn;
    return t;
}

Type *H(Type *t) { return t->host ? t->host : t; }

Type *t_int8, *t_card8, *t_int16, *t_card16, *t_int32, *t_card32,
    *t_int64, *t_card64, *t_bool, *t_char, *t_z, *t_str, *t_nil, *t_byte,
    *t_addr, *t_setlit, *t_sreal, *t_real, *t_lreal, *t_rz;

const char *tname(Type *t)
{
    switch (t->k) {
    case K_INT:
        /* the names of Modula-2, not the types of C (INT32 is INTEGER here) */
        if (t == t_byte)
            return "BYTE";
        switch (t->size) {
        case 1: return t->sign ? "INT8" : "CARD8";
        case 2: return t->sign ? "INT16" : "CARD16";
        case 4: return t->sign ? "INTEGER" : "CARDINAL";
        default: return t->sign ? "LONGINT" : "LONGCARD";
        }
    case K_Z: return "an integer constant";
    case K_RZ: return "a real constant";
    case K_REAL: return t == t_sreal ? "SHORTREAL" : t == t_real ? "REAL" : "LONGREAL";
    case K_BOOL: return "BOOLEAN";
    case K_CHAR: return "CHAR";
    case K_STR: return "a string";
    case K_NIL: return "NIL";
    default: return t->cname ? t->cname : "a structured type";
    }
}

int isint(Type *t) { return t->k == K_INT || t->k == K_Z; }

/* the type of an arithmetic expression: widths must agree (VAL changes them) */
Type *arith(Type *a, Type *b)
{
    if (!isint(a) || !isint(b))
        die("integer operands expected (found %s and %s)", tname(a), tname(b));
    if (a->k == K_Z)
        return H(b);
    if (b->k == K_Z)
        return H(a);
    if (H(a) != H(b))
        die("mixed integer types %s and %s: use VAL", tname(a), tname(b));
    return H(a);
}

int same_formal(Type *a, Type *b)
{
    for (; a->k == K_OPEN && b->k == K_OPEN; a = a->base)
        b = b->base;
    return a == b;
}

int open_dims(Type *t)
{
    int n = 0;
    for (; t->k == K_OPEN; t = t->base)
        n++;
    return n;
}

Type *open_leaf(Type *t)
{
    while (t->k == K_OPEN)
        t = t->base;
    return t;
}

char *high_name(const char *c, int k)
{
    return k ? fmt("%s_high%d", c, k + 1) : fmt("%s_high", c);
}

char *open_params(Type *t, const char *name, int isvar)
{
    int k, n = open_dims(t);
    char *r = fmt("%sv_%s%s", t->cname, name, isvar ? "" : "_in");
    for (k = 0; k < n; k++)
        r = fmt("%s, int64_t %s", r, high_name(fmt("v_%s", name), k));
    return r;
}

char *open_types(Type *t)
{
    int k, n = open_dims(t);
    char *r = fmt("%s", t->cname);
    for (k = 0; k < n; k++)
        r = fmt("%s, int64_t", r);
    return r;
}

int isreal(Type *t) { return t->k == K_REAL || t->k == K_RZ; }

/* the type of an expression of real numbers: the widths must agree */
Type *rarith(Type *a, Type *b)
{
    if (!isreal(a) || !isreal(b))
        die("real operands expected (found %s and %s): FLOAT and TRUNC convert",
            tname(a), tname(b));
    if (a->k == K_RZ)
        return b;
    if (b->k == K_RZ)
        return a;
    if (a != b)
        die("mixed real types %s and %s: use VAL", tname(a), tname(b));
    return a;
}
