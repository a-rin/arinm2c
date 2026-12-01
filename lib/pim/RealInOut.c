/* RealInOut of PIM: see RealInOut.def */
#define M2_IMPLEMENTS_RealInOut
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "InOut.h"
#include "RealInOut.h"

uint8_t RealInOut_Done;

static int digits(const char **p)
{
    const char *s = *p;
    while (**p >= '0' && **p <= '9')
        ++*p;
    return *p > s;
}

void RealInOut_ReadReal(double *x)
{
    char s[128];
    const char *p = s;
    double v;
    int ok;

    InOut_ReadString((unsigned char *)s, (int64_t)sizeof s - 1);
    RealInOut_Done = 0;
    if (!memchr(s, 0, sizeof s))
        return;                 /* too long: do not take a part of it */
    if (*p == '+' || *p == '-')
        p++;
    ok = digits(&p);
    if (ok && *p == '.') {
        p++;
        ok = digits(&p);
    }
    if (ok && (*p == 'E' || *p == 'e')) {
        p++;
        if (*p == '+' || *p == '-')
            p++;
        ok = digits(&p);
    }
    if (!ok || *p)
        return;
    v = strtod(s, NULL);
    if (!isfinite(v))
        return;
    *x = v;
    RealInOut_Done = 1;
}

/* s right justified in n characters */
static void put(const char *s, uint32_t n)
{
    size_t len;

    for (len = strlen(s); len < n; len++)
        InOut_Write(' ');
    InOut_WriteString((unsigned char *)s, (int64_t)strlen(s) - 1);
}

void RealInOut_WriteReal(double x, uint32_t n)
{
    char s[32];

    snprintf(s, sizeof s, "%.6E", x);
    put(s, n);
}

void RealInOut_WriteRealOct(double x)
{
    char s[32];
    uint64_t bits;

    memcpy(&bits, &x, sizeof bits);
    snprintf(s, sizeof s, "%022llo", (unsigned long long)bits);
    put(s, 0);
}
