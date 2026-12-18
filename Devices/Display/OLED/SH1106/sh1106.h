/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: sh1106.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_SH1106_H
#define KENTAVR_SH1106_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../../Transport/display-i2c.h"
#include "../oled.h"
//------------------------------------------------------------------------------------------------
/** SH1106_panel initialization. Each record starts with count and delay in milliseconds. */
struct SH1106_panel : DISPLAY :: Oled_profile <128, 64, 132, 2>
{
    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        1, 0, 0xae,
        2, 0, 0xd5, 0x80,
        2, 0, 0xa8, 0x3f,
        2, 0, 0xd3, 0x00,
        1, 0, 0x40,
        2, 0, 0xad, 0x8b,
        1, 0, 0xa1,
        1, 0, 0xc8,
        2, 0, 0xda, 0x12,
        2, 0, 0x81, 0x80,
        2, 0, 0xd9, 0x22,
        2, 0, 0xdb, 0x35,
        1, 0, 0xa4,
        1, 0, 0xa6,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
/** SH1106 on four-wire SPI. Visible W x H at 0 degrees (128x64 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          MonoMode Mode = MonoMode :: Frame, class Panel = void>
using Display_SH1106_SPI = typename DISPLAY :: Mono_type <
    Display_SPI <Bus, CS, DC, Reset>,
    DISPLAY :: Sized_panel <W, H, Panel, SH1106_panel>, Mode> :: type;
//------------------------------------------------------------------------------------------------
/** SH1106 on I2C. Visible W x H at 0 degrees (128x64 built in).
 * Pass the seven-bit slave address to the constructor.
 */
template <uint16_t W, uint16_t H, class Bus, class Reset = NC, MonoMode Mode = MonoMode :: Frame,
          class Panel = void, uint8_t Packet = DISPLAY :: default_packet>
using Display_SH1106_I2C = typename DISPLAY :: Mono_type <
    Display_I2C <Bus, Reset, Packet>,
    DISPLAY :: Sized_panel <W, H, Panel, SH1106_panel>, Mode> :: type;
//------------------------------------------------------------------------------------------------
#endif
