/* Storage of PIM: see Storage.def */
#define M2_IMPLEMENTS_Storage
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Storage.h"

/* a is the address of a pointer of any type: copy the bytes of the pointer,
   do not write it as a void * (aliasing) */
void Storage_ALLOCATE(void **a, uint32_t size)
{
    void *p = calloc(1, size ? size : 1);

    if (!p) {
        fputs("Storage.ALLOCATE: out of memory\n", stderr);
        exit(1);
    }
    memcpy(a, &p, sizeof p);
}

void Storage_DEALLOCATE(void **a, uint32_t size)
{
    void *p;

    (void)size;
    memcpy(&p, a, sizeof p);
    free(p);
    p = NULL;
    memcpy(a, &p, sizeof p);
}
