/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: ssd1315.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_SSD1315_H
#define KENTAVR_SSD1315_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../../Transport/display-i2c.h"
#include "../oled.h"
//------------------------------------------------------------------------------------------------
/** SSD1315_panel initialization. Each record starts with count and delay in milliseconds. */
struct SSD1315_panel : DISPLAY :: Oled_profile <128, 64>
{
    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        1, 0, 0xae,
        2, 0, 0xd5, 0x80,
        2, 0, 0xa8, 0x3f,
        2, 0, 0xd3, 0x00,
        1, 0, 0x40,
        2, 0, 0x8d, 0x14,
        2, 0, 0x20, 0x02,
        1, 0, 0xa1,
        1, 0, 0xc8,
        2, 0, 0xda, 0x12,
        2, 0, 0x81, 0x7f,
        2, 0, 0xd9, 0xf1,
        2, 0, 0xdb, 0x40,
        1, 0, 0xa4,
        1, 0, 0xa6,
        1, 0, 0x2e,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
/** SSD1315 on four-wire SPI. Visible W x H at 0 degrees (128x64 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          MonoMode Mode = MonoMode :: Frame, class Panel = void>
using Display_SSD1315_SPI = typename DISPLAY :: Mono_type <
    Display_SPI <Bus, CS, DC, Reset>,
    DISPLAY :: Sized_panel <W, H, Panel, SSD1315_panel>, Mode> :: type;
//------------------------------------------------------------------------------------------------
/** SSD1315 on I2C. Visible W x H at 0 degrees (128x64 built in).
 * Pass the seven-bit slave address to the constructor.
 */
template <uint16_t W, uint16_t H, class Bus, class Reset = NC, MonoMode Mode = MonoMode :: Frame,
          class Panel = void, uint8_t Packet = DISPLAY :: default_packet>
using Display_SSD1315_I2C = typename DISPLAY :: Mono_type <
    Display_I2C <Bus, Reset, Packet>,
    DISPLAY :: Sized_panel <W, H, Panel, SSD1315_panel>, Mode> :: type;
//------------------------------------------------------------------------------------------------
#endif
