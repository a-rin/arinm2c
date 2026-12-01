/* expr: type checking and C text of expressions, designators and calls */
#include "arinm2c.h"

char *numc(long long v)
{
    if (v == INT64_MIN)
        return "(-9223372036854775807LL - 1)";
    if (v < 0)
        return v >= -2147483647LL ? fmt("(%lld)", v) : fmt("(%lldLL)", v);
    return v <= 2147483647LL ? fmt("%lld", v) : fmt("%lldLL", v);
}

Expr constint(long long v)
{
    Expr e;
    memset(&e, 0, sizeof e);
    e.t = t_z;
    e.isconst = 1;
    e.v = v;
    e.c = numc(v);
    return e;
}

static int sig_equal(Proc *a, Proc *b)
{
    int i;
    if (a->n != b->n || a->ret != b->ret)
        return 0;
    for (i = 0; i < a->n; i++)
        if (!same_formal(a->p[i].t, b->p[i].t) || a->p[i].isvar != b->p[i].isvar)
            return 0;
    return 1;
}

static int isset(Type *t) { return t->k == K_SET || t->k == K_SETLIT; }

/* the value of a constant: an integer, an enumeration constant, a character */
long long cval(Expr *e)
{
    if (e->t->k == K_CHAR && e->sraw)
        return (unsigned char)e->sraw[0];
    return e->v;
}

/* where an argument is passed: added to the messages of check_assign */
static const char *where = "";

/* a string constant (one character is also a CHAR) */
static int isstring(Expr *e)
{
    return e->t->k == K_STR || (e->t->k == K_CHAR && e->sraw);
}

/* the left value or constant e can be assigned to a variable of type dst */
void check_assign(Type *dst, Expr *e, const char *what)
{
    Type *s = e->t;
    int ok = 0;
    if (e->istype)
        die("a type name cannot be used here");
    switch (dst->k) {
    case K_INT:
        /* the PIM4 Report: a value assigned to a subrange variable "must lie
           within the specified interval". A constant is checked here, the other
           values when the program runs, with -R (conv) */
        ok = s->k == K_Z || (s->k == K_INT && s->size == dst->size);
        if (s->k == K_INT && !ok)
            die("cannot %s %s to %s%s: use VAL", what, tname(s), tname(dst), where);
        if (ok && dst->sub && e->isconst && (e->v < dst->slo || e->v > dst->shi))
            die("the constant %lld is outside the range %lld..%lld", e->v,
                dst->slo, dst->shi);
        break;
    case K_REAL:
        ok = s->k == K_RZ || s == dst;
        if (s->k == K_REAL && !ok)
            die("cannot %s %s to %s%s: use VAL", what, tname(s), tname(dst), where);
        break;
    case K_BOOL: ok = s->k == K_BOOL; break;
    case K_CHAR: ok = s->k == K_CHAR; break;
    case K_ENUM: ok = s->k == K_ENUM && H(s) == H(dst); break;
    case K_PTR:
        ok = s->k == K_NIL || s == dst ||
             (s->k == K_PTR && (dst->isaddr || s->isaddr));
        break;
    case K_SET: ok = s->k == K_SETLIT || s == dst; break;
    case K_PROC:
        ok = s->k == K_NIL ||
             (s->k == K_PROC && (s == dst || sig_equal(s->sig, dst->sig)));
        break;
    case K_REC: ok = s == dst; break;
    case K_ARR:
        /* PIM4: a string of n1 characters can be assigned to an array of
           n2 >= n1 characters; 0C follows a shorter one */
        ok = s == dst || (dst->base == t_char && isstring(e));
        if (ok && s != dst &&
            (long long)strlen(e->sraw) > dst->hi - dst->lo + 1)
            die("a string of %d characters does not fit in %lld%s",
                (int)strlen(e->sraw), dst->hi - dst->lo + 1, where);
        break;
    default: break;
    }
    if (!ok)
        die("cannot %s %s to %s%s", what, tname(s), tname(dst), where);
}

int range_check;

char *ordv(const char *c)
{
    return fmt("(int64_t)(%s)", c);
}

/* ponytail: the bounds and the value are int64_t; ceiling: a subrange of
   LONGCARD above the largest int64_t; upgrade: an unsigned check */
