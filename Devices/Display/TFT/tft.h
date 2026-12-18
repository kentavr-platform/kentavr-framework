/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: tft.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_TFT_H
#define KENTAVR_TFT_H
//------------------------------------------------------------------------------------------------
#include "../display-types.h"
//------------------------------------------------------------------------------------------------
namespace display
{
/** W and H describe the visible area at 0 degrees. RW and RH describe the full controller RAM. */
template <uint16_t W, uint16_t H, uint16_t RW = W, uint16_t RH = H, bool BGR = true,
          bool Invert = false, uint8_t Format = 0x55>
struct Tft_profile
{
    static constexpr uint16_t width = W, height = H, ram_width = RW, ram_height = RH;
    static constexpr bool    inverted = Invert;
    static constexpr uint8_t format   = Format;
    static constexpr uint8_t mad0 = 0x40 | (BGR ? 8 : 0), mad90 = 0x20 | (BGR ? 8 : 0),
                             mad180 = 0x80 | (BGR ? 8 : 0), mad270 = 0xe0 | (BGR ? 8 : 0);
    static constexpr uint16_t x0 = (RW - W) / 2, y0 = (RH - H) / 2, x90 = y0, y90 = x0,
                              x180 = RW - W - x0, y180 = RH - H - y0, x270 = y180, y270 = x180;
    static constexpr uint8_t column = 0x2a, row = 0x2b, write = 0x2c, access = 0x36,
                             pixel_format = 0x3a;
    static constexpr bool     wake_first       = true;
    static constexpr uint16_t initial_rotation = 0;
    static constexpr bool     id4 = false, indexed_id4 = false, shared_sda = false;
    static constexpr uint32_t id_mask = 0xffffff;
};
//------------------------------------------------------------------------------------------------
/** Synchronous DCS target. One window per solid rectangle or opaque image. */
template <class Link, class Panel>
class Tft
{
    static_assert(!Link :: i2c, "TFT displays require four-wire SPI with a separate D/C pin");
    static_assert(Panel :: initial_rotation <= 270 && Panel :: initial_rotation % 90 == 0,
                  "TFT initial_rotation must be 0, 90, 180 or 270 degrees");
    static_assert(!panel_size_valid <Panel> ||
                      (uint32_t(Panel :: x0) + Panel :: width <= Panel :: ram_width &&
                       uint32_t(Panel :: x180) + Panel :: width <= Panel :: ram_width &&
                       uint32_t(Panel :: y90) + Panel :: width <= Panel :: ram_width &&
                       uint32_t(Panel :: y270) + Panel :: width <= Panel :: ram_width &&
                       uint32_t(Panel :: y0) + Panel :: height <= Panel :: ram_height &&
                       uint32_t(Panel :: y180) + Panel :: height <= Panel :: ram_height &&
                       uint32_t(Panel :: x90) + Panel :: height <= Panel :: ram_height &&
                       uint32_t(Panel :: x270) + Panel :: height <= Panel :: ram_height),
                  "TFT visible width or height plus its rotation offset exceeds controller RAM");
    static constexpr uint8_t bytes    = Panel :: format == 0x66 ? 3 : 2;
    static constexpr uint8_t capacity = 48 / bytes;

    Link      io;
    bool      ready = false;
    uint16_t  x_offset = 0, y_offset = 0;
    uint8_t   block[48];

    ResultCode command(uint8_t cmd, const uint8_t *p = nullptr, uint8_t n = 0);
    ResultCode configure(uint8_t cmd);
    ResultCode sequence();
    ResultCode range(uint8_t cmd, uint16_t first, uint16_t length);
    ResultCode window(uint16_t x, uint16_t y, uint16_t w, uint16_t h);
    static void encode(uint8_t *dst, Color565 c);
protected:
    uint8_t rotation = 0;
    bool active() const { return ready; }
    bool ready_for_rotation() const { return ready; }
    ResultCode rotate(uint8_t turn);
    ResultCode initialize();
    ResultCode write_pixel(uint16_t x, uint16_t y, Color565 c);
    ResultCode write_span(uint16_t x, uint16_t y, uint16_t n, Color565 c)
    {
        return fill_rect(x, y, n, 1, c);
    }

    ResultCode fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, Color565 color);
    template <class Source>
    ResultCode write_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, Source pixel);
public:
    using color_type = Color565;
    static constexpr bool has_id = true;
    static constexpr uint16_t initial_rotation = Panel :: initial_rotation;

    /** Logical width after rotation. */
    uint16_t width() const { return rotation % 2 ? Panel :: height : Panel :: width; }

    /** Logical height after rotation. */
    uint16_t height() const { return rotation % 2 ? Panel :: width : Panel :: height; }

    /** Read a byte-aligned register response, including any dummy bytes, on SDO. */
    ResultCode read_register(uint8_t cmd, uint8_t *p, uint8_t n);
    /** Read the 16-bit model code or the 24-bit module ID after init(). */
    ResultCode read_id(uint32_t &id);
    /** Validate a previously read ID against the panel settings. */
    static ResultCode check_id(uint32_t id);

    /** Toggle hardware color inversion. */
    ResultCode set_inverted(bool on) { return configure(on ? 0x21 : 0x20); }

    /** Blank or enable the display without changing the backlight. */
    ResultCode set_display_enabled(bool on) { return configure(on ? 0x29 : 0x28); }

    /** Enter or leave sleep. Redraw after wake. */
    ResultCode set_sleep(bool sleep);

    /** Writes are synchronous. */
    ResultCode flush() const { return ready ? OK : ERR_BAD_MODE; }
};
} // namespace display
//------------------------------------------------------------------------------------------------
#include "tft.tpp"
//------------------------------------------------------------------------------------------------
#endif
