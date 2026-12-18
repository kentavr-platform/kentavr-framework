/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: display-i2c.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_DISPLAY_I2C_H
#define KENTAVR_DISPLAY_I2C_H
//------------------------------------------------------------------------------------------------
#include "../display-types.h"
//------------------------------------------------------------------------------------------------
namespace display
{
__inline constexpr uint8_t default_packet = 32;
} // namespace display
//------------------------------------------------------------------------------------------------
/** I2C displays with Co = 0 and D/C at bit 6. Pass the seven-bit slave address. */
template <class Bus, class Reset = NC, uint8_t Packet = display :: default_packet>
class Display_I2C
{
    static_assert(Packet >= 4, "I2C Packet must hold at least 4 bytes including the control byte");
    uint8_t address;

    ResultCode send(uint8_t control, const uint8_t *p, uint16_t n);
public:
    static constexpr bool i2c = true;

    uint8_t slave_address() const { return address; }
    explicit Display_I2C(uint8_t addr) : address(addr) {}
    ResultCode begin() const;
    void end() {}
    ResultCode init();
    ResultCode commands(const uint8_t *p, uint8_t n);
    ResultCode read_status(uint8_t &status);
    ResultCode data(const uint8_t *p, uint16_t n) { return send(0x40, p, n); }
};
//------------------------------------------------------------------------------------------------
#include "display-i2c.tpp"
//------------------------------------------------------------------------------------------------
#endif
