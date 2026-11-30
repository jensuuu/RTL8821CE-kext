/* Unaligned access helpers for the Darwin kernel build.
 * get_unaligned_le16/le32 and put_unaligned_le32 already live in types.h;
 * this header only adds what types.h lacks, so the two never conflict. */
#ifndef RTL8821CE_LINUX_UNALIGNED_H
#define RTL8821CE_LINUX_UNALIGNED_H
#include "types.h"
#include <stdint.h>
#include <string.h>

static inline uint64_t get_unaligned_le64(const void *p) { uint64_t v; memcpy(&v,p,sizeof(v)); return v; }
static inline void put_unaligned_le16(uint16_t v, void *p) { memcpy(p,&v,sizeof(v)); }
static inline void put_unaligned_le64(uint64_t v, void *p) { memcpy(p,&v,sizeof(v)); }
#endif