char *sub_check(Type *t, const char *v)
{
    return fmt("(%s)m2_sub(%s, %s, %s, %s, %d)", t->cname, v, numc(t->slo),
               numc(t->shi), cstr(srcname), errline);
}

/* an expression of integer type converted to type t (C text) */
char *conv(Type *dst, Expr *e)
{
    /* the C initializer fills the rest of the array with 0 */
    if (dst->k == K_ARR && isstring(e))
        return fmt("(%s){%s}", dst->cname, cstr(e->sraw));
    /* an integer constant is checked by check_assign */
    if (range_check && dst->sub && !(dst->k == K_INT && e->isconst))
        return sub_check(dst, ordv(e->c));
    if (dst->k == K_INT && isint(e->t))
        return fmt("(%s)(%s)", dst->cname, e->c);
    if (dst->k == K_REAL && isreal(e->t))
        return fmt("(%s)(%s)", dst->cname, e->c);
    return e->c;
}

/* the C arguments (a pointer and the high bound) for an open array parameter */
static char *open_arg(Type *pt, Expr *a, const char *who)
{
    Type *el = pt->base;
    int n = open_dims(pt), k;
    if (n > 1) {
        /* ARRAY OF ARRAY OF T: the elements are contiguous */
        Type *leaf = open_leaf(pt);
        char *r;
        if (a->t->k == K_OPEN && open_dims(a->t) == n && open_leaf(a->t) == leaf) {
            r = fmt("%s", a->c);
            for (k = 0; k < n; k++)
                r = fmt("%s, %s", r, a->highs[k]);
            return r;
        } else {
            Type *x = a->t;
            r = fmt("(%s)&%s", pt->cname, a->c);
            for (k = 0; k < n; k++) {
                if (x->k != K_ARR)
                    die("the argument of '%s' does not fit the open array "
                        "parameter", who);
                r = fmt("%s, %lld", r, x->hi - x->lo);
                x = x->base;
            }
            if (x != leaf || !a->lvalue)
                die("the argument of '%s' does not fit the open array "
                    "parameter", who);
            return r;
        }
    }
    if (el == t_byte) {
        if (a->t->k == K_OPEN)
            return fmt("(uint8_t *)%s, ((%s) + 1) * (int64_t)sizeof(*%s) - 1",
                       a->c, a->highs[0], a->c);
        if (!a->lvalue)
            die("an argument of '%s' for ARRAY OF BYTE must be a variable", who);
        return fmt("(uint8_t *)&%s, (int64_t)sizeof(%s) - 1", a->c, a->c);
    }
    if (a->t->k == K_STR || (a->t->k == K_CHAR && a->sraw)) {
        if (el != t_char)
            die("a string cannot be passed to '%s'", who);
        return fmt("(unsigned char *)%s, %d", cstr(a->sraw),
                   a->t->k == K_CHAR ? 0 : (int)strlen(a->sraw) - 1);
    }
    if (a->t->k == K_ARR && a->t->base == el)
        return fmt("%s.a, %lld", a->c, a->t->hi - a->t->lo);
    if (a->t->k == K_OPEN && a->t->base == el)
        return fmt("%s, %s", a->c, a->highs[0]);
    die("the argument of '%s' does not fit the open array parameter", who);
}

/* the C text that checks an index and gives the offset of the element: the
   index i must be in lo..hi (hi is a C text: the high bound of an open array) */
static char *idx_check(const char *i, const char *lo, const char *hi)
{
    return fmt("m2_idx(%s, %s, %s, %s, %d)", i, lo, hi, cstr(srcname), errline);
}

/* a variable of this procedure lives in the frame _fr if the procedure has
   nested procedures; the variable of an enclosing procedure is in the frame
   that the static link _up points to (_up->_up for the one above) */
char *var_text(Sym *s)
{
    int hops;
    char *r;
    if (s->level == 0)
        return s->cname;
    if (s->level == plevel)
        return s->framed ? fmt("_fr.%s", s->cname) : s->cname;
    hops = plevel - 1 - s->level;
    r = "_up";
    while (hops-- > 0)
        r = fmt("%s->_up", r);
    return fmt("%s->%s", r, s->cname);
}

char *static_link(int pl)
{
    int hops;
    char *r;
    if (plevel == pl)
        return "&_fr";
    hops = plevel - 1 - pl;
    r = "_up";
    while (hops-- > 0)
        r = fmt("%s->_up", r);
    return r;
}

