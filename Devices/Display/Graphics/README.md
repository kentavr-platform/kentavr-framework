# Drawing API

The same `Graphics <Target>` implements TFT and buffered monochrome rendering. Call methods on the display itself or the canvas passed to `render_pages`. Use `Colors :: black`, `white`, `red`, `green`, `blue` in the `Colors` namespace, or `rgb565(255, 128, 0)`. Monochrome uses `MonoColor :: off` and `MonoColor :: on`.

| Call | Meaning |
|---|---|
| `panel.width()`, `panel.height()` | Current logical dimensions |
| `panel.set_clip_rect(-2, 4, 20, 10)`, `panel.reset_clip_rect()` | Replace the clip with its intersection with the screen, or restore the screen |
| `panel.clear(c)` | Entire canvas regardless of clip |
| `panel.draw_pixel(5, 6, c)` | One pixel |
| `panel.draw_hline(5, 6, 12, c)`, `panel.draw_vline(5, 6, 12, c)` | Length in pixels |
| `panel.draw_line(-3, 5, 20, 10, c)` | Endpoints included, visible samples evaluated on the major axis |
| `panel.draw_rect(5, 6, 12, 4, c)`, `panel.fill_rect(5, 6, 12, 4, c)` | Interior one-pixel border or solid fill |
| `panel.draw_circle(10, 10, 5, c)`, `panel.fill_circle(10, 10, 5, c)` | Center and radius, integer nearest outline or disk |
| `panel.draw_triangle(0, 0, 8, 4, 0, 8, c)`, `panel.fill_triangle(0, 0, 8, 4, 0, 8, c)` | Three vertices, solid spans include the top and left edges and exclude the bottom and right |
| `panel.draw_bitmap(0, 0, image)` | Opaque RGB565 on TFT |
| `panel.draw_bitmap(0, 0, mask, c, &bg)` | Mask with explicit background. Omit the pointer for transparent runs |
| `panel.draw_char(0, 0, f, 'A', c)`, `panel.draw_text(0, 0, f, "A", c)`, `panel.measure_text(f, "A")` | [Font and layout contract](../Fonts/README.md) |
| `panel.flush()` | Synchronous completion on TFT and Direct, dirty transfer on Frame, unavailable on Page |

Coordinates are signed 16-bit integers relative to the upper left. X increases rightward and Y downward. Width and height are unsigned 16-bit counts. Rectangles cover `[x,x+w) × [y,y+h)`. Clipping is performed before device addressing. Empty or fully clipped valid requests succeed without writes. A zero-radius circle is a point. Collinear filled triangles become lines. All drawing calls return `ResultCode`.

## Images

```cpp
const uint16_t pixels[] = {Colors :: red, Colors :: green, Colors :: blue, Colors :: white};
Bitmap image{pixels, 2, 2, 4, Bitmap :: rgb};
static const uint8_t icon[] PROGMEM = {0x40, 0xe0, 0x40};
Bitmap mask{flash_resource(icon), 3, 3, 1, Bitmap :: mask};
```

The fields are source, width, height, byte stride and format. `Bitmap :: rgb` uses numeric little-endian RGB565 elements. `Bitmap :: mask` uses MSB-first rows, padded to a byte. A nonempty image needs at least `(height-1)*stride + row_bytes` readable bytes. The driver validates format, pointer, minimum stride and 32-bit extent arithmetic. The caller supplies contiguous storage in the selected address space. Split large assets into row tiles when the compiler limits object size. Clipping preserves the source stride. Mono targets accept masks. [Direct](../Mono/README.md) uses its own native layout.
