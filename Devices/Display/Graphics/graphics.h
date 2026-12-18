/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: graphics.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_GRAPHICS_H
#define KENTAVR_GRAPHICS_H
//------------------------------------------------------------------------------------------------
#include "bitmap.h"
#include "geometry.h"
#include "font.h"
#include "text.h"
//------------------------------------------------------------------------------------------------
/** Static pixel canvas for a color panel or a buffered monochrome target. */
template <class Target>
class Graphics : public Target
{
    using C    = typename Target :: color_type;
    using Rect = display :: Rect;

    Rect clip{};

    ResultCode box(int32_t x, int32_t y, uint16_t w, uint16_t h, C c);
    template <class Predicate, class Background>
    ResultCode mask(Rect area, Predicate ink, C fg, Background bg);
    ResultCode glyph5x7(Rect a, Flash_resource data, uint32_t offset, uint8_t dy, C fg);
    template <class Background>
    ResultCode glyph(int32_t x, int32_t y, const Font &font, const Glyph &g, C fg, Background bg);
public:
    using Target :: Target;

    /** Configure GPIO and panel, clear the screen and reset clipping. */
    ResultCode init();

    /** Set clockwise rotation in degrees and reset the clip on success. */
    ResultCode set_rotation(uint16_t degrees);

    /** Set a logical half-open clip rectangle. */
    void set_clip_rect(int16_t x, int16_t y, uint16_t w, uint16_t h);

    /** Restore the entire logical screen. */
    void reset_clip_rect() { set_clip_rect(0, 0, this->width(), this->height()); }

    /** Clear the target irrespective of the user clip. */
    ResultCode clear(C c);

    /** Draw a single clipped pixel. */
    ResultCode draw_pixel(int16_t x, int16_t y, C c);

    /** Emit a horizontal span with a length in pixels. */
    ResultCode draw_hline(int16_t x, int16_t y, uint16_t w, C c) { return box(x, y, w, 1, c); }

    /** Emit a vertical span with a length in pixels. */
    ResultCode draw_vline(int16_t x, int16_t y, uint16_t h, C c) { return box(x, y, 1, h, c); }

    /** Draw a segment including both endpoints. */
    ResultCode draw_line(int16_t x, int16_t y, int16_t x2, int16_t y2, C c);

    /** Draw a one-pixel border inside the given extent. */
    ResultCode draw_rect(int16_t x, int16_t y, uint16_t w, uint16_t h, C c);

    /** Fill a rectangle using one TFT window. */
    ResultCode fill_rect(int16_t x, int16_t y, uint16_t w, uint16_t h, C c)
    {
        return box(x, y, w, h, c);
    }

    /** Draw a circle centered at (x, y). */
    ResultCode draw_circle(int16_t x, int16_t y, uint16_t radius, C c);

    /** Fill the integer disk centered at (x, y). */
    ResultCode fill_circle(int16_t x, int16_t y, uint16_t radius, C c);

    /** Connect three vertices. */
    ResultCode draw_triangle(int16_t x, int16_t y, int16_t u, int16_t v, int16_t a, int16_t b, C c);

    /** Fill a triangle using top and left inclusive edges. */
    ResultCode fill_triangle(int16_t x, int16_t y, int16_t u, int16_t v, int16_t a, int16_t b, C c);

    /** Draw an image. Mask zeroes are transparent unless a background is supplied. */
    ResultCode draw_bitmap(int16_t x, int16_t y, const Bitmap &image, C fg = C{},
                           const C *bg = nullptr);

    /** Draw one Unicode scalar at the top of the line. */
    ResultCode draw_char(int16_t x, int16_t y, const Font &font, uint32_t code, C fg,
                         const C *bg = nullptr);

    /** Draw a null-terminated RAM, _flash or _far_flash UTF-8 string. */
    template <class String, class Background = decltype(nullptr)>
    ResultCode draw_text(int16_t x, int16_t y, const Font &font, String text, C fg,
                         Background bg = nullptr);

    /** Obtain advance and ink bounds without writing to the target. */
    template <class String>
    Text_metrics measure_text(const Font &font, String text) const;

    /** Replay a stable scene once per physical page (Page mode only). */
    template <class Renderer>
    ResultCode render_pages(Renderer &&renderer, C background = C{});
};
//------------------------------------------------------------------------------------------------
#include "graphics.tpp"
#include "text.tpp"
//------------------------------------------------------------------------------------------------
#endif
