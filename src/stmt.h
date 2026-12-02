/* stmt: statements */
#ifndef ARINM2C_STMT_H
#define ARINM2C_STMT_H

#include "typedecl.h"

extern int proc_fin;   /* the procedure that is read has a FINALLY part */
void stmts(void);
/* [BEGIN statements] [FINALLY statements]: the C text of both; NULL for a
   part that is not there */
char *body_parts(char **fin);

#endif
