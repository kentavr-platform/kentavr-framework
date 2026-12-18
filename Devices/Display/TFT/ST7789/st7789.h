/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: st7789.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_ST7789_H
#define KENTAVR_ST7789_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../tft.h"
#include "../../Graphics/graphics.h"
//------------------------------------------------------------------------------------------------
/** ST7789 initialization and mapping from visible pixels to controller RAM. */
struct ST7789_panel : DISPLAY :: Tft_profile <240, 240, 240, 320, false, true>
{
    static constexpr uint32_t expected_id = 0x858552;

    static constexpr uint8_t mad0 = 0, mad90 = 0x60, mad180 = 0xc0, mad270 = 0xa0;
    static constexpr uint16_t y0 = 0, x90 = 0, y180 = 80, x270 = 80;

    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        0xb2, 5, 0, 0x0c, 0x0c, 0x00, 0x33, 0x33,
        0xb7, 1, 0, 0x35,
        0xbb, 1, 0, 0x19,
        0xc0, 1, 0, 0x2c,
        0xc2, 2, 0, 0x01, 0xff,
        0xc3, 1, 0, 0x12,
        0xc4, 1, 0, 0x20,
        0xc6, 1, 0, 0x0f,
        0xd0, 2, 0, 0xa4, 0xa1,
        0x13, 0, 0,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
using ST7789_240x240 = ST7789_panel;
struct ST7789_172x320 : ST7789_panel
{
    static constexpr uint16_t width = 172, height = 320, x0 = 34, y0 = 0, x90 = 0, y90 = 34,
                              x180 = 34, y180 = 0, x270 = 0, y270 = 34;
};
//------------------------------------------------------------------------------------------------
struct ST7789_135x240 : ST7789_panel
{
    static constexpr uint16_t width = 135, x0 = 52, y0 = 40, x90 = 40, y90 = 53, x180 = 53,
                              y180 = 40, x270 = 40, y270 = 52;
};
//------------------------------------------------------------------------------------------------
template <>
struct DISPLAY :: Default_panel <172, 320, ST7789_panel>
{
    using type = ST7789_172x320;
};
//------------------------------------------------------------------------------------------------
template <>
struct DISPLAY :: Default_panel <135, 240, ST7789_panel>
{
    using type = ST7789_135x240;
};
//------------------------------------------------------------------------------------------------
/** ST7789 on four-wire SPI. Visible W x H at 0 degrees (240x240, 172x320, 135x240 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          class Panel = void>
using Display_ST7789 = Graphics <DISPLAY :: Tft <
    Display_SPI <Bus, CS, DC, Reset>,
    DISPLAY :: Sized_panel <W, H, Panel, ST7789_panel>>>;
//------------------------------------------------------------------------------------------------
#endif
