/* Strings: see Strings.def.  Bytes, as the strings of Go. */
#define M2_IMPLEMENTS_Strings
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "Strings.h"

typedef unsigned char uc;

static size_t len(const uc *s, int64_t high)
{
    return strnlen((const char *)s, (size_t)(high + 1));
}

/* the n bytes of buf into d, cut to fit; buf may be d itself or a part of it */
static void put(uc *d, int64_t dhigh, const uc *buf, size_t n)
{
    size_t room = (size_t)(dhigh + 1);

    if (n > room)
        n = room;
    memmove(d, buf, n);
    if (n < room)
        d[n] = 0;
}

/* the sources are copied first, so that a result may be a source */
static void join(uc *d, int64_t dhigh, const uc *a, size_t na, const uc *b, size_t nb)
{
    uc *t = malloc(na + nb + 1);

    if (!t)
        abort();
    memcpy(t, a, na);
    memcpy(t + na, b, nb);
    put(d, dhigh, t, na + nb);
    free(t);
}

uint32_t Strings_Length(uc *v_s, int64_t v_s_high)
{
    return (uint32_t)len(v_s, v_s_high);
}

void Strings_Assign(uc *v_source, int64_t v_source_high, uc *v_dest, int64_t v_dest_high)
{
    put(v_dest, v_dest_high, v_source, len(v_source, v_source_high));
}

void Strings_Concat(uc *v_s1, int64_t v_s1_high, uc *v_s2, int64_t v_s2_high,
                    uc *v_result, int64_t v_result_high)
{
    join(v_result, v_result_high, v_s1, len(v_s1, v_s1_high), v_s2, len(v_s2, v_s2_high));
}

void Strings_Insert(uc *v_sub, int64_t v_sub_high, uc *v_str, int64_t v_str_high, uint32_t v_inx)
{
    size_t n = len(v_str, v_str_high), ns = len(v_sub, v_sub_high);
    size_t at = v_inx < n ? v_inx : n;
    uc *t = malloc(n + ns + 1);

    if (!t)
        abort();
    memcpy(t, v_str, at);
    memcpy(t + at, v_sub, ns);
    memcpy(t + at + ns, v_str + at, n - at);
    put(v_str, v_str_high, t, n + ns);
    free(t);
}

void Strings_Delete(uc *v_str, int64_t v_str_high, uint32_t v_inx, uint32_t v_len)
{
    size_t n = len(v_str, v_str_high);

    if (v_inx >= n)
        return;
    if (v_len > n - v_inx)
        v_len = (uint32_t)(n - v_inx);
    memmove(v_str + v_inx, v_str + v_inx + v_len, n - v_inx - v_len);
    n -= v_len;
    if (n < (size_t)(v_str_high + 1))
        v_str[n] = 0;
}

uint32_t Strings_Pos(uc *v_pattern, int64_t v_pattern_high, uc *v_s, int64_t v_s_high)
{
    size_t np = len(v_pattern, v_pattern_high), n = len(v_s, v_s_high), i;

    for (i = 0; i + np <= n; i++)
        if (memcmp(v_s + i, v_pattern, np) == 0)
            return (uint32_t)i;
    return (uint32_t)n;
}

void Strings_Copy(uc *v_str, int64_t v_str_high, uint32_t v_inx, uint32_t v_len,
                  uc *v_result, int64_t v_result_high)
{
    size_t n = len(v_str, v_str_high), at = v_inx < n ? v_inx : n;

    if (v_len > n - at)
        v_len = (uint32_t)(n - at);
    put(v_result, v_result_high, v_str + at, v_len);
}

int32_t Strings_CompareStr(uc *v_s1, int64_t v_s1_high, uc *v_s2, int64_t v_s2_high)
{
    size_t n1 = len(v_s1, v_s1_high), n2 = len(v_s2, v_s2_high);
    int c = memcmp(v_s1, v_s2, n1 < n2 ? n1 : n2);

    if (c == 0)
        c = n1 < n2 ? -1 : n1 > n2;
    return c < 0 ? -1 : c > 0;
}
