/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: geometry.tpp
 *
 * WARNING! This file is included from geometry.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
namespace DISPLAY
{
__inline Rect intersect(Rect clip, int32_t x, int32_t y, uint16_t w, uint16_t h)
{
    if(clip.empty() || x >= clip.right || y >= clip.bottom || x + w <= clip.left ||
       y + h <= clip.top)
        return {};
    return {int16_t(larger(clip.left, x)), int16_t(larger(clip.top, y)),
            int16_t(smaller(clip.right, x + w)), int16_t(smaller(clip.bottom, y + h))};
}
} // namespace DISPLAY
//------------------------------------------------------------------------------------------------
namespace DISPLAY
{
__inline uint32_t magnitude(int32_t v)
{
    return v < 0 ? -v : v;
}
//------------------------------------------------------------------------------------------------
// Top inclusive, bottom exclusive. Round the intersection toward positive infinity.
__inline int32_t edge(Point a, Point b, int16_t y)
{
    uint16_t dy = int32_t(b.y) - a.y;
    int32_t dx = int32_t(b.x) - a.x;
    uint32_t product = magnitude(dx) * uint16_t(int32_t(y) - a.y);
    return dx < 0 ? a.x - int32_t(product / dy) : a.x + int32_t((product + dy - 1) / dy);
}
//------------------------------------------------------------------------------------------------
__inline uint16_t root(uint32_t value)
{
    uint32_t result = 0;
    for(uint32_t bit = uint32_t(1) << 30; bit; bit >>= 2)
    {
        if(value >= result + bit)
        {
            value -= result + bit;
            result = (result >> 1) + bit;
        }
        else
            result >>= 1;
    }
    return result;
}
} // namespace DISPLAY
//------------------------------------------------------------------------------------------------
