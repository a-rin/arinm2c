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

/* Go's utf8.DecodeRune: the rune at s[0], n > 0 bytes left, and its width */
static uint32_t decode(const uc *s, size_t n, size_t *w)
{
    uint32_t b = s[0], lo = 0x80, hi = 0xBF;
    size_t k, i;
    uint32_t r;

    *w = 1;
    if (b < 0x80)
        return b;
    if (b >= 0xC2 && b <= 0xDF) {
        k = 1; r = b & 0x1F;
    } else if (b >= 0xE0 && b <= 0xEF) {
        k = 2; r = b & 0x0F;
        if (b == 0xE0) lo = 0xA0;
        if (b == 0xED) hi = 0x9F;
    } else if (b >= 0xF0 && b <= 0xF4) {
        k = 3; r = b & 0x07;
        if (b == 0xF0) lo = 0x90;
        if (b == 0xF4) hi = 0x8F;
    } else
        return 0xFFFD;
    if (k >= n)
        return 0xFFFD;
    for (i = 1; i <= k; i++) {
        if (s[i] < lo || s[i] > hi)
            return 0xFFFD;
        lo = 0x80; hi = 0xBF;
        r = r << 6 | (s[i] & 0x3F);
    }
    *w = k + 1;
    return r;
}

uint32_t Strings_RuneCount(uc *v_s, int64_t v_s_high)
{
    size_t n = len(v_s, v_s_high), o = 0, c = 0, w;

    for (; o < n; c++, o += w)
        decode(v_s + o, n - o, &w);
    return (uint32_t)c;
}

uint8_t Strings_Valid(uc *v_s, int64_t v_s_high)
{
    size_t n = len(v_s, v_s_high), o = 0, w;

    while (o < n) {
        /* an encoded U+FFFD is 3 bytes wide, an invalid byte 1 */
        if (decode(v_s + o, n - o, &w) == 0xFFFD && w == 1)
            return 0;
        o += w;
    }
    return 1;
}

void Strings_DecodeRune(uc *v_s, int64_t v_s_high, uint32_t v_inx, uint32_t *v_r, uint32_t *v_size)
{
    size_t n = len(v_s, v_s_high), w = 0;

    if (v_inx >= n) {
        *v_r = 0xFFFD;
        *v_size = 0;
        return;
    }
    *v_r = decode(v_s + v_inx, n - v_inx, &w);
    *v_size = (uint32_t)w;
}

void Strings_AppendRune(uint32_t v_r, uc *v_s, int64_t v_s_high)
{
    uc b[4];
    size_t n = len(v_s, v_s_high), k;

    if (v_r > 0x10FFFF || (v_r >= 0xD800 && v_r <= 0xDFFF))
        v_r = 0xFFFD;
    if (v_r < 0x80) {
        b[0] = (uc)v_r; k = 1;
    } else if (v_r < 0x800) {
        b[0] = (uc)(0xC0 | v_r >> 6); b[1] = (uc)(0x80 | (v_r & 0x3F)); k = 2;
    } else if (v_r < 0x10000) {
        b[0] = (uc)(0xE0 | v_r >> 12); b[1] = (uc)(0x80 | (v_r >> 6 & 0x3F));
        b[2] = (uc)(0x80 | (v_r & 0x3F)); k = 3;
    } else {
        b[0] = (uc)(0xF0 | v_r >> 18); b[1] = (uc)(0x80 | (v_r >> 12 & 0x3F));
        b[2] = (uc)(0x80 | (v_r >> 6 & 0x3F)); b[3] = (uc)(0x80 | (v_r & 0x3F)); k = 4;
    }
    if (n + k <= (size_t)(v_s_high + 1))
        put(v_s + n, v_s_high - (int64_t)n, b, k);
}

uint32_t Strings_ByteIndex(uc *v_s, int64_t v_s_high, uint32_t v_n)
{
    size_t n = len(v_s, v_s_high), o = 0, w;

    while (v_n-- > 0 && o < n) {
        decode(v_s + o, n - o, &w);
        o += w;
    }
    return (uint32_t)o;
}