Expr call_with(Proc *p, const char *cfunc, const char *name,
                      int want_result, const char *link)
{
    Expr e;
    char *args = "";
    int i = 0;
    memset(&e, 0, sizeof e);
    if (want_result && !p->ret)
        die("'%s' is a procedure and has no value", name);
    if (!want_result && p->ret)
        die("the value of the function '%s' is not used", name);
    if (accept("(")) {
        if (!is(")")) {
            do {
                Expr a;
                if (i >= p->n)
                    die("too many arguments for '%s'", name);
                a = expr();
                if (p->p[i].t->k == K_OPEN) {
                    args = fmt("%s%s%s", args, i ? ", " : "",
                               open_arg(p->p[i].t, &a, name));
                } else if (p->p[i].isvar) {
                    /* PIM4: ADDRESS is compatible with all pointer types */
                    int anyptr = p->p[i].t->isaddr && a.t->k == K_PTR;
                    if (!a.lvalue || (a.t != p->p[i].t && !anyptr))
                        die("argument %d of '%s' must be a variable of type %s",
                            i + 1, name, tname(p->p[i].t));
                    args = fmt("%s%s%s&%s", args, i ? ", " : "",
                               a.t != p->p[i].t ? "(void **)" : "", a.c);
                } else {
                    where = fmt(" (argument %d of '%s')", i + 1, name);
                    check_assign(p->p[i].t, &a, "pass");
                    where = "";
                    args = fmt("%s%s%s", args, i ? ", " : "",
                               conv(p->p[i].t, &a));
                }
                i++;
            } while (accept(","));
        }
        expect(")");
    }
    if (i != p->n)
        die("too few arguments for '%s'", name);
    e.t = p->ret;
    e.c = fmt("%s(%s%s%s)", cfunc, link ? link : "",
              (link && args[0]) ? ", " : "", args);
    return e;
}

Expr call(Sym *s, int want_result)
{
    if (!s->proc)
        die("'%s' cannot be used here", s->name);
    return call_with(s->proc, s->cname, s->name, want_result,
                     s->level > 0 ? static_link(s->level) : NULL);
}

/* a procedure name used as a value (assigned to a procedure variable) */
static Expr procvalue(Sym *s)
{
    Expr e;
    memset(&e, 0, sizeof e);
    if (s->level > 0)
        die("the nested procedure '%s' cannot be used as a value", s->name);
    if (!s->t) {
        s->t = mk(K_PROC, 8, 0, NULL);
        s->t->sig = s->proc;
    }
    e.t = s->t;
    e.c = s->cname;
    return e;
}

With with_stack[16];

int nwith;

int with_field(const char *n, Expr *e)
{
    int i;
    for (i = nwith - 1; i >= 0; i--) {
        Field *f;
        for (f = with_stack[i].rec->fields; f; f = f->next)
            if (!strcmp(f->name, n)) {
                memset(e, 0, sizeof *e);
                e->c = fmt("%s.f_%s", with_stack[i].c, n);
                e->t = f->t;
                e->lvalue = 1;
                return 1;
            }
    }
    return 0;
}

Expr designator(Sym *s)
{
    Expr e;
    memset(&e, 0, sizeof e);
    if (s->k == S_CONST)
        return s->ce;
    if (s->k == S_TYPE) {
        e.istype = 1;
        e.t = s->t;
        e.c = s->t->cname;
        return e;
    }
    {
        char *vt = var_text(s);
        e.c = (s->isvarparam && s->t->k != K_OPEN) ? fmt("(*%s)", vt) : vt;
        e.t = s->t;
        e.lvalue = 1;
        if (s->t->k == K_OPEN) {
            int k;
            for (k = 0; k < open_dims(s->t); k++)
                e.highs[k] = high_name(vt, k);
        }
    }
    return designator_tail(e);
}

