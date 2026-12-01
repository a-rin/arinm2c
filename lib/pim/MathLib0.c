/* MathLib0 of PIM: see MathLib0.def */
#define M2_IMPLEMENTS_MathLib0
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "MathLib0.h"

double MathLib0_sqrt(double x) { return sqrt(x); }
double MathLib0_exp(double x) { return exp(x); }
double MathLib0_ln(double x) { return log(x); }
double MathLib0_sin(double x) { return sin(x); }
double MathLib0_cos(double x) { return cos(x); }
double MathLib0_arctan(double x) { return atan(x); }
double MathLib0_real(int32_t x) { return x; }

int32_t MathLib0_entier(double x)
{
    double f = floor(x);

    if (!(f >= INT32_MIN && f <= INT32_MAX)) {      /* also a NaN */
        fprintf(stderr, "MathLib0.entier: %g does not fit an INTEGER\n", x);
        exit(1);
    }
    return (int32_t)f;
}
