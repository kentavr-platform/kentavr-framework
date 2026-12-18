/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: ssd1309.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_SSD1309_H
#define KENTAVR_SSD1309_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../../Transport/display-i2c.h"
#include "../oled.h"
//------------------------------------------------------------------------------------------------
/** SSD1309_panel initialization. Each record starts with count and delay in milliseconds. */
struct SSD1309_panel : DISPLAY :: Oled_profile <128, 64>
{
    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        2, 0, 0xfd, 0x12,
        1, 0, 0xae,
        2, 0, 0xd5, 0xa0,
        2, 0, 0xa8, 0x3f,
        2, 0, 0xd3, 0x00,
        1, 0, 0x40,
        2, 0, 0x20, 0x02,
        1, 0, 0xa1,
        1, 0, 0xc8,
        2, 0, 0xda, 0x12,
        2, 0, 0x81, 0x7f,
        2, 0, 0xd9, 0x22,
        2, 0, 0xdb, 0x34,
        1, 0, 0xa4,
        1, 0, 0xa6,
        1, 0, 0x2e,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
/** SSD1309 on four-wire SPI. Visible W x H at 0 degrees (128x64 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          MonoMode Mode = MonoMode :: Frame, class Panel = void>
using Display_SSD1309_SPI = typename DISPLAY :: Mono_type <
    Display_SPI <Bus, CS, DC, Reset>,
    DISPLAY :: Sized_panel <W, H, Panel, SSD1309_panel>, Mode> :: type;
//------------------------------------------------------------------------------------------------
/** SSD1309 on I2C. Visible W x H at 0 degrees (128x64 built in).
 * Pass the seven-bit slave address to the constructor.
 */
template <uint16_t W, uint16_t H, class Bus, class Reset = NC, MonoMode Mode = MonoMode :: Frame,
          class Panel = void, uint8_t Packet = DISPLAY :: default_packet>
using Display_SSD1309_I2C = typename DISPLAY :: Mono_type <
    Display_I2C <Bus, Reset, Packet>,
    DISPLAY :: Sized_panel <W, H, Panel, SSD1309_panel>, Mode> :: type;
//------------------------------------------------------------------------------------------------
#endif