Expr designator_tail(Expr e)
{
    for (;;) {
        if (accept(".")) {
            Field *f;
            char *n = ident();
            if (e.t->k != K_REC)
                die("'.%s': not a record", n);
            for (f = e.t->fields; f && strcmp(f->name, n); f = f->next)
                ;
            if (!f)
                die("the record has no field '%s'", n);
            e.c = fmt("%s.f_%s", e.c, n);
            e.t = f->t;
        } else if (accept("[")) {
            do {
                Expr i = expr();
                if (e.t->k == K_OPEN) {
                    int k;
                    if (!isint(i.t))
                        die("an index must be an integer");
                    if (e.t->base->k == K_OPEN) {
                        char *stride = "1";
                        for (k = 1; e.highs[k]; k++)
                            stride = fmt("%s * ((%s) + 1)", stride, e.highs[k]);
                        e.c = fmt("(%s + %s * %s)", e.c,
                                  idx_check(i.c, "0", e.highs[0]), stride);
                        for (k = 0; k < 3; k++)
                            e.highs[k] = e.highs[k + 1];
                        e.highs[3] = NULL;
                    } else {
                        e.c = fmt("%s[%s]", e.c, idx_check(i.c, "0", e.highs[0]));
                        e.highs[0] = NULL;
                    }
                    e.t = e.t->base;
                    continue;
                }
                if (e.t->k != K_ARR)
                    die("indexing of a type that is not an array");
                if (!isint(i.t) && i.t->k != K_ENUM && i.t->k != K_CHAR)
                    die("an index must be an ordinal value");
                if ((i.isconst || (i.t->k == K_CHAR && i.sraw)) &&
                    (cval(&i) < e.t->lo || cval(&i) > e.t->hi))
                    die("the index %lld is outside the range %lld..%lld",
                        cval(&i), e.t->lo, e.t->hi);
                e.c = fmt("%s.a[%s]", e.c,
                          idx_check(i.c, fmt("%lldLL", e.t->lo),
                                    fmt("%lldLL", e.t->hi)));
                e.t = e.t->base;
            } while (accept(","));
            expect("]");
        } else if (accept("^")) {
            if (e.t->k != K_PTR)
                die("'^' of a type that is not a pointer");
            if (!e.t->base)
                die("'^' of an ADDRESS or of an opaque type");
            if (e.t->base->k == K_FWD)
                die("the target type of the pointer is not declared");
            if (e.t->copaque)
                e.c = fmt("(*(%s *)%s)", e.t->base->cname, e.c);
            else
                e.c = fmt("(*%s)", e.c);
            e.t = e.t->base;
        } else
            break;
    }
    return e;
}

/* a procedure variable followed by arguments is a call */
static Expr finish_call(Expr e, const char *name)
{
    if (e.t->k == K_PROC && is("("))
        return call_with(e.t->sig, e.c, name, 1, NULL);
    return e;
}

static Expr set_constructor(void)
{
    Expr e;
    char *c = NULL;
    memset(&e, 0, sizeof e);
    if (!is("}")) {
        do {
            Expr a = expr(), b;
            char *part;
            if (!isint(a.t) && a.t->k != K_ENUM && a.t->k != K_CHAR)
                die("a set element must be an ordinal value");
            if (accept("..")) {
                b = expr();
                part = fmt("m2_range(%s, %s)", a.c, b.c);
            } else
                part = fmt("m2_bit(%s)", a.c);
            c = c ? fmt("%s | %s", c, part) : part;
        } while (accept(","));
    }
    expect("}");
    e.t = t_setlit;
    e.c = c ? fmt("(%s)", c) : "((uint64_t)0)";
    return e;
}

/* MAX(T) and MIN(T): the largest and the smallest value of the type T. An
   integer result is like a literal, as the result of HIGH and ORD is */
static Expr extreme(Type *t, int max)
{
    const char *who = max ? "MAX" : "MIN";
    Expr e;
    memset(&e, 0, sizeof e);
    e.t = t;
    if (t->k == K_REAL) {
        const char *m = t == t_sreal ? "FLT_MAX"
                        : t == t_lreal ? "LDBL_MAX" : "DBL_MAX";
        e.rconst = 1;
        e.c = max ? (char *)m : fmt("(-%s)", m);
        return e;
    }
    if (t->k == K_INT && !t->sub) {
        uint64_t all = t->size == 8 ? UINT64_MAX
                                    : ((uint64_t)1 << (8 * t->size)) - 1;
        long long top = (long long)(all >> 1);
        if (t->sign)
            return constint(max ? top : -top - 1);
        if (!max)
            return constint(0);
        if (t->size < 8)
            return constint((long long)all);
        /* ponytail: a constant is an int64_t, so MAX of CARD64 is not one: it
           cannot be used in CONST or in a bound; upgrade: unsigned constants */
        e.c = "UINT64_MAX";
        return e;
    }
    if (t->k == K_CHAR) {
        unsigned char c = t->sub ? (max ? t->shi : t->slo) : (max ? 255 : 0);
        char *s = calloc(2, 1);
        s[0] = (char)c;
        e.sraw = s;
        e.c = cchar(c);
        return e;
    }
    if (t->k != K_INT && t->k != K_ENUM && t->k != K_BOOL)
        die("%s: %s has no order", who, tname(t));
    e.isconst = 1;
    if (t->k == K_BOOL && !t->sub)
        e.v = max;
    else
        e.v = max ? t->shi : t->slo;
    if (t->k == K_INT)
        return constint(e.v);
    e.c = numc(e.v);
    return e;
}

