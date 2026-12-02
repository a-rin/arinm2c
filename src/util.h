/* util: messages, C text formatting and the output of the C program */
#ifndef ARINM2C_UTIL_H
#define ARINM2C_UTIL_H

extern const char *srcname;

extern FILE *out;

extern int ind;

extern int errline;
extern int errcol;              /* 0: no column, no source line */
extern char *die_note;          /* a hint that die writes after the message */
/* where the definition modules that are being read were imported */
extern const char *imp_file[16];
extern int imp_line[16];
extern int nimport;

extern int quiet;

void die(const char *f, ...) __attribute__((noreturn));

char *fmt(const char *f, ...);

/* a list of n elements of the given size (NULL: no elements yet), with room for
   one more; the memory is never freed */
void *grow(void *list, int n, size_t size);

void emit(const char *f, ...);
void emit_raw(const char *text);   /* text that ends with a newline */

/* the line of the Modula-2 source that the following C text comes from
   (0: no more #line directives) */
extern int srcline;
char *linedir(int line);
/* text was written without emit: the next line needs its #line again */
void line_reset(void);

char *cstr(const char *s);

char *cchar(unsigned char c);

/* the C text of the types declared in procedures (it goes before the C
   functions: C has no local functions) */
extern char *types_text;
extern int hoist_types;
void emit_t(const char *f, ...);

/* write the text of the following emit calls to a string instead of the file */
FILE *cap_begin(void);
char *cap_end(FILE *old);

#endif
