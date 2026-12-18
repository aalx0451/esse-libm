#include <errno.h>
#include <math.h>
#include <stdcountof.h>
#include <stdio.h>
#include <trun.h>

#include "sqrt.h"

int math_double_sqrt(FILE *verbose, int rnd)
{
    int failed = 0;

    for (size_t i = {}; i < countof(tests); i++) {
        auto got = sqrt(tests[i].x);
        auto exp = tests[i].e[rnd];
        if (!eq(got, exp))
            failed++;
        LOG(verbose, "sqrt(%a) (=%a) == %a\n", tests[i].x, got, exp);
    }

    errno = 0;
    auto neg = sqrt(-1.0);
    if (!eq(neg, __builtin_nan("")) || errno != EDOM)
        failed++;
    LOG(verbose, "sqrt(%a) (=%a) == %a (errno=%d)\n", -1.0, neg, __builtin_nan(""), errno);

    return failed;
}
