/* InOut of PIM: see InOut.def.  A string parameter is a pointer and HIGH. */
#define M2_IMPLEMENTS_InOut
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "InOut.h"

uint8_t InOut_Done;
unsigned char InOut_termCH;

static FILE *in, *out;          /* NULL: the standard stream */

static FILE *input(void) { return in ? in : stdin; }
static FILE *output(void) { return out ? out : stdout; }

static int get(void)
{
    if (!in)
        fflush(stdout);         /* the question before the answer */
    return getc(input());
}

/* the next word, cut to size characters (not terminated when it fills s);
   returns its whole length */
static size_t word(unsigned char *s, size_t size)
{
    size_t n = 0;
    int c;

    do
        c = get();
    while (c != EOF && c <= ' ');
    for (; c != EOF && c > ' ' && c != 127; c = get()) {
        if (n < size)
            s[n] = (unsigned char)c;
        n++;
    }
    if (n < size)
        s[n] = 0;
    InOut_termCH = c == EOF ? 0 : (unsigned char)c;
    return n;
}

void InOut_ReadString(unsigned char *s, int64_t high)
{
    word(s, (size_t)(high + 1));
}

void InOut_Read(unsigned char *ch)
{
    int c = get();

    InOut_Done = c != EOF;
    *ch = c == EOF ? 0 : (unsigned char)c;
}

/* a word of digits (with a sign when min < 0) in min..max */
static int number(long long min, long long max, long long *v)
{
    unsigned char s[128];
    char *p = (char *)s, *end;
    size_t n = word(s, sizeof s);

    if (n == 0 || n >= sizeof s)
        return 0;
    if (min < 0 && (*p == '+' || *p == '-'))
        p++;
    if (*p < '0' || *p > '9')
        return 0;
    errno = 0;
    *v = strtoll((char *)s, &end, 10);
    return !errno && *end == 0 && *v >= min && *v <= max;
}

void InOut_ReadInt(int32_t *x)
{
    long long v;

    InOut_Done = number(INT32_MIN, INT32_MAX, &v);
    if (InOut_Done)
        *x = (int32_t)v;
}

void InOut_ReadCard(uint32_t *x)
{
    long long v;

    InOut_Done = number(0, UINT32_MAX, &v);
    if (InOut_Done)
        *x = (uint32_t)v;
}

/* ask for a name and open it; NULL when it cannot be opened */
static FILE *ask(const char *prompt, const unsigned char *ext, int64_t high,
                 const char *mode)
{
    char name[1024];
    size_t n, e = strnlen((const char *)ext, (size_t)(high + 1));

    fflush(stdout);
    fputs(prompt, stderr);
    if (!fgets(name, sizeof name, stdin))
        return NULL;
    n = strcspn(name, "\r\n");
    name[n] = 0;
    if (n && name[n - 1] == '.') {
        if (n + e >= sizeof name)
            return NULL;
        memcpy(name + n, ext, e);
        name[n + e] = 0;
    }
    return fopen(name, mode);
}

/* close the file of an output; a write error must not be lost */
static int close_out(void)
{
    int bad;

    if (!out)
        return 1;
    bad = ferror(out);
    bad |= fclose(out) != 0;
    out = NULL;
    if (bad)
        fputs("InOut: error writing the output file\n", stderr);
    return !bad;
}

static void close_at_exit(void) { close_out(); }

void InOut_OpenInput(unsigned char *ext, int64_t high)
{
    if (in)
        fclose(in);
    in = NULL;
    in = ask("in> ", ext, high, "r");
    InOut_Done = in != NULL;
}

void InOut_OpenOutput(unsigned char *ext, int64_t high)
{
    static int registered;

    close_out();
    out = ask("out> ", ext, high, "w");
    InOut_Done = out != NULL;
    if (out && !registered)
        registered = atexit(close_at_exit) == 0;
}

void InOut_CloseInput(void)
{
    InOut_Done = !in || fclose(in) == 0;
    in = NULL;
}

void InOut_CloseOutput(void)
{
    InOut_Done = (uint8_t)close_out();
}

void InOut_Write(unsigned char ch) { putc(ch, output()); }
void InOut_WriteLn(void) { putc('\n', output()); }

void InOut_WriteString(unsigned char *s, int64_t high)
{
    fwrite(s, 1, strnlen((char *)s, (size_t)(high + 1)), output());
}

void InOut_WriteInt(int32_t x, uint32_t n)
{
    fprintf(output(), "%*d", (int)n, (int)x);
}

void InOut_WriteCard(uint32_t x, uint32_t n)
{
    fprintf(output(), "%*u", (int)n, (unsigned)x);
}

void InOut_WriteOct(uint32_t x, uint32_t n)
{
    fprintf(output(), "%*o", (int)n, (unsigned)x);
}

void InOut_WriteHex(uint32_t x, uint32_t n)
{
    fprintf(output(), "%*X", (int)n, (unsigned)x);
}
