/* SPDX-License-Identifier: GPL-2.0 OR BSD-3-Clause
 * Linux devcoredump has no direct IOKit equivalent. This declaration is
 * deliberately not implemented: a real macOS diagnostic transport is needed.
 */
#ifndef RTL8821CE_LINUX_DEVCOREDUMP_H
#define RTL8821CE_LINUX_DEVCOREDUMP_H
#include <stddef.h>
struct device;
void dev_coredumpv(struct device *dev, void *data, size_t datalen, int gfp);
#endif
