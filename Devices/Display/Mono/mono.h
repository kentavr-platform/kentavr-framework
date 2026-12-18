/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: mono.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_MONO_H
#define KENTAVR_MONO_H
//------------------------------------------------------------------------------------------------
#include "../Graphics/graphics.h"
//------------------------------------------------------------------------------------------------
namespace display
{
enum class Mono_id : uint8_t
{
    none,
    i2c_status,
    spi_pins
};
//------------------------------------------------------------------------------------------------
/** Monochrome RAM uses pages of eight rows. The column offset maps visible pixels into RAM. */
template <class Link, class Panel>
class Mono_device
{
    Link io;

    ResultCode setup();
    ResultCode control(const uint8_t *p, uint8_t n);
protected:
    bool ready = false;
    static constexpr uint8_t w = Panel :: width, h = Panel :: height, pages = (h + 7) / 8;

    static_assert(w + Panel :: offset <= Panel :: ram_width,
                  "Monochrome width W plus the column offset exceeds controller RAM");
    static_assert(h % 8 == 0, "Monochrome height H must be a multiple of 8 pixels");
    static_assert(!Link :: i2c || Panel :: i2c,
                  "This monochrome panel does not support I2C. Use the SPI display type");
    ResultCode start();
    ResultCode write(uint8_t page, uint8_t x, const uint8_t *bytes, uint8_t n);
    ResultCode blank(uint8_t value);
public:
    Mono_device() = default;
    explicit Mono_device(uint8_t address) : io(address) {}

    static constexpr bool has_id = Link :: i2c ? Panel :: id_source == Mono_id :: i2c_status
                                              : Panel :: id_source == Mono_id :: spi_pins;

    /** Read the ID field of the status byte. Unsupported interfaces return ERR_BAD_MODE. */
    ResultCode read_id(uint32_t &id);
    /** ST7567S requires the expected four-bit pin setting. */
    static ResultCode check_id(uint32_t id, uint8_t expected = Panel :: expected_id);

    /** Set the controller's electronic volume or OLED segment current. */
    ResultCode set_contrast(uint8_t value);

    /** Toggle hardware inversion without changing RAM. */
    ResultCode set_inverted(bool on);

    /** Blank or enable the display. */
    ResultCode set_display_enabled(bool on);

    /** Enter the panel's power saving mode or enable the display. */
    ResultCode set_sleep(bool sleep);
};
} // namespace display
//------------------------------------------------------------------------------------------------
#include "mono.tpp"
#include "direct.h"
#include "buffer.h"
//------------------------------------------------------------------------------------------------
#endif
