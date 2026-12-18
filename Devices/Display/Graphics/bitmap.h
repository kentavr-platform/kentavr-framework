/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: bitmap.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_BITMAP_H
#define KENTAVR_BITMAP_H
//------------------------------------------------------------------------------------------------
#include "../display-types.h"
//------------------------------------------------------------------------------------------------
/** Byte source. For near storage, callers must supply the entire declared extent. */
class Image_source
{
    const uint8_t *ram = nullptr;
    Flash_resource flash{};
public:
    Image_source(const void *p) : ram(static_cast <const uint8_t *> (p)) {}
    Image_source(Flash_resource p) : flash(p) {}
    bool valid() const { return ram || flash.address; }
    uint8_t read(uint32_t pos) const { return ram ? ram[pos] : flash.read(pos); }
    uint16_t read_word(uint32_t pos) const;
};
//------------------------------------------------------------------------------------------------
/** Row-major RGB565 words or MSB-first mask bits. Stride is measured in bytes. */
struct Bitmap
{
    enum Format : uint8_t
    {
        mask,
        rgb
    };

    Image_source  source;
    uint16_t      width, height;
    uint32_t      stride;
    Format        format;

    bool bit(uint16_t x, uint16_t y) const
    {
        return test_bit(source.read(stride * y + x / 8), (7 - x % 8));
    }

    Color565 color(uint16_t x, uint16_t y) const;
    bool valid() const;
};
//------------------------------------------------------------------------------------------------
#include "bitmap.tpp"
//------------------------------------------------------------------------------------------------
#endif
