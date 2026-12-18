/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: ssd1306.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_SSD1306_H
#define KENTAVR_SSD1306_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../../Transport/display-i2c.h"
#include "../oled.h"
//------------------------------------------------------------------------------------------------
/** SSD1306_128x64 initialization. Each record starts with count and delay in milliseconds. */
struct SSD1306_128x64 : display :: Oled_profile <128, 64>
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
/** SSD1306_128x32 initialization. Each record starts with count and delay in milliseconds. */
struct SSD1306_128x32 : display :: Oled_profile <128, 32>
{
    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        1, 0, 0xae,
        2, 0, 0xd5, 0x80,
        2, 0, 0xa8, 0x1f,
        2, 0, 0xd3, 0x00,
        1, 0, 0x40,
        2, 0, 0x8d, 0x14,
        2, 0, 0x20, 0x02,
        1, 0, 0xa1,
        1, 0, 0xc8,
        2, 0, 0xda, 0x02,
        2, 0, 0x81, 0x8f,
        2, 0, 0xd9, 0xf1,
        2, 0, 0xdb, 0x40,
        1, 0, 0xa4,
        1, 0, 0xa6,
        1, 0, 0x2e,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
/** SSD1306_external initialization. Each record starts with count and delay in milliseconds. */
struct SSD1306_external : display :: Oled_profile <128, 64>
{
    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        1, 0, 0xae,
        2, 0, 0xd5, 0x80,
        2, 0, 0xa8, 0x3f,
        2, 0, 0xd3, 0x00,
        1, 0, 0x40,
        2, 0, 0x8d, 0x10,
        2, 0, 0x20, 0x02,
        1, 0, 0xa1,
        1, 0, 0xc8,
        2, 0, 0xda, 0x12,
        2, 0, 0x81, 0x9f,
        2, 0, 0xd9, 0x22,
        2, 0, 0xdb, 0x40,
        1, 0, 0xa4,
        1, 0, 0xa6,
        1, 0, 0x2e,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
template <>
struct display :: Default_panel <128, 32, SSD1306_128x64>
{
    using type = SSD1306_128x32;
};
//------------------------------------------------------------------------------------------------
/** SSD1306 on four-wire SPI. Visible W x H at 0 degrees (128x64, 128x32 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          MonoMode Mode = MonoMode :: Frame, class Panel = void>
using Display_SSD1306_SPI = typename display :: Mono_type <
    Display_SPI <Bus, CS, DC, Reset>,
    display :: Sized_panel <W, H, Panel, SSD1306_128x64>, Mode> :: type;
//------------------------------------------------------------------------------------------------
/** SSD1306 on I2C. Visible W x H at 0 degrees (128x64, 128x32 built in).
 * Pass the seven-bit slave address to the constructor.
 */
template <uint16_t W, uint16_t H, class Bus, class Reset = NC, MonoMode Mode = MonoMode :: Frame,
          class Panel = void, uint8_t Packet = display :: default_packet>
using Display_SSD1306_I2C = typename display :: Mono_type <
    Display_I2C <Bus, Reset, Packet>,
    display :: Sized_panel <W, H, Panel, SSD1306_128x64>, Mode> :: type;
//------------------------------------------------------------------------------------------------
#endif
