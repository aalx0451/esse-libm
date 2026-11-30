#include <math.h>
#include <string.h>

typedef __UINT64_TYPE__ u64;

double fabs(double x)
{
    u64 bits;
    memcpy(&bits, &x, sizeof(double));

    bits &= 0x7FFFFFFFFFFFFFFFULL;
    memcpy(&x, &bits, sizeof(double));

    return x;
}
