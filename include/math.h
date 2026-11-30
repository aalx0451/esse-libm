#ifndef _MATH_H
#define _MATH_H

#if !defined(__GNUC__)
# define HUGE_VAL (1e308 * 1e308)
#else
# define HUGE_VAL __builtin_huge_val()
#endif /* !__GNUC__ */

#endif /* !_MATH_H */