/* (x) of SIZE, SIZEOF and TSIZE (typeonly): the size in bytes */
static Expr size_of(const char *who, int typeonly)
{
    Expr a, e;
    char *c;
    memset(&e, 0, sizeof e);
    expect("(");
    a = expr();
    expect(")");
    if (typeonly && !a.istype)
        die("%s needs the name of a type", who);
    if (!a.istype && a.t->k == K_STR)
        die("%s of a string constant", who);
    if (!a.istype && a.t->k == K_OPEN) {
        /* the C of a VAR open array is a pointer: count the elements */
        int k, n = open_dims(a.t);
        c = fmt("(int64_t)sizeof(%s)", open_leaf(a.t)->cname);
        for (k = 0; k < n; k++)
            c = fmt("%s * ((int64_t)(%s) + 1)", c, a.highs[k]);
    } else
        c = fmt("(int64_t)sizeof(%s)", a.istype ? a.t->cname : a.c);
    e.t = t_z;
    e.c = fmt("(%s)", c);
    return e;
}

static Expr factor(void)
{
    Expr e;
    memset(&e, 0, sizeof e);
    if (tok.k == T_NUM) {
        e = constint(tok.v);
        next();
        return e;
    }
    if (tok.k == T_REAL) {
        e.t = t_rz;
        e.c = tok.s;
        e.rconst = 1;
        next();
        return e;
    }
    if (tok.k == T_STR) {
        e.sraw = tok.s;
        if (strlen(tok.s) == 1 || tok.ischar) {
            e.t = t_char;
            e.c = cchar((unsigned char)tok.s[0]);
        } else {
            e.t = t_str;
            e.c = cstr(tok.s);
        }
        next();
        return e;
    }
    if (accept("{"))
        return set_constructor();
    if (accept("(")) {
        e = expr();
        expect(")");
        if (!e.isconst)
            e.c = fmt("(%s)", e.c);
        e.lvalue = 0;
        return e;
    }
    if (accept("NOT") || accept("~")) {
        e = factor();
        if (e.t->k != K_BOOL)
            die("NOT needs a BOOLEAN");
        e.c = fmt("(!%s)", e.c);
        e.lvalue = 0;
        return e;
    }
    if (tok.k == T_ID) {
        char *n = ident();
        Expr w;
        Sym *s;
        if (with_field(n, &w))
            return finish_call(designator_tail(w), n);
        s = resolve(find(n));
        if (s && s->k == S_PROC && !s->proc && !strcmp(s->name, "TSIZE"))
            return size_of("TSIZE", 1);
        if (s && s->k == S_PROC && !s->proc) {
            Expr a;
            expect("(");
            a = expr();
            expect(")");
            if (!a.lvalue)
                die("ADR needs a variable");
            e.t = t_addr;
            e.c = fmt("((void *)&%s)", a.c);
            return e;
        }
        if (s && s->k == S_PROC) {
            if (is("("))
                return call(s, 1);
            return procvalue(s);
        }
        if (s && s->k == S_TYPE && s->t->k == K_SET && is("{")) {
            /* Digits{1, 2} */
            next();
            e = set_constructor();
            e.t = s->t;
            return e;
        }
        if (s)
            return finish_call(designator(s), n);
        /* built-in functions */
        if (!strcmp(n, "HIGH")) {
            Expr a;
            expect("(");
            a = expr();
            expect(")");
            if (a.t->k == K_OPEN) {
                e.t = t_z;
                e.c = fmt("((int64_t)(%s))", a.highs[0]);
                return e;
            }
            if (a.t->k == K_ARR)
                return constint(a.t->hi);
            if (a.t->k == K_STR)
                return constint((long long)strlen(a.sraw) - 1);
            die("HIGH needs an array");
        }
        if (!strcmp(n, "MAX") || !strcmp(n, "MIN")) {
            Expr a;
            expect("(");
            a = expr();
            expect(")");
            if (!a.istype)
                die("%s needs the name of a type", n);
            return extreme(a.t, n[1] == 'A');
        }
        if (!strcmp(n, "SIZE") || !strcmp(n, "SIZEOF"))
            return size_of(n, 0);
        if (!strcmp(n, "VAL")) {
            Expr a, b;
            expect("(");
            a = expr();
            expect(",");
            b = expr();
            expect(")");
            if (a.istype && a.t->isaddr && b.t->k == K_INT && b.t->size == 8 &&
                !b.t->sign) {
                e.t = a.t;
                e.c = fmt("((void *)(uintptr_t)(%s))", b.c);
                return e;
            }
            if (a.istype && a.t->k == K_INT && a.t->size == 8 && !a.t->sign &&
                b.t->isaddr) {
                e.t = a.t;
                e.c = fmt("((uint64_t)(uintptr_t)(%s))", b.c);
                return e;
            }
            if (a.istype && a.t->k == K_REAL && isreal(b.t)) {
                e.t = a.t;
                e.c = fmt("((%s)(%s))", a.t->cname, b.c);
                return e;
            }
            if (!a.istype || (a.t->k != K_INT && a.t->k != K_ENUM &&
                              a.t->k != K_CHAR))
                die("VAL: an ordinal type expected as the first argument");
            if (!isint(b.t) && b.t->k != K_CHAR && b.t->k != K_BOOL &&
                b.t->k != K_ENUM)
                die("VAL: an ordinal value expected");
            e.t = a.t;
            e.c = fmt("((%s)(%s))", a.t->cname, b.c);
            return e;
        }
        if (!strcmp(n, "FLOAT")) {
            Expr a;
            expect("(");
            a = expr();
            expect(")");
            if (!isint(a.t))
                die("FLOAT: an integer expected");
            e.t = t_real;
            e.c = fmt("((double)(%s))", a.c);
            return e;
        }
        if (!strcmp(n, "TRUNC")) {
            Expr a;
            expect("(");
            a = expr();
            expect(")");
            if (!isreal(a.t))
                die("TRUNC: a real number expected");
            e.t = t_z;
            e.c = fmt("((int64_t)(%s))", a.c);
            return e;
        }
        if (!strcmp(n, "ORD")) {
            Expr a;
            expect("(");
            a = expr();
            expect(")");
            if (a.t->k != K_CHAR && a.t->k != K_BOOL && a.t->k != K_INT &&
                a.t->k != K_ENUM)
                die("ORD: an ordinal value expected");
            e.t = t_z;
            e.c = fmt("((int64_t)(%s))", a.c);
            return e;
        }
        if (!strcmp(n, "CHR")) {
            Expr a;
            expect("(");
            a = expr();
            expect(")");
            if (!isint(a.t))
                die("CHR: an integer expected");
            e.t = t_char;
            e.c = fmt("((unsigned char)(%s))", a.c);
            return e;
        }
        if (!strcmp(n, "CAP")) {
            Expr a;
            expect("(");
            a = expr();
            expect(")");
            check_assign(t_char, &a, "pass");
            e.t = t_char;
            e.c = fmt("m2_cap(%s)", conv(t_char, &a));
            return e;
        }
        if (!strcmp(n, "ODD")) {
            Expr a;
            expect("(");
            a = expr();
            expect(")");
            if (!isint(a.t))
                die("ODD: an integer expected");
            e.t = t_bool;
            e.c = fmt("(((%s) & 1) != 0)", a.c);
            return e;
        }
        if (!strcmp(n, "ABS")) {
            Expr a;
            expect("(");
            a = expr();
            expect(")");
            if (!isreal(a.t) && (!isint(a.t) || (a.t->k == K_INT && !a.t->sign)))
                die("ABS: a signed number expected");
            e.t = a.t;
            /* a function, so that the argument is evaluated once */
            e.c = fmt("((%s)%s(%s))", a.t->cname,
                      isreal(a.t) ? "m2_absr" : "m2_absi", a.c);
            return e;
        }
        at_name(), die("'%s' is not declared", n);
    }
    die("expression expected, found '%s'",
        tok.k == T_EOF ? "end of file" : tok.s);
    return e;
}

