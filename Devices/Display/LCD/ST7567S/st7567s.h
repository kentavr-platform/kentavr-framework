/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: st7567s.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_ST7567S_H
#define KENTAVR_ST7567S_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../../Transport/display-i2c.h"
#include "../lcd.h"
//------------------------------------------------------------------------------------------------
/** ST7567S_panel initialization. Each record starts with count and delay in milliseconds. */
struct ST7567S_panel : display :: Lcd_profile
{
    static constexpr bool i2c = true;
    static constexpr display :: Mono_id id_source = display :: Mono_id :: spi_pins;

    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        1, 5,  0xe2,
        1, 0,  0xae,
        1, 0,  0x40,
        1, 0,  0xa2,
        1, 0,  0xa0,
        1, 0,  0xc0,
        1, 0,  0x24,
        2, 0,  0x81, 0x20,
        1, 50, 0x2c,
        1, 50, 0x2e,
        1, 50, 0x2f,
        1, 0,  0xa4,
        1, 0,  0xa6,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
/** ST7567S on four-wire SPI. Visible W x H at 0 degrees (128x64 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          MonoMode Mode = MonoMode :: Frame, class Panel = void>
using Display_ST7567S_SPI = typename display :: Mono_type <
    Display_SPI <Bus, CS, DC, Reset>,
    display :: Sized_panel <W, H, Panel, ST7567S_panel>, Mode> :: type;
//------------------------------------------------------------------------------------------------
/** ST7567S on I2C. Visible W x H at 0 degrees (128x64 built in).
 * Pass the seven-bit slave address to the constructor.
 */
template <uint16_t W, uint16_t H, class Bus, class Reset = NC, MonoMode Mode = MonoMode :: Frame,
          class Panel = void, uint8_t Packet = display :: default_packet>
using Display_ST7567S_I2C = typename display :: Mono_type <
    Display_I2C <Bus, Reset, Packet>,
    display :: Sized_panel <W, H, Panel, ST7567S_panel>, Mode> :: type;
//------------------------------------------------------------------------------------------------
#endif
