/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: st7796.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_ST7796_H
#define KENTAVR_ST7796_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../tft.h"
#include "../../Graphics/graphics.h"
//------------------------------------------------------------------------------------------------
/** ST7796S with the visible area starting at the first source and gate outputs. */
template <uint16_t W, uint16_t H>
struct ST7796_panel : display :: Tft_profile <W, H, 320, 480, true, true>
{
    static constexpr bool id4 = true;
    static constexpr uint32_t expected_id = 0x7796;

    static constexpr bool valid_width  = W >= 1 && W <= 320;
    static constexpr bool valid_height = H >= 1 && H <= 480;

    static_assert(valid_width, "ST7796 width W must be 1..320 pixels at 0 degrees");
    static_assert(valid_height, "ST7796 height H must be 1..480 pixels at 0 degrees");

    static constexpr uint16_t initial_rotation = 90;

    // MADCTL mirrors the full GRAM on MX/MY, even when fewer rows are scanned.
    static constexpr uint16_t x0 = 320 - W, y0 = 0, x90 = 0, y90 = 0,
                              x180 = 0, y180 = 480 - H, x270 = 480 - H, y270 = 320 - W;

    // DFC (B6h), NL[5:0]. Each group drives eight rows (ST7796S v1.0, p. 221).
    static constexpr uint8_t nl = (H - 1) / 8;

    // LCDWiki IPS settings with scan length from H. Each record holds command, count, delay (ms), data.
    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        0xf0, 1, 0,   0xc3,
        0xf0, 1, 0,   0x96,
        0xb4, 1, 0,   2,
        0xb6, 3, 0,   0x80, 0x02, nl,
        0xb7, 1, 0,   0xc6,
        0xc0, 2, 0,   0xc0, 0,
        0xc1, 1, 0,   0x13,
        0xc2, 1, 0,   0xa7,
        0xc5, 1, 0,   0x21,
        0xe8, 8, 0,   0x40, 0x8a, 0x1b, 0x1b, 0x23, 0x0a, 0xac, 0x33,
        0xe0, 14, 0,  0xd2, 5, 8, 6, 5, 2, 0x2a, 0x44, 0x46, 0x39, 0x15, 0x15, 0x2d, 0x32,
        0xe1, 14, 0,  0x96, 8, 12, 9, 9, 0x25, 0x2e, 0x43, 0x42, 0x35, 0x11, 0x11, 0x28, 0x2e,
        0xf0, 1, 0,   0x3c,
        0xf0, 1, 120, 0x69
    };

    // clang-format on
};
//------------------------------------------------------------------------------------------------
template <uint16_t W, uint16_t H>
__inline constexpr bool display :: panel_size_valid <ST7796_panel <W, H>> =
    ST7796_panel <W, H> :: valid_width && ST7796_panel <W, H> :: valid_height;
//------------------------------------------------------------------------------------------------
/** ST7796 on four-wire SPI. W = 1..320 and H = 1..480 at 0 degrees. Starts at 90 degrees. */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          class Panel = ST7796_panel <W, H>>
using Display_ST7796 = Graphics <display :: Tft <
    Display_SPI <Bus, CS, DC, Reset>, display :: Sized_panel <W, H, Panel>>>;
//------------------------------------------------------------------------------------------------
#endif
