#include <errno.h>
#include <math.h>
#include <string.h>

#include "sqrt.h"

typedef __UINT64_TYPE__ u64;
typedef unsigned _BitInt(128) u128;

double sqrt(double x)
{
    u64 ix;
    memcpy(&ix, &x, sizeof(ix));

    int eb;
    u64 m;

    if (__builtin_expect(ix - 0x0010000000000000ULL >= 0x7fe0000000000000ULL, 0)) {
        u64 abs_ix = ix & 0x7fffffffffffffffULL;

        if (abs_ix == 0ULL) {
            return x;
        }
        if (abs_ix > 0x7ff0000000000000ULL) {
            volatile double vx = x;
            return vx + vx;
        }
        if (ix >> 63) {
            errno = EDOM;
            volatile double z = 0.0;
            return z / z;
        }
        if (abs_ix == 0x7ff0000000000000ULL) {
            return x;
        }

        int lz = __builtin_clzg(ix);
        m = ix << (lz - 11);
        eb = 63 - lz;
    } else {
        m = (ix & 0x000fffffffffffffULL) | 0x0010000000000000ULL;
        eb = (int)(ix >> 52) + 51;
    }

    /* x = m * 2^(eb - 1126), m in [2^52, 2^53) */
    u64 u = (m >> 36) & 0xffffULL;
    int odd = eb & 1;
    if (odd) {
        m <<= 1;
    }

    u64 c0 = odd ? SQRT_C0_ODD : SQRT_C0_EVEN;
    u64 c1 = odd ? SQRT_C1_ODD : SQRT_C1_EVEN;
    u64 c2 = odd ? SQRT_C2_ODD : SQRT_C2_EVEN;
    u64 r31 = c0 - ((c1 * u) >> 16) + ((c2 * (u * u)) >> 32);
    u64 x31 = m >> 21;

    for (int i = 0; i < 2; i++) {
        u64 r2 = (r31 * r31) >> 31;
        u64 xr2 = (x31 * r2) >> 31;
        r31 = (r31 * ((3ULL << 31) - xr2)) >> 32;
    }

    u64 y0 = (u64)((((u128)m * r31) + (1ULL << 52)) >> 53) - SQRT_Y0_BIAS;
    u64 rem = (m << 8) - y0 * y0;
    u64 q = (y0 << 23) + (u64)((((u128)rem * r31) + SQRT_Q_ROUND) >> 39);

    u128 n = (u128)m << 54;
    u128 q2 = (u128)q * q;
    if (q2 > n) {
        q2 -= ((u128)q << 1) - 1;
        --q;
    } else if (q2 + ((u128)q << 1) + 1 <= n) {
        q2 += ((u128)q << 1) + 1;
        ++q;
    }

    u64 exp_base = (u64)((eb >> 1) + 485);
    u64 lo_bits = (exp_base << 52) + (q >> 1);
    double lo;
    memcpy(&lo, &lo_bits, sizeof(lo));

    if (q2 == n) {
        return lo;
    }

    u64 delta_bits = ((exp_base - 53) << 52) + ((q & 1) ? (3ULL << 51) : 0ULL);
    double delta;
    memcpy(&delta, &delta_bits, sizeof(delta));

    return lo + delta;
}
