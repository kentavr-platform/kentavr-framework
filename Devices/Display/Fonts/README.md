# Fonts and program memory

Include `KentAVR/Devices/Display/Fonts/font5x7.h` for the supplied font. The 810 bytes are original KentAVR glyphs under the [framework license](../../../LICENSE). The table contains ASCII 32–126, Russian А–Я and а–я, Ё, ё and ° in that order. Each glyph contains five vertical columns, bit zero at the top. The fallback is a question mark.

```cpp
auto f = font5x7();
auto size = panel.measure_text(f, _far_flash("Температура"));
auto result = panel.draw_text(0, 0, f, _far_flash("25 °C"), Colors :: white, &Colors :: black);
```

X is the pen position. Y is the top of the line. An opaque draw covers the advance cell and the glyph bounding box, including overhang. Omit the background pointer for transparent foreground spans. Clear a fixed field before replacing a longer string. The six-pixel advance includes a blank column. Line height is eight and baseline is seven. A newline advances a line, CR is ignored and a tab advances one space. Invalid and truncated UTF-8 produce fallback glyphs. Decoding consumes the invalid prefix and leaves the next non-continuation byte for the next iteration.

`measure_text` returns the maximum advance including trailing spaces, total line height including an empty final line, and the union of nonempty glyph rectangles (left, top, exclusive right and bottom). Fixed glyphs include any blank margins within their five columns. Measurement uses the same lookup, decoding and advances as drawing.

## Proportional font storage

Use `Font f{flash_resource(table), baseline, line_height, 0, count};`. The table starts with `count` 13-byte records. The first is the fallback. Each holds a little-endian 32-bit codepoint, a 32-bit byte offset from the same table base, byte width, height and advance, then signed byte X and Y offsets from the pen and baseline. Follow the records with MSB-first, byte-aligned bitmap rows. Supply a valid immutable table. The font has no embedded near pointers. The nonzero column format is reserved for the bundled 5×7 layout.

## Flash API

Use `_flash("Text")` for a string that fits entirely below 64 KiB. Use `_far_flash("Text")` when the linker may place the string higher. Both forms work with `draw_text()` and `measure_text()`.

`flash_resource(symbol)` accepts a static program-memory symbol. `read(offset)`, `read_word(offset)` and `read_dword(offset)` use byte offsets. The explicit `_far_flash("...")` form works on classic ELPM targets above 64 KiB and uses near access on smaller targets. The AVR implementation restores RAMPZ after each read, including when a reader runs in an ISR. Independent hand-written ISRs that change RAMPZ must preserve it. Check the ELF for actual addresses.

`FlashStringWrapper` stores a near address. A plain `const char *` selects RAM. Terminate each string with a zero byte. AVR Dx mapped Flash requires separate toolchain validation.
