/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: oled.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_OLED_H
#define KENTAVR_OLED_H
//------------------------------------------------------------------------------------------------
#include "../Mono/mono.h"
//------------------------------------------------------------------------------------------------
namespace DISPLAY
{
/** OLED page addressing with configurable visible column offset. */
template <uint8_t W, uint8_t H, uint8_t RamWidth = W, uint8_t Offset = 0>
struct Oled_profile
{
    static constexpr uint8_t width = W, height = H, ram_width = RamWidth, offset = Offset,
                             max_address = 0x3d;
    static constexpr bool lcd = false, i2c = true;
    static constexpr Mono_id id_source = Mono_id :: none;
    static constexpr uint8_t expected_id = 0xff;
};
} // namespace DISPLAY
//------------------------------------------------------------------------------------------------
#endif
