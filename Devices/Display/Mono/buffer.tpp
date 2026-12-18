/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: buffer.tpp
 *
 * WARNING! This file is included from buffer.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
namespace display
{
template <class L, class P, bool F>
bool Buffer <L, P, F> :: active() const
{
    if constexpr(!F)
        return this->ready && state.page < pages;
    return this->ready;
}
//------------------------------------------------------------------------------------------------
template <class L, class P, bool F>
bool Buffer <L, P, F> :: ready_for_rotation() const
{
    if constexpr(!F)
        return this->ready && state.page == pages;
    return this->ready;
}
//------------------------------------------------------------------------------------------------
template <class L, class P, bool F>
void Buffer <L, P, F> :: mark_all()
{
    for(uint8_t i = 0; i < pages; ++i)
    {
        state.first[i] = 0;
        state.last[i] = w;
    }
}
//------------------------------------------------------------------------------------------------
template <class L, class P, bool F>
ResultCode Buffer <L, P, F> :: initialize()
{
    auto r = this->start();
    if(r != OK)
        return r;
    rotation = 0;
    if constexpr(F)
    {
        memset(pixels, 0, sizeof(pixels));
        mark_all();
    }
    else
        state.page = pages;
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P, bool F>
ResultCode Buffer <L, P, F> :: rotate(uint8_t turn)
{
    rotation = turn;
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P, bool F>
void Buffer <L, P, F> :: put(uint8_t x, uint8_t y, MonoColor c)
{
    uint8_t u = x, v = y;
    switch(rotation)
    {
    case 1:
        u = w - 1 - y;
        v = x;
        break;
    case 2:
        u = w - 1 - x;
        v = h - 1 - y;
        break;
    case 3:
        u = y;
        v = h - 1 - x;
        break;
    }
    uint8_t page = v / 8;
    if constexpr(!F)
        if(page != state.page)
            return;
    auto &byte = pixels[(F ? page * w : 0) + u];
    [[maybe_unused]] uint8_t old = byte;
    if(c == MonoColor :: on)
        set_bit(byte, (v % 8));
    else
        clr_bit(byte, (v % 8));
    if constexpr(F)
    {
        if(byte != old)
        {
            if(state.first[page] > u)
                state.first[page] = u;
            if(state.last[page] <= u)
                state.last[page] = u + 1;
        }
    }
}
//------------------------------------------------------------------------------------------------
template <class L, class P, bool F>
template <class Source>
ResultCode Buffer <L, P, F> :: write_rect(uint16_t x, uint16_t y, uint16_t cols, uint16_t rows,
                                          Source pixel)
{
    uint16_t left = x, top = y, right = x + cols, bottom = y + rows;
    if constexpr(!F)
    {
        uint8_t begin = (rotation >= 2 ? pages - 1 - state.page : state.page) * 8;
        if(rotation % 2)
        {
            left = larger(left, begin);
            right = smaller(right, begin + 8);
        }
        else
        {
            top = larger(top, begin);
            bottom = smaller(bottom, begin + 8);
        }
    }
    for(uint16_t j = top; j < bottom; ++j)
        for(uint16_t i = left; i < right; ++i)
            put(i, j, pixel(i - x, j - y));
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P, bool F>
ResultCode Buffer <L, P, F> :: write_pixel(uint16_t x, uint16_t y, MonoColor c)
{
    put(x, y, c);
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P, bool F>
ResultCode Buffer <L, P, F> :: fill_rect(uint16_t x, uint16_t y, uint16_t cols, uint16_t rows,
                                         MonoColor c)
{
    return write_rect(x, y, cols, rows, [c](uint16_t, uint16_t) { return c; });
}
//------------------------------------------------------------------------------------------------
template <class L, class P, bool F>
ResultCode Buffer <L, P, F> :: flush()
{
    if constexpr(!F)
        return ERR_BAD_MODE;
    else
    {
        if(!this->ready)
            return ERR_BAD_MODE;
        for(uint8_t i = 0; i < pages; ++i)
        {
            uint8_t x = state.first[i];
            if(x >= state.last[i])
                continue;
            auto r = this->write(i, x, pixels + i * w + x, state.last[i] - x);
            if(r != OK)
                return r;
            state.first[i] = w;
            state.last[i] = 0;
        }
        return OK;
    }
}
//------------------------------------------------------------------------------------------------
template <class L, class P, bool F>
template <class Canvas, class Renderer>
ResultCode Buffer <L, P, F> :: replay(Canvas &canvas, Renderer &renderer, MonoColor bg)
{
    static_assert(!F, "render_pages() requires MonoMode::Page");
    if(!ready_for_rotation())
        return ERR_BAD_MODE;
    ResultCode r = OK;
    for(state.page = 0; state.page < pages; ++state.page)
    {
        memset(pixels, bg == MonoColor :: on ? 0xff : 0, w);
        r = renderer(canvas);
        if(r == OK)
            r = this->write(state.page, 0, pixels, w);
        if(r != OK)
            break;
    }
    state.page = pages;
    return r;
}
} // namespace display
//------------------------------------------------------------------------------------------------
template <class T>
template <class Renderer>
ResultCode Graphics <T> :: render_pages(Renderer &&renderer, C background)
{
    Rect saved = clip;
    auto scene = [&](auto &canvas)
    {
        clip = saved;
        return renderer(canvas);
    };
    auto r = this->replay(*this, scene, background);
    clip = saved;
    return r;
}
//------------------------------------------------------------------------------------------------
