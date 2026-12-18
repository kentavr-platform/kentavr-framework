# Monochrome display memory

`Display_SSD1306_I2C <128, 64, I2C0, NC, MonoMode :: Frame> panel(0x3c);` selects a 128×64 I²C instance. For SPI use `Display_SSD1306_SPI <128, 64, SPI0, D4, D6, D7> panel;`. A byte is a native column of eight pixels, bit zero at the top. Each instance owns its storage. Controllers map physical page and column through their profile.

| Mode | 128×32 | 128×64 | 64×128 | 128×128 |
|---|---:|---:|---:|---:|
| Direct | 0 | 0 | 0 | 0 |
| Page | 128 | 128 | 64 | 128 |
| Frame | 512 | 1024 | 1024 | 2048 |

These are image bytes. Object metadata, stack and packet staging are separate. The supplied native heights are multiples of eight.

### Frame

Drawing edits `page * width + x` in SRAM. Each page tracks a conservative half-open dirty column range. Initialization clears the display and marks the entire buffer dirty. Call `panel.flush()` to send pending ranges. Only successfully sent pages become clean. A failed range can be sent again. A clean flush sends nothing. Rotation changes the mapping and preserves native bytes. Clear and redraw when changing orientation.

### Page

```cpp
const uint8_t sample = 25;
auto result = panel.render_pages([sample](auto &page) {
    return page.fill_rect(0, 0, sample, 9, MonoColor :: on);
}, MonoColor :: off);
```

The renderer receives full logical coordinates and returns a ResultCode. It runs once per eight physical rows, including at 90° and 270°. Capture stable data before starting. Each pass restores the original clip and fills the page with the background. Render every item needed in that page. Avoid application side effects and I/O in the callback. Errors end the cycle. Retry starts at page zero. Drawing outside the callback, rotation during replay and standalone flush return `ERR_BAD_MODE`.

### Direct

`panel.draw_bitmap(0, 8, 16, 8, bytes)` replaces 16 complete native bytes. Use page-major storage with no padding. Y and height must be multiples of eight and the entire image must fit. `panel.draw_text(0, 0, font5x7(), "AVR")` replaces complete six-column cells, including spaces, on one page. The driver validates alignment and line length before sending. Newlines and tabs are unsupported. Only rotation zero is allowed. Clear and writes are synchronous. There is no read-modify-write or hidden frame storage.
