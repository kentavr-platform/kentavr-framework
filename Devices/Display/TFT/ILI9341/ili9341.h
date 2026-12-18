/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: ili9341.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_ILI9341_H
#define KENTAVR_ILI9341_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../tft.h"
#include "../../Graphics/graphics.h"
//------------------------------------------------------------------------------------------------
/** ILI9341 initialization and mapping from visible pixels to controller RAM. */
struct ILI9341_panel : DISPLAY :: Tft_profile <240, 320>
{
    static constexpr bool id4 = true, indexed_id4 = true;
    static constexpr uint32_t expected_id = 0x9341;

    // Program the power sequence and driver timing before SLPOUT starts the booster.
    static constexpr bool wake_first = false;

    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        0xcf, 3, 0, 0x00, 0xc1, 0x30,             // Power control B
        0xed, 4, 0, 0x64, 0x03, 0x12, 0x81,       // Power-on sequence
        0xe8, 3, 0, 0x85, 0x00, 0x78,             // Driver timing A
        0xcb, 5, 0, 0x39, 0x2c, 0x00, 0x34, 0x02, // Power control A
        0xf7, 1, 0, 0x20,                         // Pump ratio
        0xea, 2, 0, 0x00, 0x00,                   // Driver timing B
        0xc0, 1, 0, 0x23,
        0xc1, 1, 0, 0x10,
        0xc5, 2, 0, 0x3e, 0x28,
        0xc7, 1, 0, 0x86,
        0xb1, 2, 0, 0x00, 0x18,
        0xb6, 4, 0, 0x08, 0x82, 0x27, 0x00,
        0x26, 1, 0, 0x01,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
/** ILI9341 on four-wire SPI. Visible W x H at 0 degrees (240x320 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          class Panel = void>
using Display_ILI9341 = Graphics <DISPLAY :: Tft <
    Display_SPI <Bus, CS, DC, Reset>,
    DISPLAY :: Sized_panel <W, H, Panel, ILI9341_panel>>>;
//------------------------------------------------------------------------------------------------
#endif
