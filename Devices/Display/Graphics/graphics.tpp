/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: graphics.tpp
 *
 * WARNING! This file is included from graphics.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
template <class T>
ResultCode Graphics <T> :: init()
{
    auto r = this->initialize();
    if(r == OK)
        reset_clip_rect();
    return r;
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: set_rotation(uint16_t degrees)
{
    if(degrees > 270 || degrees % 90)
        return ERR_BAD_PARAMETER;
    if(!this->ready_for_rotation())
        return ERR_BAD_MODE;
    auto r = this->rotate(degrees / 90);
    if(r == OK)
        reset_clip_rect();
    return r;
}
//------------------------------------------------------------------------------------------------
template <class T>
void Graphics <T> :: set_clip_rect(int16_t x, int16_t y, uint16_t w, uint16_t h)
{
    clip = DISPLAY :: intersect({0, 0, int16_t(this->width()), int16_t(this->height())}, x, y, w, h);
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: clear(C c)
{
    if(!this->active())
        return ERR_BAD_MODE;
    return T :: fill_rect(0, 0, this->width(), this->height(), c);
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: draw_pixel(int16_t x, int16_t y, C c)
{
    if(!this->active())
        return ERR_BAD_MODE;
    if(x < clip.left || y < clip.top || x >= clip.right || y >= clip.bottom)
        return OK;
    return this->write_pixel(x, y, c);
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: box(int32_t x, int32_t y, uint16_t w, uint16_t h, C c)
{
    if(!this->active())
        return ERR_BAD_MODE;
    auto a = DISPLAY :: intersect(clip, x, y, w, h);
    return a.empty() ? OK : T :: fill_rect(a.left, a.top, a.width(), a.height(), c);
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: draw_rect(int16_t x, int16_t y, uint16_t w, uint16_t h, C c)
{
    if(w < 2 || h < 2)
        return box(x, y, w, h, c);
    auto r = box(x, y, w, 1, c);
    if(r == OK)
        r = box(x, int32_t(y) + h - 1, w, 1, c);
    if(r == OK)
        r = box(x, int32_t(y) + 1, 1, h - 2, c);
    if(r == OK)
        r = box(int32_t(x) + w - 1, int32_t(y) + 1, 1, h - 2, c);
    return r;
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: draw_line(int16_t x, int16_t y, int16_t u, int16_t v, C c)
{
    using namespace DISPLAY;
    if(!this->active())
        return ERR_BAD_MODE;
    if(clip.empty())
        return OK;
    if(y == v || x == u)
    {
        int32_t l = larger(smaller(x, u), clip.left), t = larger(smaller(y, v), clip.top);
        int32_t right = smaller(larger(x, u) + 1, clip.right),
                bottom = smaller(larger(y, v) + 1, clip.bottom);
        return right <= l || bottom <= t ? OK : T :: fill_rect(l, t, right - l, bottom - t, c);
    }
    bool steep = magnitude(int32_t(v) - y) > magnitude(int32_t(u) - x);
    Point a = steep ? Point{y, x} : Point{x, y}, b = steep ? Point{v, u} : Point{u, v};
    if(a.x > b.x)
    {
        Point tmp = a;
        a = b;
        b = tmp;
    }
    int16_t begin = larger(a.x, steep ? clip.top : clip.left),
            end = smaller(b.x, (steep ? clip.bottom : clip.right) - 1);
    if(begin > end)
        return OK;

    // Skip the clipped prefix without changing the rounding of the original line.
    const uint16_t major = int32_t(b.x) - a.x, minor = magnitude(int32_t(b.y) - a.y);
    const int8_t direction = b.y > a.y ? 1 : -1;
    int16_t j = a.y;
    uint16_t error = major / 2;
    if(begin != a.x)
    {
        const uint32_t skipped = uint32_t(minor) * uint16_t(int32_t(begin) - a.x) + error;
        j += direction * int32_t(skipped / major);
        error = skipped % major;
    }

    // Compare before adding so even the longest int16_t diagonal fits a 16-bit remainder.
    const uint16_t threshold = major - minor;
    const int16_t low = steep ? clip.left : clip.top, high = steep ? clip.right : clip.bottom;
    int16_t first = begin;
    for(int16_t i = begin; i <= end; ++i)
    {
        if(error < threshold && i != end)
        {
            error += minor;
            continue;
        }
        if(j >= low && j < high)
        {
            const uint16_t n = i - first + 1;
            auto r = steep ? T :: fill_rect(j, first, 1, n, c) : this->write_span(first, j, n, c);
            if(r != OK)
                return r;
        }
        if(i == end)
            break;
        first = i + 1;
        error -= threshold;
        j += direction;
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: draw_circle(int16_t x, int16_t y, uint16_t radius, C c)
{
    using namespace DISPLAY;
    if(!this->active())
        return ERR_BAD_MODE;
    if(clip.empty())
        return OK;
    for(uint8_t pass = 0; pass < 2; ++pass)
    {
        for(int16_t i = pass ? clip.left : clip.top; i < (pass ? clip.right : clip.bottom); ++i)
        {
            uint32_t d = magnitude(int32_t(i) - (pass ? x : y));
            if(d > radius)
                continue;
            uint32_t square = uint32_t(radius) * radius - d * d;
            int32_t extent = root(square);
            if(square - uint32_t(extent) * extent > uint32_t(extent))
                ++extent;
            if(d > uint32_t(extent))
                continue;
            auto r = pass ? box(i, y - extent, 1, 1, c) : box(x - extent, i, 1, 1, c);
            if(r == OK && extent)
                r = pass ? box(i, y + extent, 1, 1, c) : box(x + extent, i, 1, 1, c);
            if(r != OK)
                return r;
        }
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: fill_circle(int16_t x, int16_t y, uint16_t radius, C c)
{
    using namespace DISPLAY;
    if(!this->active())
        return ERR_BAD_MODE;
    const int32_t cx = x, cy = y;
    const int32_t top = larger(clip.top, cy - radius);
    const int32_t bottom = smaller(clip.bottom, cy + radius + 1);
    if(clip.empty() || top >= bottom || cx + radius < clip.left || cx - radius >= clip.right)
        return OK;

    // Limit horizontal work to the visible columns, even for a distant center.
    const uint16_t near_x = larger(0, larger(clip.left - cx, cx - clip.right + 1));
    const uint16_t minimum = near_x ? near_x - 1 : 0;
    const uint16_t far_x = larger(cx - clip.left, clip.right - 1 - cx);
    const uint32_t square = uint32_t(radius) * radius;
    const uint16_t dy = magnitude(top - cy);
    uint16_t extent = larger(minimum, smaller(far_x, root(square - uint32_t(dy) * dy)));
    int16_t first = top;
    for(int16_t row = top + 1; ; ++row)
    {
        uint16_t next = extent;
        if(row < bottom)
        {
            const uint16_t d = magnitude(row - cy);
            const uint32_t available = square - uint32_t(d) * d;
            if(row <= y)
            {
                while(next < far_x && uint32_t(next + 1) * (next + 1) <= available)
                    ++next;
            }
            else
                while(next > minimum && uint32_t(next) * next > available)
                    --next;
            if(next == extent)
                continue;
        }
        // Identical neighboring spans need only one address window.
        if(extent >= near_x)
        {
            const int16_t l = larger(clip.left, cx - extent);
            const int16_t r = smaller(clip.right, cx + extent + 1);
            auto result = T :: fill_rect(l, first, r - l, row - first, c);
            if(result != OK)
                return result;
        }
        if(row == bottom)
            return OK;
        first = row;
        extent = next;
    }
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: draw_triangle(int16_t x, int16_t y, int16_t u, int16_t v, int16_t a,
                                         int16_t b, C c)
{
    auto r = draw_line(x, y, u, v, c);
    if(r == OK)
        r = draw_line(u, v, a, b, c);
    if(r == OK)
        r = draw_line(a, b, x, y, c);
    return r;
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: fill_triangle(int16_t x, int16_t y, int16_t u, int16_t v, int16_t a,
                                         int16_t b, C c)
{
    using namespace DISPLAY;
    if(!this->active())
        return ERR_BAD_MODE;
    Point p{x, y}, q{u, v}, s{a, b};
    auto sort = [](Point &i, Point &j)
    {
        if(i.y > j.y)
        {
            Point t = i;
            i = j;
            j = t;
        }
    };
    sort(p, q);
    sort(q, s);
    sort(p, q);
    if(p.y == s.y)
        return draw_line(smaller(x, smaller(u, a)), y, larger(x, larger(u, a)), y, c);
    int32_t dx = int32_t(q.x) - p.x, dx2 = int32_t(s.x) - p.x;
    if((q.y == p.y && dx == 0) ||
       ((dx < 0) == (dx2 < 0) && magnitude(dx) * uint16_t(int32_t(s.y) - p.y) ==
                                     magnitude(dx2) * uint16_t(int32_t(q.y) - p.y)))
        return draw_line(p.x, p.y, s.x, s.y, c);
    for(int16_t i = larger(clip.top, p.y); i < smaller(clip.bottom, s.y); ++i)
    {
        int32_t l = edge(p, s, i), r = i < q.y ? edge(p, q, i) : edge(q, s, i);
        auto status = box(smaller(l, r), i, magnitude(r - l), 1, c);
        if(status != OK)
            return status;
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class T>
template <class Predicate, class Background>
ResultCode Graphics <T> :: mask(Rect a, Predicate ink, C fg, [[maybe_unused]] Background bg)
{
    if(a.empty())
        return OK;
    if constexpr(!DISPLAY :: same <Background, decltype(nullptr)>)
        if(bg)
            return this->write_rect(a.left, a.top, a.width(), a.height(),
                                    [&](uint16_t i, uint16_t j) { return ink(i, j) ? fg : *bg; });
    for(uint16_t j = 0; j < a.height(); ++j)
    {
        uint16_t i = 0;
        while(i < a.width())
        {
            while(i < a.width() && !ink(i, j))
                ++i;
            uint16_t first = i;
            while(i < a.width() && ink(i, j))
                ++i;
            if(i > first)
            {
                auto r = this->write_span(a.left + first, a.top + j, i - first, fg);
                if(r != OK)
                    return r;
            }
        }
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class T>
ResultCode Graphics <T> :: draw_bitmap(int16_t x, int16_t y, const Bitmap &image, C fg, const C *bg)
{
    if(!this->active())
        return ERR_BAD_MODE;
    if(!image.width || !image.height)
        return OK;
    if(!image.valid())
        return ERR_BAD_PARAMETER;
    auto a = DISPLAY :: intersect(clip, x, y, image.width, image.height);
    if(a.empty())
        return OK;
    uint16_t dx = int32_t(a.left) - x, dy = int32_t(a.top) - y;
    if(image.format == Bitmap :: mask)
        return mask(a, [&](uint16_t i, uint16_t j) { return image.bit(dx + i, dy + j); }, fg, bg);
    if constexpr(DISPLAY :: same <C, Color565>)
    {
        // Cache the source row, including its stride and the left clipping offset.
        const uint32_t first = image.stride * dy + uint32_t(dx) * 2;
        uint32_t row = first;
        uint16_t cached = 0;
        auto pixel = [=, source = image.source, stride = image.stride](uint16_t i, uint16_t j) mutable
        {
            if(cached != j)
            {
                cached = j;
                row = first + stride * j;
            }
            return source.read_word(row + uint32_t(i) * 2);
        };
        return this->write_rect(a.left, a.top, a.width(), a.height(), pixel);
    }
    else
        return ERR_BAD_MODE;
}
//------------------------------------------------------------------------------------------------
