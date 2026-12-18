/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: st7789v.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_ST7789V_H
#define KENTAVR_ST7789V_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../tft.h"
#include "../../Graphics/graphics.h"
//------------------------------------------------------------------------------------------------
/** ST7789V initialization and mapping from visible pixels to controller RAM. */
struct ST7789V_panel : display :: Tft_profile <240, 320, 240, 320, false, true>
{
    static constexpr uint32_t expected_id = 0x858552;

    static constexpr uint8_t mad0 = 0, mad90 = 0x60, mad180 = 0xc0, mad270 = 0xa0;

    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        0xb2, 5, 0, 0x0c, 0x0c, 0x00, 0x33, 0x33,
        0xb7, 1, 0, 0x35,
        0xbb, 1, 0, 0x1f,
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
/** ST7789V on four-wire SPI. Visible W x H at 0 degrees (240x320 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          class Panel = void>
using Display_ST7789V = Graphics <display :: Tft <
    Display_SPI <Bus, CS, DC, Reset>,
    display :: Sized_panel <W, H, Panel, ST7789V_panel>>>;
//------------------------------------------------------------------------------------------------
#endif
