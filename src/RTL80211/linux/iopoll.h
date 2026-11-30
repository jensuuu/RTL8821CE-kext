/* SPDX-License-Identifier: GPL-2.0 OR BSD-3-Clause
 * Small read_poll_timeout_atomic equivalent for the Realtek power-sequence
 * polling call sites. delay_us is intentionally not slept in atomic context.
 */
#ifndef RTL8821CE_LINUX_IOPOLL_H
#define RTL8821CE_LINUX_IOPOLL_H
/* Darwin's ETIMEDOUT value. Avoid pulling a userspace errno.h into a
 * freestanding kernel build (-nostdlibinc).
 */
#ifndef ETIMEDOUT
#define ETIMEDOUT 60
#endif
#define read_poll_timeout_atomic(op, val, cond, delay_us, timeout_us, \
                                 sleep_before_read, args...)             \
({                                                                       \
    int __ret = -ETIMEDOUT;                                              \
    unsigned int __elapsed = 0;                                          \
    (void)(sleep_before_read);                                           \
    for (;;) {                                                           \
        (val) = op(args);                                                \
        if (cond) { __ret = 0; break; }                                  \
        if (__elapsed >= (unsigned int)(timeout_us)) break;              \
        __elapsed += (unsigned int)(delay_us);                           \
    }                                                                    \
    __ret;                                                               \
})
#endif
