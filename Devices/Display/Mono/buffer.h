/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: buffer.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_MONO_BUFFER_H
#define KENTAVR_MONO_BUFFER_H
//------------------------------------------------------------------------------------------------
namespace DISPLAY
{
template <uint8_t Pages>
struct Dirty
{
    uint8_t first[Pages], last[Pages];
};
//------------------------------------------------------------------------------------------------
template <>
struct Dirty <0>
{
    uint8_t page;
};
//------------------------------------------------------------------------------------------------
template <class L, class P, bool Frame>
class Buffer : public Mono_device <L, P>
{
    using Base = Mono_device <L, P>;
    using Base :: h;
    using Base :: pages;
    using Base :: w;

    uint8_t pixels[Frame ? w * pages : w];
    Dirty <Frame ? pages : 0> state;
    uint8_t rotation = 0;

    void put(uint8_t x, uint8_t y, MonoColor c);
    void mark_all();
protected:
    bool ready_for_rotation() const;
    bool active() const;

    ResultCode initialize();
    ResultCode rotate(uint8_t turn);
    ResultCode write_pixel(uint16_t x, uint16_t y, MonoColor c);
    ResultCode write_span(uint16_t x, uint16_t y, uint16_t n, MonoColor c)
    {
        return fill_rect(x, y, n, 1, c);
    }

    ResultCode fill_rect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, MonoColor c);
    template <class Source>
    ResultCode write_rect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, Source pixel);
    template <class Canvas, class Renderer>
    ResultCode replay(Canvas &canvas, Renderer &renderer, MonoColor bg);
public:
    using Base :: Base;
    using color_type = MonoColor;
    uint16_t width() const { return rotation % 2 ? h : w; }
    uint16_t height() const { return rotation % 2 ? w : h; }

    /** Send dirty ranges in Frame mode. Page mode flushes through render_pages(). */
    ResultCode flush();
};
//------------------------------------------------------------------------------------------------
template <class L, class P, MonoMode Mode>
struct Mono_type
{
    using type = Graphics <Buffer <L, P, Mode == MonoMode :: Frame>>;
};
//------------------------------------------------------------------------------------------------
template <class L, class P>
struct Mono_type <L, P, MonoMode :: Direct>
{
    using type = Direct <L, P>;
};
} // namespace DISPLAY
//------------------------------------------------------------------------------------------------
#include "buffer.tpp"
//------------------------------------------------------------------------------------------------
#endif
