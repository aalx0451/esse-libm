#include <math.h>
#include <string.h>

double fabs(double x)
{
    __UINT64_TYPE__ bits;
    memcpy(&bits, &x, sizeof(double));

    bits &= 0x7FFFFFFFFFFFFFFFULL;
    memcpy(&x, &bits, sizeof(double));

    return x;
}
