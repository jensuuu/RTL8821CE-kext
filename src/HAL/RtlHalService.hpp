/*
 * RTL8821CE HAL interface scaffold.
 * Implement register access against IOPCIDevice/IOMemoryMap and validate BAR
 * bounds before this service is used. This interface alone does not access HW.
 */
#ifndef RTL8821CE_RTL_HAL_SERVICE_HPP
#define RTL8821CE_RTL_HAL_SERVICE_HPP
#include <stdint.h>
class RtlHalService {
public:
    virtual ~RtlHalService() {}
    virtual uint8_t read8(uint32_t address) = 0;
    virtual uint16_t read16(uint32_t address) = 0;
    virtual uint32_t read32(uint32_t address) = 0;
    virtual void write8(uint32_t address, uint8_t value) = 0;
    virtual void write16(uint32_t address, uint16_t value) = 0;
    virtual void write32(uint32_t address, uint32_t value) = 0;
};
#endif
