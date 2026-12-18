/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: sh1107.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_SH1107_H
#define KENTAVR_SH1107_H
//------------------------------------------------------------------------------------------------
#include "../../Transport/display-spi.h"
#include "../../Transport/display-i2c.h"
#include "../oled.h"
//------------------------------------------------------------------------------------------------
/** SH1107_128x128 initialization. Each record starts with count and delay in milliseconds. */
struct SH1107_128x128 : display :: Oled_profile <128, 128>
{
    static constexpr display :: Mono_id id_source = display :: Mono_id :: i2c_status;
    static constexpr uint8_t expected_id = 0x07;

    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        1, 0, 0xae,
        1, 0, 0x20,
        2, 0, 0xdc, 0x00,
        1, 0, 0xa0,
        1, 0, 0xc0,
        2, 0, 0xa8, 0x7f,
        2, 0, 0xd3, 0x00,
        2, 0, 0xd5, 0x51,
        2, 0, 0x81, 0x4f,
        2, 0, 0xd9, 0x22,
        2, 0, 0xdb, 0x35,
        1, 0, 0xa4,
        1, 0, 0xa6,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
/** SH1107_64x128 initialization. Each record starts with count and delay in milliseconds. */
struct SH1107_64x128 : display :: Oled_profile <64, 128, 128>
{
    static constexpr display :: Mono_id id_source = display :: Mono_id :: i2c_status;
    static constexpr uint8_t expected_id = 0x07;

    // clang-format off
    static __inline const uint8_t setup[] PROGMEM =
    {
        1, 0, 0xae,
        1, 0, 0x20,
        2, 0, 0xdc, 0x00,
        1, 0, 0xa0,
        1, 0, 0xc0,
        2, 0, 0xa8, 0x7f,
        2, 0, 0xd3, 0x60,
        2, 0, 0xd5, 0x51,
        2, 0, 0x81, 0x2f,
        2, 0, 0xd9, 0x22,
        2, 0, 0xdb, 0x35,
        1, 0, 0xa4,
        1, 0, 0xa6,
    };
    // clang-format on
};
//------------------------------------------------------------------------------------------------
template <>
struct display :: Default_panel <64, 128, SH1107_128x128>
{
    using type = SH1107_64x128;
};
//------------------------------------------------------------------------------------------------
/** SH1107 on four-wire SPI. Visible W x H at 0 degrees (128x128, 64x128 built in). */
template <uint16_t W, uint16_t H, class Bus, class CS, class DC, class Reset = NC,
          MonoMode Mode = MonoMode :: Frame, class Panel = void>
using Display_SH1107_SPI = typename display :: Mono_type <
    Display_SPI <Bus, CS, DC, Reset>,
    display :: Sized_panel <W, H, Panel, SH1107_128x128>, Mode> :: type;
//------------------------------------------------------------------------------------------------
/** SH1107 on I2C. Visible W x H at 0 degrees (128x128, 64x128 built in).
 * Pass the seven-bit slave address to the constructor.
 */
template <uint16_t W, uint16_t H, class Bus, class Reset = NC, MonoMode Mode = MonoMode :: Frame,
          class Panel = void, uint8_t Packet = display :: default_packet>
using Display_SH1107_I2C = typename display :: Mono_type <
    Display_I2C <Bus, Reset, Packet>,
    display :: Sized_panel <W, H, Panel, SH1107_128x128>, Mode> :: type;
//------------------------------------------------------------------------------------------------
#endif
