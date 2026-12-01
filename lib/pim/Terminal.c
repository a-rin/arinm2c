/* Terminal of PIM: see Terminal.def.  The input is read with stdio, as in
   InOut, so that the two do not take characters from each other. */
#define M2_IMPLEMENTS_Terminal
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include "Terminal.h"

static unsigned char last;
static int again;

static int get(void)
{
    int c = getc(stdin);

    last = c == EOF ? 0 : (unsigned char)c;
    return c;
}

void Terminal_Read(unsigned char *ch)
{
    if (again) {
        again = 0;
    } else {
        fflush(stdout);
        get();
    }
    *ch = last;
}

/* ponytail: a signal between the two tcsetattr leaves the terminal without
   line editing; upgrade: a handler that restores it */
void Terminal_BusyRead(unsigned char *ch)
{
    struct termios old, raw;
    int tty, flags;

    if (again) {
        again = 0;
        *ch = last;
        return;
    }
    fflush(stdout);
    tty = tcgetattr(0, &old) == 0;
    if (tty) {
        raw = old;
        raw.c_lflag &= ~(tcflag_t)ICANON;
        raw.c_cc[VMIN] = 1;
        raw.c_cc[VTIME] = 0;
        tcsetattr(0, TCSANOW, &raw);
    }
    flags = fcntl(0, F_GETFL);
    if (flags != -1)
        fcntl(0, F_SETFL, flags | O_NONBLOCK);
    if (get() == EOF)
        clearerr(stdin);        /* nothing yet is not the end */
    if (flags != -1)
        fcntl(0, F_SETFL, flags);
    if (tty)
        tcsetattr(0, TCSANOW, &old);
    *ch = last;
}

void Terminal_ReadAgain(void) { again = 1; }

void Terminal_Write(unsigned char ch) { putchar(ch); }
void Terminal_WriteLn(void) { putchar('\n'); }

void Terminal_WriteString(unsigned char *s, int64_t high)
{
    fwrite(s, 1, strnlen((char *)s, (size_t)(high + 1)), stdout);
}
