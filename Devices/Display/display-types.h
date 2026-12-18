/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: display-types.h
//----------------------------------------------------------------------------------------------*/
#ifndef KENTAVR_DISPLAY_TYPES_H
#define KENTAVR_DISPLAY_TYPES_H
//------------------------------------------------------------------------------------------------
#include "AVR/avr-flash.h"
#include "Core/errors.h"
//------------------------------------------------------------------------------------------------
/** Native page format uses bit zero for the upper pixel. */
enum class MonoColor : uint8_t
{
    off,
    on
};
//------------------------------------------------------------------------------------------------
enum class MonoMode : uint8_t
{
    Direct,
    Page,
    Frame
};
//------------------------------------------------------------------------------------------------
using Color565 = uint16_t;
//------------------------------------------------------------------------------------------------
/** Convert eight-bit components to a native numeric RGB565 value. */
constexpr Color565 rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return (uint16_t(r >> 3) << 11) | (uint16_t(g >> 2) << 5) | (b >> 3);
}
//------------------------------------------------------------------------------------------------
namespace Colors
{
constexpr Color565 black = 0, white = 0xffff, red = 0xf800, green = 0x07e0, blue = 0x001f;
}
//------------------------------------------------------------------------------------------------
namespace display
{
template <class A, class B>
__inline constexpr bool same = false;
//------------------------------------------------------------------------------------------------
template <class A>
__inline constexpr bool same <A, A> = true;
//------------------------------------------------------------------------------------------------
/** Fixed-size controllers specialize this mapping for their other built-in W x H settings. */
template <uint16_t W, uint16_t H, class Default>
struct Default_panel
{
    static_assert(W && H, "Display width W and height H must both be positive pixel counts");
    static_assert(!W || !H || (W == Default :: width && H == Default :: height),
                  "Unsupported W x H for the built-in settings. Check the controller's sizes at 0 degrees");
    using type = Default;
};
//------------------------------------------------------------------------------------------------
// Controllers with dimension limits report the failing axis before any dependent checks.
template <class Panel>
__inline constexpr bool panel_size_valid = true;
//------------------------------------------------------------------------------------------------
/** W and H specify visible pixels at 0 degrees, even if the display starts rotated. */
template <uint16_t W, uint16_t H, class Panel, class Default>
struct Panel_size
{
    static_assert(!panel_size_valid <Panel> ||
                      (W && H && W == Panel :: width && H == Panel :: height),
                  "Display W and H must match the explicit panel dimensions at 0 degrees");
    using type = Panel;
};
//------------------------------------------------------------------------------------------------
/** Only use the built-in size mapping when the caller omits the panel override. */
template <uint16_t W, uint16_t H, class Default>
struct Panel_size <W, H, void, Default> : Default_panel <W, H, Default>
{
};
//------------------------------------------------------------------------------------------------
template <uint16_t W, uint16_t H, class Panel, class Default = void>
using Sized_panel = typename Panel_size <W, H, Panel, Default> :: type;

__inline void wait_ms(uint8_t ms)
{
    while(ms--)
        mdelay(1);
}
} // namespace display
//------------------------------------------------------------------------------------------------
#endif
