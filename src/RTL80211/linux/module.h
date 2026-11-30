/* SPDX-License-Identifier: GPL-2.0 OR BSD-3-Clause
 * Linux module metadata macros. Driver registration is supplied by IOKit,
 * not by Linux module_init/module_pci_driver.
 */
#ifndef RTL8821CE_LINUX_MODULE_H
#define RTL8821CE_LINUX_MODULE_H
#define MODULE_AUTHOR(x)
#define MODULE_DESCRIPTION(x)
#define MODULE_LICENSE(x)
#define MODULE_VERSION(x)
#define MODULE_DEVICE_TABLE(type, name)
#define MODULE_PARM_DESC(name, desc)
#define module_param_named(name, value, type, perm)
#define EXPORT_SYMBOL(symbol)
#define THIS_MODULE ((void *)0)
#define module_pci_driver(driver)
#endif
