/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: text.tpp
 *
 * WARNING! This file is included from graphics.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
namespace display
{
__inline uint32_t decode(const Image_source &s, uint32_t &pos)
{
    uint8_t first = s.read(pos++);
    if(first < 0x80)
        return first;
    if(first < 0xc2 || first > 0xf4)
        return 0xfffd;
    uint8_t n = first < 0xe0 ? 1 : first < 0xf0 ? 2 : 3;
    uint32_t code = first & (0x3f >> n);
    for(uint8_t i = 0; i < n; ++i)
    {
        uint8_t next = s.read(pos);
        if((next & 0xc0) != 0x80)
            return 0xfffd;
        ++pos;
        code = (code << 6) | (next & 0x3f);
    }
    if((n == 2 && code < 0x800) || (n == 3 && code < 0x10000) ||
       (code >= 0xd800 && code <= 0xdfff) || code > 0x10ffff)
        return 0xfffd;
    return code;
}
//------------------------------------------------------------------------------------------------
template <bool Measure, class Emit>
ResultCode layout(const Font &font, Image_source s, Text_metrics *m, Emit emit)
{
    if(!s.valid() || !font.data.address || !font.line_height || !font.count)
        return ERR_BAD_PARAMETER;
    uint32_t pos = 0;
    int32_t x = 0, y = 0;
    [[maybe_unused]] bool have_ink = false;
    if constexpr(Measure)
        m->height = font.line_height;
    while(true)
    {
        uint32_t code = decode(s, pos);
        if(!code)
            break;
        if(code == '\r')
            continue;
        if(code == '\n')
        {
            x = 0;
            y += font.line_height;
            if constexpr(Measure)
                m->height = y + font.line_height;
            continue;
        }
        auto g = font.lookup(code == '\t' ? ' ' : code);
        auto r = emit(x, y, g);
        if(r != OK)
            return r;
        if constexpr(Measure)
            if(g.width && g.height)
            {
                int32_t left = x + g.x_offset, top = y + font.baseline + g.y_offset;
                m->left = have_ink ? smaller(m->left, left) : left;
                m->top = have_ink ? smaller(m->top, top) : top;
                m->right = have_ink ? larger(m->right, left + g.width) : left + g.width;
                m->bottom = have_ink ? larger(m->bottom, top + g.height) : top + g.height;
                have_ink = true;
            }
        x += g.advance;
        if constexpr(Measure)
            m->width = larger(m->width, x);
    }
    return OK;
}
} // namespace display
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: glyph5x7(Rect a, Flash_resource data, uint32_t offset, uint8_t dy, C fg)
{
    // Read the visible 5x7 columns once. Extend each vertical stroke across
    // adjacent columns only while the whole stroke consists of ink.
    uint8_t columns[5];
    const uint8_t width = a.width(), height = a.height();
    const uint8_t visible = _bit(height) - 1;
    for(uint8_t i = 0; i < width; ++i)
        columns[i] = (data.read(offset + i) >> dy) & visible;
    for(uint8_t i = 0; i < width; ++i)
    {
        uint8_t j = 0;
        while(columns[i])
        {
            while(!test_bit(columns[i], j))
                ++j;
            const uint8_t first = j;
            uint8_t stroke = 0;
            do
            {
                set_bit(stroke, j);
                ++j;
            }
            while(test_bit(columns[i], j));
            uint8_t end = i;
            do
            {
                columns[end] ^= stroke;
                ++end;
            }
            while(end < width && test_bits(columns[end], stroke));
            auto r = T :: fill_rect(a.left + i, a.top + first, end - i, j - first, fg);
            if(r != OK)
                return r;
        }
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class T>
template <class Background>
ResultCode Graphics <T> :: glyph(int32_t x, int32_t y, const Font &font, const Glyph &g, C fg,
                                 [[maybe_unused]] Background bg)
{
    int32_t left = x + g.x_offset, top = y + font.baseline + g.y_offset;
    Rect a;
    if constexpr(!display :: same <Background, decltype(nullptr)>)
    {
        if(!bg)
            return glyph(x, y, font, g, fg, nullptr);
        int32_t l = display :: smaller(left, x), t = display :: smaller(top, y);
        a = display :: intersect(clip, l, t, display :: larger(left + g.width, x + g.advance) - l,
                                 display :: larger(top + g.height, y + font.line_height) - t);
    }
    else
        a = display :: intersect(clip, left, top, g.width, g.height);
    if(a.empty())
        return OK;
    // The clipped origin is at most one glyph outside its visible box.
    int16_t dx = a.left - left, dy = a.top - top;
    if constexpr(display :: same <Background, decltype(nullptr)>)
    {
        if(font.columns == 5)
            return glyph5x7(a, font.data, g.offset + dx, dy, fg);
        return mask(a, [&](uint16_t i, uint16_t j) { return font.ink(g, dx + i, dy + j); },
                    fg, nullptr);
    }
    else
        return this->write_rect(a.left, a.top, a.width(), a.height(), [&](uint16_t i, uint16_t j)
        {
            int16_t u = dx + int16_t(i), v = dy + int16_t(j);
            return u >= 0 && v >= 0 && u < g.width && v < g.height && font.ink(g, u, v) ? fg : *bg;
        });
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: draw_char(int16_t x, int16_t y, const Font &font, uint32_t code, C fg,
                                     const C *bg)
{
    if(!this->active())
        return ERR_BAD_MODE;
    if(!font.data.address || !font.count || !font.line_height)
        return ERR_BAD_PARAMETER;
    return glyph(x, y, font, font.lookup(code), fg, bg);
}
//------------------------------------------------------------------------------------------------
template <class T>
template <class String, class Background>
ResultCode Graphics <T> :: draw_text(int16_t x, int16_t y, const Font &font, String text, C fg,
                                     Background bg)
{
    if(!this->active())
        return ERR_BAD_MODE;
    return display :: layout <false>(font, display :: string_source(text), nullptr,
        [&](int32_t u, int32_t v, const Glyph &g)
        {
            return glyph(x + u, y + v, font, g, fg, bg);
        });
}
//------------------------------------------------------------------------------------------------
template <class T>
template <class String>
Text_metrics Graphics <T> :: measure_text(const Font &font, String text) const
{
    Text_metrics m;
    display :: layout <true>(font, display :: string_source(text), &m,
                             [](int32_t, int32_t, Glyph) { return OK; });
    return m;
}
//------------------------------------------------------------------------------------------------
