/* Temporary allocation mapping. Audit lifetime/zeroing semantics before use. */
#ifndef RTL8821CE_LINUX_VMALLOC_H
#define RTL8821CE_LINUX_VMALLOC_H
#include <stddef.h>
#include <IOKit/IOLib.h>
static inline void *vmalloc(unsigned long size) { return IOMalloc((vm_size_t)size); }
static inline void *vzalloc(unsigned long size) { return IOMallocZero((vm_size_t)size); }
static inline void vfree(const void *p) { if (p) IOFree((void *)p, 0); }
#endif
