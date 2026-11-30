/* SPDX-License-Identifier: GPL-2.0 OR BSD-3-Clause */
#ifndef RTL8821CE_LINUX_BCD_H
#define RTL8821CE_LINUX_BCD_H
#define bcd2bin(value) ((((value) & 0x0f) + (((value) >> 4) & 0x0f) * 10))
#endif
