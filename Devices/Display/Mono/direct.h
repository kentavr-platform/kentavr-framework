/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: direct.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_DIRECT_H
#define KENTAVR_DIRECT_H
//------------------------------------------------------------------------------------------------
namespace display
{
/** Unbuffered, opaque writes of complete physical bytes. */
template <class L, class P>
class Direct : public Mono_device <L, P>
{
    using Base = Mono_device <L, P>;
public:
    using Base :: Base;

    /** Initialize the panel and clear its visible pages. */
    ResultCode init() { return this->start(); }
    uint16_t width() const { return P :: width; }
    uint16_t height() const { return P :: height; }

    /** Direct mode accepts only 0 degrees. Other valid rotations return ERR_BAD_MODE. */
    ResultCode set_rotation(uint16_t degrees);

    /** Fill the visible pages with one color. */
    ResultCode clear(MonoColor c);

    /** Write page-major columns with bit zero on top. */
    ResultCode draw_bitmap(uint16_t x, uint16_t y, uint16_t w, uint16_t h, Image_source source);

    /** Write one opaque line of 5x7 UTF-8 glyphs at a page boundary. */
    template <class String>
    ResultCode draw_text(uint16_t x, uint16_t y, const Font &font, String str);

    /** Direct writes complete synchronously. */
    ResultCode flush() const { return this->ready ? OK : ERR_BAD_MODE; }
};
} // namespace display
//------------------------------------------------------------------------------------------------
#include "direct.tpp"
//------------------------------------------------------------------------------------------------
#endif
