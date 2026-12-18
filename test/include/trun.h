#pragma once

typedef struct {
    double x;
    double e[4]; /* 0: RN, 1: RU, 2: RD, 3: RZ */
} test_t;

typedef __UINT64_TYPE__ u64;

#define LOG(verbose, fmt, ...)                                                                     \
    do {                                                                                           \
        if (verbose)                                                                               \
            fprintf(verbose, fmt __VA_OPT__(, ) __VA_ARGS__);                                      \
    } while (0)

static inline bool eq(double a, double b)
{
    u64 ba, bb;
    return __builtin_memcpy(&ba, &a, sizeof(ba)), __builtin_memcpy(&bb, &b, sizeof(bb)),
           ba == bb || ((ba & 0x7FFFFFFFFFFFFFFFULL) > 0x7FF0000000000000ULL &&
                        (bb & 0x7FFFFFFFFFFFFFFFULL) > 0x7FF0000000000000ULL);
}
