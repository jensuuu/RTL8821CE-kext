/* SPDX-License-Identifier: GPL-2.0 OR BSD-3-Clause
 * Linux firmware-loader interface declarations. A macOS implementation
 * backed by the kext bundle's Resources directory is still required.
 */
#ifndef RTL8821CE_LINUX_FIRMWARE_H
#define RTL8821CE_LINUX_FIRMWARE_H
#include <stddef.h>
struct device;
struct firmware {
    size_t size;
    const unsigned char *data;
};
typedef void (*firmware_cb_t)(const struct firmware *firmware, void *context);
int request_firmware_nowait(void *module, int uevent, const char *name,
                            struct device *device, int gfp, void *context,
                            firmware_cb_t cont);
void release_firmware(const struct firmware *firmware);
#endif