char *ctype_of(Type *t) { return t->k == K_Z ? "int64_t" : t->cname; }

static Expr intop(const char *op, Expr a, Expr b)
{
    Expr e;
    Type *rt = arith(a.t, b.t);
    memset(&e, 0, sizeof e);
    e.t = rt;
    if (a.isconst && b.isconst) {
        long long x = a.v, y = b.v, r = 0;
        if (!strcmp(op, "+")) r = x + y;
        else if (!strcmp(op, "-")) r = x - y;
        else if (!strcmp(op, "*")) r = x * y;
        else {
            if (y == 0)
                die("division by zero in a constant");
            r = !strcmp(op, "/") ? x / y : x % y;
        }
        return constint(r);
    }
    /* ponytail: DIV and MOD are C's / and %, and + - * are C's: for a negative
       operand the PIM4 Report is silent (its equation and "truncated quotient"
       disagree), so -7 DIV 3 = -2 and -7 MOD 3 = -1 as in C; a division by zero
       is a run time error (m2_chk); a signed overflow is undefined in C, so compile the C with -fwrapv
       (it then wraps); ceiling: no run-time error for an overflow; upgrade:
       __builtin_add_overflow. */
    {
        char *bc = b.c;
        if (!strcmp(op, "/") || !strcmp(op, "%"))
            bc = fmt("m2_chk(%s, %s, %d)", b.c, cstr(srcname), errline);
        e.c = fmt("((%s)(%s %s %s))", ctype_of(rt), a.c, op, bc);
    }
    return e;
}

