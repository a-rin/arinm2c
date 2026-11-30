/* CInit is written in C and has an initialization */
#define M2_IMPLEMENTS_CInit
#include <stdint.h>
#include "CInit.h"

static int32_t value;

/* called by every module that imports CInit */
void CInit_init(void)
{
    static int done;
    if (done)
        return;
    done = 1;
    value += 42;
}

int32_t CInit_Value(void)
{
    return value;
}
