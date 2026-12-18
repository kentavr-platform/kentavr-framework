/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: display-spi.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_DISPLAY_SPI_H
#define KENTAVR_DISPLAY_SPI_H
//------------------------------------------------------------------------------------------------
#include "../display-types.h"
//------------------------------------------------------------------------------------------------
namespace DISPLAY
{
template <class Bus>
__inline constexpr bool needs_irq = false;
//------------------------------------------------------------------------------------------------
template <uint8_t N, uint16_t Size>
__inline constexpr bool needs_irq <USART_SPI <N, Size>> = true;
} // namespace DISPLAY
//------------------------------------------------------------------------------------------------
/** Four-wire SPI. Application owns bus configuration and arbitration. */
template <class Bus, class CS, class DC, class Reset = NC>
class Display_SPI
{
    static_assert(!DISPLAY :: same <DC, NC>,
                  "Four-wire SPI requires a D/C GPIO pin. DC cannot be NC");
public:
    static constexpr bool i2c = false;

    ResultCode check() const;
    ResultCode init();
    ResultCode begin();
    void end() { GPIO <CS> :: write_high(); }
    ResultCode commands(const uint8_t *p, uint8_t n);
    ResultCode data(const uint8_t *p, uint16_t n);
    ResultCode data(Flash_resource src, uint32_t n);
    /** Keep CS low through command and response on a separate SDO line. */
    ResultCode read(uint8_t cmd, uint8_t *p, uint8_t n, bool data_mode = true);
    /** Read a single byte on bidirectional SDA with the SPI peripheral disabled. */
    ResultCode read_sda(uint8_t cmd, uint8_t &value);
};
//------------------------------------------------------------------------------------------------
#include "display-spi.tpp"
//------------------------------------------------------------------------------------------------
#endif