/* + - * and the real division (op "/r") */
static Expr realop(const char *op, Expr a, Expr b)
{
    Expr e;
    Type *rt = rarith(a.t, b.t);
    const char *co = !strcmp(op, "/r") ? "/" : op;
    memset(&e, 0, sizeof e);
    if (!strcmp(op, "%"))
        die("MOD needs integers");
    e.t = rt;
    e.rconst = a.rconst && b.rconst;
    e.c = fmt("((%s)(%s %s %s))", rt->cname, a.c, co, b.c);
    return e;
}

static Expr setop(const char *op, Expr a, Expr b)
{
    Expr e;
    const char *co = !strcmp(op, "+") ? "|" : !strcmp(op, "-") ? "& ~" : "&";
    memset(&e, 0, sizeof e);
    if (!isset(a.t) || !isset(b.t))
        die("a set operator needs two sets");
    if (a.t->k == K_SET && b.t->k == K_SET && a.t != b.t)
        die("sets of different types");
    e.t = a.t->k == K_SET ? a.t : b.t;
    e.c = fmt("(%s %s %s)", a.c, co, b.c);
    return e;
}

static Expr addop(const char *op, Expr a, Expr b)
{
    if (isreal(a.t) || isreal(b.t))
        return realop(op, a, b);
    if (isset(a.t) || isset(b.t))
        return setop(op, a, b);
    return intop(op, a, b);
}

static Expr term(void)
{
    Expr a = factor();
    for (;;) {
        Expr b;
        const char *op;
        if (accept("*"))
            op = "*";
        else if (accept("DIV"))
            op = "/";
        else if (accept("MOD"))
            op = "%";
        else if (accept("AND") || accept("&")) {
            b = factor();
            if (a.t->k != K_BOOL || b.t->k != K_BOOL)
                die("AND needs BOOLEAN operands");
            a.c = fmt("(%s && %s)", a.c, b.c);
            a.isconst = 0;
            a.lvalue = 0;
            continue;
        } else if (accept("/"))
            op = "/r";
        else
            return a;
        b = factor();
        if (isreal(a.t) || isreal(b.t)) {
            if (!strcmp(op, "/"))
                die("DIV needs integers");
            a = realop(op, a, b);
        } else if (!strcmp(op, "/r")) {
            die("'/' needs real numbers (DIV divides integers)");
        } else if (isset(a.t) || isset(b.t)) {
            if (strcmp(op, "*"))
                die("this operator is not defined for sets");
            a = setop(op, a, b);
        } else
            a = intop(op, a, b);
    }
}

