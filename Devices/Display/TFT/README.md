# Color TFT

Select a display type such as `Display_ST7796 <320, 480, SPI0, D4, D6, D7>`. Configure SPI before calling `init()`. All profiles expose the [drawing API](../Graphics/README.md), inversion, display enable, sleep and four rotations. [Transport rules](../Transport/README.md) apply to the entire operation.

## Panels

- [ST7796](ST7796/README.md) for native sizes up to 320×480
- [ILI9341](ILI9341/README.md) for 240×320
- [ILI9488](ILI9488/README.md) for 320×480
- [NV3007](NV3007/README.md) for 168×428
- [ST7735S](ST7735S/README.md) for 128×160, 128×128, 80×160
- [ST7789](ST7789/README.md) for 240×240, 172×320, 135×240
- [ST7789V](ST7789V/README.md) for 240×320
- [GC9A01](GC9A01/README.md) for 240×240 round

## Protocol

The backend sets inclusive CASET and RASET ranges and keeps CS active across RAMWR and data. A pixel, horizontal span, vertical span or solid box uses the same constant-color window path. Opaque bitmaps and glyphs stream one clipped rectangle. Transparent masks send foreground runs. No readback is needed.

RGB565 is numeric in the application and high byte first on SPI. ILI9488 expands five-bit red and blue with `(v << 1) | (v >> 4)`, keeps the six green bits and left-aligns all three components. White becomes FC FC FC. MADCTL handles RGB/BGR. A 48-byte staging block holds 24 RGB565 or 16 RGB666 pixels. Full transfer counts use 32-bit arithmetic. `flush()` reports completion immediately after successful initialization.

## Profiles

`display :: Tft_profile` describes native and visible dimensions, scan and offset constants for each rotation, inversion, format and DCS command numbers. Each Flash setup record is command, payload count, settling delay in milliseconds, then payload. The length comes from the array. Arguments are limited to the staging block. The backend performs reset, wake, format selection, rotation, inversion, initial black fill and display enable. Controllers needing a private register bank before wake set `wake_first = false`. Use the source and limitations in the relevant panel README before changing analog settings.
