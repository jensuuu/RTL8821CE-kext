/* SPDX-License-Identifier: GPL-2.0 OR BSD-3-Clause
 * Small Darwin kernel diagnostic compatibility layer.
 * This does not emulate Linux panic/lock debugging semantics exactly.
 */
#ifndef RTL8821CE_LINUX_BUG_H
#define RTL8821CE_LINUX_BUG_H

#include <IOKit/IOLib.h>

#define BUG() do { \
    panic("RTL8821CE: BUG at %s:%d", __FILE__, __LINE__); \
} while (0)

#define BUG_ON(condition) do { \
    if (condition) \
        BUG(); \
} while (0)

#define WARN(condition, fmt, ...) \
    ({ \
        bool __rtl_warn = !!(condition); \
        if (__rtl_warn) \
            IOLog("RTL8821CE warning: " fmt, ##__VA_ARGS__); \
        __rtl_warn; \
    })

#define WARN_ON(condition) WARN((condition), "condition %s at %s:%d\n", \
                                #condition, __FILE__, __LINE__)
#define WARN_ON_ONCE(condition) WARN_ON(condition)
#define WARN_ONCE(condition, fmt, ...) WARN((condition), fmt, ##__VA_ARGS__)

#endif /* RTL8821CE_LINUX_BUG_H */