static Expr simple(void)
{
    Expr a;
    int neg = 0;
    if (accept("-"))
        neg = 1;
    else
        accept("+");
    a = term();
    if (neg && isreal(a.t)) {
        a.c = fmt("(-%s)", a.c);
        a.lvalue = 0;
    } else if (neg) {
        if (!isint(a.t) || (a.t->k == K_INT && !a.t->sign))
            die("unary minus needs a signed integer");
        if (a.isconst)
            a = constint(-a.v);
        else
            a.c = fmt("((%s)(-%s))", ctype_of(a.t), a.c);
        a.lvalue = 0;
    }
    for (;;) {
        Expr b;
        if (accept("+")) {
            b = term();
            a = addop("+", a, b);
        } else if (accept("-")) {
            b = term();
            a = addop("-", a, b);
        } else if (accept("OR")) {
            b = term();
            if (a.t->k != K_BOOL || b.t->k != K_BOOL)
                die("OR needs BOOLEAN operands");
            a.c = fmt("(%s || %s)", a.c, b.c);
            a.isconst = 0;
            a.lvalue = 0;
        } else
            return a;
    }
}

Expr expr(void)
{
    Expr a = simple(), b, e;
    const char *op = NULL;
    if (is("=")) op = "==";
    else if (is("#") || is("<>")) op = "!=";
    else if (is("<")) op = "<";
    else if (is("<=")) op = "<=";
    else if (is(">")) op = ">";
    else if (is(">=")) op = ">=";
    else if (is("IN")) op = "IN";
    if (!op)
        return a;
    next();
    b = simple();
    if (a.istype || b.istype)
        die("a type name cannot be used here");
    memset(&e, 0, sizeof e);
    e.t = t_bool;
    if (!strcmp(op, "IN")) {
        if (!isset(b.t) || (!isint(a.t) && a.t->k != K_ENUM && a.t->k != K_CHAR))
            die("IN needs an ordinal value and a set");
        e.c = fmt("(((%s) >> (%s)) & 1)", b.c, a.c);
        return e;
    }
    if (isset(a.t) || isset(b.t)) {
        if (!isset(a.t) || !isset(b.t) ||
            (a.t->k == K_SET && b.t->k == K_SET && a.t != b.t))
            die("cannot compare %s with %s", tname(a.t), tname(b.t));
        if (!strcmp(op, "==") || !strcmp(op, "!="))
            e.c = fmt("(%s %s %s)", a.c, op, b.c);
        else if (!strcmp(op, "<="))
            e.c = fmt("((%s & ~%s) == 0)", a.c, b.c);
        else if (!strcmp(op, ">="))
            e.c = fmt("((%s & ~%s) == 0)", b.c, a.c);
        else
            die("this comparison is not defined for sets");
        return e;
    }
    if (isreal(a.t) || isreal(b.t))
        rarith(a.t, b.t);
    else if (isint(a.t) && isint(b.t))
        arith(a.t, b.t);
    else if (a.t->k == K_CHAR && b.t->k == K_CHAR)
        ;
    else if (a.t->k == K_ENUM && b.t->k == K_ENUM && H(a.t) == H(b.t))
        ;
    else if (a.t->k == K_BOOL && b.t->k == K_BOOL &&
             (!strcmp(op, "==") || !strcmp(op, "!=")))
        ;
    else if ((a.t->k == K_PTR || a.t->k == K_NIL) &&
             (b.t->k == K_PTR || b.t->k == K_NIL) &&
             (a.t == b.t || a.t->k == K_NIL || b.t->k == K_NIL ||
              a.t->isaddr || b.t->isaddr) &&
             (!strcmp(op, "==") || !strcmp(op, "!=")))
        ;
    else
        die("cannot compare %s with %s", tname(a.t), tname(b.t));
    memset(&e, 0, sizeof e);
    e.t = t_bool;
    e.c = fmt("(%s %s %s)", a.c, op, b.c);
    return e;
}

Expr constexpr_(void)
{
    Expr e = expr();
    if (!e.isconst && !(e.t->k == K_CHAR && e.sraw) && e.t->k != K_BOOL &&
        e.t->k != K_STR && !e.rconst)
        die("a constant expression is expected");
    return e;
}
