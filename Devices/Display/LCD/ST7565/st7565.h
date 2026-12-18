/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: st7565.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_ST7565_H
#define KENTAVR_ST7565_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../lcd.h"
//------------------------------------------------------------------------------------------------
/** ST7565_DOGM128 initialization. Each record starts with count and delay in milliseconds. */
struct ST7565_DOGM128 : display :: Lcd_profile
{
    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        1, 5,  0xe2,
        1, 0,  0xae,
        1, 0,  0x40,
        1, 0,  0xa1,
        1, 0,  0xc0,
        1, 0,  0xa6,
        1, 0,  0xa2,
        1, 50, 0x2f,
        2, 0,  0xf8, 0x00,
        1, 0,  0x27,
        2, 0,  0x81, 0x18,
        1, 0,  0xa4,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
/** ST7565 on four-wire SPI. Visible W x H at 0 degrees (128x64 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          MonoMode Mode = MonoMode :: Frame, class Panel = void>
using Display_ST7565 = typename display :: Mono_type <
    Display_SPI <Bus, CS, DC, Reset>,
    display :: Sized_panel <W, H, Panel, ST7565_DOGM128>, Mode> :: type;
//------------------------------------------------------------------------------------------------
#endif
