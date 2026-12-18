/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: direct.tpp
 *
 * WARNING! This file is included from direct.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
namespace DISPLAY
{
template <class L, class P>
ResultCode Direct <L, P> :: set_rotation(uint16_t d)
{
    if(d > 270 || d % 90)
        return ERR_BAD_PARAMETER;
    return !this->ready || d ? ERR_BAD_MODE : OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Direct <L, P> :: clear(MonoColor c)
{
    if(!this->ready)
        return ERR_BAD_MODE;
    return this->blank(c == MonoColor :: on ? 0xff : 0);
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Direct <L, P> :: draw_bitmap(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
                                        Image_source source)
{
    if(!this->ready)
        return ERR_BAD_MODE;
    if(!w || !h)
        return OK;
    if(!source.valid() || y % 8 || h % 8 || uint32_t(x) + w > width() || uint32_t(y) + h > height())
        return ERR_BAD_PARAMETER;
    uint8_t bytes[16];
    uint16_t pos = 0;
    for(uint8_t page = y / 8; page < (y + h) / 8; ++page)
    {
        for(uint16_t i = 0; i < w; i += sizeof(bytes))
        {
            uint8_t n = smaller(sizeof(bytes), w - i);
            for(uint8_t j = 0; j < n; ++j)
                bytes[j] = source.read(pos++);
            auto r = this->write(page, x + i, bytes, n);
            if(r != OK)
                return r;
        }
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
template <class String>
ResultCode Direct <L, P> :: draw_text(uint16_t x, uint16_t y, const Font &font, String str)
{
    if(!this->ready)
        return ERR_BAD_MODE;
    auto src = string_source(str);
    if(font.columns != 5 || font.line_height != 8)
        return ERR_BAD_MODE;
    if(!src.valid() || !font.data.address || y % 8 || y >= height() || x > width())
        return ERR_BAD_PARAMETER;
    uint32_t pos = 0;
    uint16_t available = width() - x;
    while(auto c = decode(src, pos))
    {
        if(c == '\n' || c == '\r' || c == '\t' || available < 6)
            return ERR_BAD_PARAMETER;
        available -= 6;
    }
    pos = 0;
    while(auto c = decode(src, pos))
    {
        auto g = font.lookup(c);
        uint8_t bytes[6] = {};
        for(uint8_t i = 0; i < 5; ++i)
            bytes[i] = font.data.read(g.offset + i);
        auto r = this->write(y / 8, x, bytes, 6);
        if(r != OK)
            return r;
        x += 6;
    }
    return OK;
}
} // namespace DISPLAY
//------------------------------------------------------------------------------------------------
