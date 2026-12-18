/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: lcd.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_LCD_H
#define KENTAVR_LCD_H
//------------------------------------------------------------------------------------------------
#include "../Mono/mono.h"
//------------------------------------------------------------------------------------------------
namespace display
{
/** 128x64 ST756x window in 132-column RAM. */
struct Lcd_profile
{
    static constexpr uint8_t width = 128, height = 64, ram_width = 132, offset = 0,
                             max_address = 0x3f;
    static constexpr bool lcd = true, i2c = false;
    static constexpr Mono_id id_source = Mono_id :: none;
    static constexpr uint8_t expected_id = 0xff;
};
} // namespace display
//------------------------------------------------------------------------------------------------
#endif
