/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: font.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_FONT_H
#define KENTAVR_FONT_H
//------------------------------------------------------------------------------------------------
#include "../display-types.h"
//------------------------------------------------------------------------------------------------
/** Bitmap start is a byte offset from the font data, never a nested pointer. */
struct Glyph
{
    uint32_t  offset;
    uint8_t   width, height, advance;
    int8_t    x_offset, y_offset;
};
//------------------------------------------------------------------------------------------------
/** Compact fixed columns or proportional records, little-endian Flash storage. */
struct Font
{
    Flash_resource  data;
    uint8_t         baseline, line_height;
    uint8_t         columns;
    uint16_t        count;

    Glyph lookup(uint32_t code) const;
    bool ink(const Glyph &g, uint8_t x, uint8_t y) const;
};
//------------------------------------------------------------------------------------------------
/** Maximum line advance, total height and exclusive ink bounds, relative to line one. */
struct Text_metrics
{
    int32_t width = 0, height = 0, left = 0, top = 0, right = 0, bottom = 0;
};
//------------------------------------------------------------------------------------------------
#include "font.tpp"
//------------------------------------------------------------------------------------------------
#endif
