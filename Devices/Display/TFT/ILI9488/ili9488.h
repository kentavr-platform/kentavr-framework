/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: ili9488.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_ILI9488_H
#define KENTAVR_ILI9488_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../tft.h"
#include "../../Graphics/graphics.h"
//------------------------------------------------------------------------------------------------
/** ILI9488 initialization and mapping from visible pixels to controller RAM. */
struct ILI9488_panel : DISPLAY :: Tft_profile <320, 480, 320, 480, true, false, 0x66>
{
    static constexpr bool id4 = true;
    static constexpr uint32_t expected_id = 0x9488;

    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        0xc0, 2, 0, 0x17, 0x15,
        0xc1, 1, 0, 0x41,
        0xc5, 3, 0, 0x00, 0x12, 0x80,
        0xb0, 1, 0, 0x00,
        0xb1, 1, 0, 0xa0,
        0xb4, 1, 0, 0x02,
        0xb6, 3, 0, 0x02, 0x02, 0x3b,
        0xb7, 1, 0, 0xc6,
        0xf7, 4, 0, 0xa9, 0x51, 0x2c, 0x82,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
/** ILI9488 on four-wire SPI. Visible W x H at 0 degrees (320x480 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          class Panel = void>
using Display_ILI9488 = Graphics <DISPLAY :: Tft <
    Display_SPI <Bus, CS, DC, Reset>,
    DISPLAY :: Sized_panel <W, H, Panel, ILI9488_panel>>>;
//------------------------------------------------------------------------------------------------
#endif
