/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: st7735s.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_ST7735S_H
#define KENTAVR_ST7735S_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../tft.h"
#include "../../Graphics/graphics.h"
//------------------------------------------------------------------------------------------------
/** ST7735S initialization and mapping from visible pixels to controller RAM. */
struct ST7735S_panel : DISPLAY :: Tft_profile <128, 160, 132, 162, true, false, 5>
{
    static constexpr bool shared_sda = true;
    // ID1 is 7Ch and ID2 bit 7 is set. The remaining bits are programmable.
    static constexpr uint32_t id_mask = 0xff8000;
    static constexpr uint32_t expected_id = 0x7c8000;

    static constexpr uint8_t mad0 = 0xc8, mad90 = 0xa8, mad180 = 0x08, mad270 = 0x68;

    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        0xb1, 3, 0, 0x01, 0x2c, 0x2d,
        0xb2, 3, 0, 0x01, 0x2c, 0x2d,
        0xb3, 6, 0, 0x01, 0x2c, 0x2d, 0x01, 0x2c, 0x2d,
        0xb4, 1, 0, 0x07,
        0xc0, 3, 0, 0xa2, 0x02, 0x84,
        0xc1, 1, 0, 0xc5,
        0xc2, 2, 0, 0x0a, 0x00,
        0xc3, 2, 0, 0x8a, 0x2a,
        0xc4, 2, 0, 0x8a, 0xee,
        0xc5, 1, 0, 0x0e,
        0x13, 0, 0,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
using ST7735S_128x160 = ST7735S_panel;
struct ST7735S_128x128 : ST7735S_panel
{
    static constexpr uint16_t height = 128, y0 = 3, x90 = 3, y180 = 1, x270 = 1;
};
//------------------------------------------------------------------------------------------------
struct ST7735S_80x160 : ST7735S_panel
{
    static constexpr uint16_t width = 80, x0 = 26, y90 = 26, x180 = 26, y270 = 26;
    static constexpr bool inverted = true;
};
//------------------------------------------------------------------------------------------------
template <>
struct DISPLAY :: Default_panel <128, 128, ST7735S_panel>
{
    using type = ST7735S_128x128;
};
//------------------------------------------------------------------------------------------------
template <>
struct DISPLAY :: Default_panel <80, 160, ST7735S_panel>
{
    using type = ST7735S_80x160;
};
//------------------------------------------------------------------------------------------------
/** ST7735S on four-wire SPI. Visible W x H at 0 degrees (128x160, 128x128, 80x160 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          class Panel = void>
using Display_ST7735S = Graphics <DISPLAY :: Tft <
    Display_SPI <Bus, CS, DC, Reset>,
    DISPLAY :: Sized_panel <W, H, Panel, ST7735S_panel>>>;
//------------------------------------------------------------------------------------------------
#endif
