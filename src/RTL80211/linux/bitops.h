#ifndef RTL8821CE_LINUX_BITOPS_H
#define RTL8821CE_LINUX_BITOPS_H
#include <stdint.h>
#include <linux/bitfield.h>
#ifndef BIT
#define BIT(n) (1UL << (n))
#endif
#ifndef BITS_PER_LONG
#define BITS_PER_LONG (sizeof(unsigned long) * 8)
#endif
static inline unsigned int __ffs(unsigned long x) { return (unsigned int)__builtin_ctzl(x); }
static inline unsigned int __fls(unsigned long x) { return (unsigned int)(BITS_PER_LONG - 1 - __builtin_clzl(x)); }
#endif
