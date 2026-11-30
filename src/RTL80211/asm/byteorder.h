#ifndef RTL8821CE_ASM_BYTEORDER_H
#define RTL8821CE_ASM_BYTEORDER_H
#include <stdint.h>
#include <libkern/OSByteOrder.h>
#ifndef __LITTLE_ENDIAN
#define __LITTLE_ENDIAN 1234
#endif
#ifndef __BIG_ENDIAN
#define __BIG_ENDIAN 4321
#endif
#define __BYTE_ORDER __LITTLE_ENDIAN
#define cpu_to_le16(x) ((uint16_t)(x))
#define cpu_to_le32(x) ((uint32_t)(x))
#define cpu_to_le64(x) ((uint64_t)(x))
#define le16_to_cpu(x) ((uint16_t)(x))
#define le32_to_cpu(x) ((uint32_t)(x))
#define le64_to_cpu(x) ((uint64_t)(x))
#define cpu_to_be16(x) OSSwapHostToBigInt16((uint16_t)(x))
#define cpu_to_be32(x) OSSwapHostToBigInt32((uint32_t)(x))
#define cpu_to_be64(x) OSSwapHostToBigInt64((uint64_t)(x))
#define be16_to_cpu(x) OSSwapBigToHostInt16((uint16_t)(x))
#define be32_to_cpu(x) OSSwapBigToHostInt32((uint32_t)(x))
#define be64_to_cpu(x) OSSwapBigToHostInt64((uint64_t)(x))
#endif
