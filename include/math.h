#ifndef _MATH_H
#define _MATH_H

#if !defined(__GNUC__)
# define HUGE_VAL (1e308 * 1e308)
#else
# define HUGE_VAL __builtin_huge_val()
#endif /* !__GNUC__ */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

double fabs(double x);
double sqrt(double x);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* !_MATH_H */
