# Displays and graphics

KentAVR draws text, bitmaps and geometric shapes on color TFTs and monochrome OLEDs and LCDs. The display type determines how pixels reach the screen and how much SRAM the application needs.

| Display | How to update the screen | Image storage in SRAM |
|---|---|---|
| [Color TFT](TFT/README.md) | Draw directly into controller memory over SPI | 48-byte transfer buffer |
| [Monochrome Frame](Mono/README.md#frame) | Draw into a local image, then call `flush()` to send changed regions | 1,024 bytes at 128×64 |
| [Monochrome Page](Mono/README.md#page) | Call `render_pages()` to draw the scene in eight-row passes | 128 bytes at 128×64 |
| [Monochrome Direct](Mono/README.md#direct) | Write aligned text or complete eight-pixel columns | No image buffer |

The figures exclude object state, bus buffers and stack space. Frame is the default for monochrome displays. Page supports the same drawing primitives with less SRAM. Direct suits fixed text fields and icons aligned to eight-row boundaries.

## Selecting a display

Find the controller and native size in the [driver matrix](#driver-matrix). The first two template arguments are the visible width and height in pixels at **0°**. Keep them in that order even if the application draws in landscape.

```cpp
static Display_ST7796 <320, 480, SPI0, D5, D7, D6> lcd;
```

| Argument | Meaning |
|---|---|
| `320, 480` | Native columns and rows. The ST7796 starts at 90°, so `lcd.width()` is 480 and `lcd.height()` is 320 after initialization. |
| `SPI0` | Hardware SPI peripheral. A [USART in SPI mode](Transport/README.md) is also supported. |
| `D5` | Active-low chip select (CS) |
| `D7` | Command/data select (D/C, RS or A0) |
| `D6` | Active-low hardware reset. Omit it or use `NC` when the module has its own reset circuit. |

For a controller with both interfaces, choose the `_SPI` or `_I2C` type. These two declarations show alternative connections for the same OLED.

```cpp
static Display_SSD1306_SPI <128, 64, SPI0, D5, D7, D6> oled_spi;
static Display_SSD1306_I2C <128, 64, I2C0, D6> oled_i2c(0x3c);
```

I²C takes a seven-bit address in the constructor. The bus and reset pin follow the dimensions. To select a memory mode, put it after reset, using `NC` if the reset pin is absent.

## First drawing on a TFT

This example draws a temperature reading and a bar on an ILI9341. Set `ENABLE_SPI0(0);` in `config.h`. On the ATmega1284P, connect SCK to PB7 and MOSI to PB5. Connect CS to PD5, D/C to PD7 and reset to PD6. The application controls the backlight separately. Check the module's supply and logic levels before connecting it.

The [5×7 font](Fonts/README.md) is an optional resource. Omit its header when drawing only shapes or bitmaps.

```cpp
#include "KentAVR/Devices/Display/Fonts/font5x7.h"

static Display_ILI9341 <240, 320, SPI0, D5, D7, D6> lcd;

void main(Reset_source)
{
    GPIO <D5> :: set_mode(OUTPUT_HIGH);
    auto r = SPI0 :: init_master(5000000UL);
    if(r == OK)
        r = lcd.init();
    if(r == OK)
        r = lcd.set_rotation(90);
    if(r == OK)
        r = lcd.draw_text(8, 8, font5x7(), _far_flash("25 °C"), Colors :: white);
    if(r == OK)
        r = lcd.draw_rect(8, 24, 104, 12, Colors :: white);
    if(r == OK)
        r = lcd.fill_rect(10, 26, 50, 8, Colors :: green);
    if(r != OK)
        return;

    for(;;) {}
}
```

The ILI9341 starts at 240×320. After `set_rotation(90)` the drawing area is 320×240. Each TFT call sends its pixels before returning. A successful SPI write confirms completion on the AVR. A disconnected panel can give the same result.

## First drawing on an I²C OLED

Set `ENABLE_I2C0(32);` in `config.h`. The example uses an SSD1306 at address `0x3c` with reset on D6. Connect SCL and SDA to the I²C peripheral and provide pull-ups to a compatible logic supply.

```cpp
static Display_SSD1306_I2C <128, 64, I2C0, D6> oled(0x3c);

void main(Reset_source)
{
    auto r = I2C0 :: init_master(100000UL);
    if(r != OK)
        return;
    enable_interrupts();

    r = oled.init();
    if(r == OK)
        r = oled.draw_rect(8, 24, 104, 12, MonoColor :: on);
    if(r == OK)
        r = oled.fill_rect(10, 26, 50, 8, MonoColor :: on);
    if(r == OK)
        r = oled.flush();
    if(r != OK)
        return;

    for(;;) {}
}
```

In Frame mode the two drawing calls change the image in SRAM. `flush()` transfers the pending changes. To save 896 bytes of image storage on this panel, use [Page mode](Mono/README.md#page) and draw both shapes inside the same callback.

## Drawing and display control

Coordinates start at the upper left. X increases to the right and Y increases downwards. Width and height are pixel counts. Drawing is clipped to the visible area and the current clipping rectangle. A valid shape entirely outside the clip returns `OK` without a transfer.

| Call | Effect |
|---|---|
| `lcd.clear(Colors :: black)` | Clear the entire drawing area, regardless of the clip |
| `lcd.set_clip_rect(8, 24, 104, 12)` | Restrict subsequent drawing to a rectangle |
| `lcd.reset_clip_rect()` | Restore the whole drawing area |
| `lcd.set_rotation(90)` | Rotate the coordinate system clockwise and reset the clip. Redraw the scene afterwards. |
| `lcd.set_inverted(true)` | Invert the displayed colors without rewriting pixels |
| `lcd.set_display_enabled(false)` | Disable panel output. The backlight has its own control. |
| `lcd.set_sleep(true)`, `lcd.set_sleep(false)` | Enter sleep or wake the controller. Redraw after wake. |
| `oled.set_contrast(24)` | Set monochrome contrast within the controller's range |

The [drawing reference](Graphics/README.md) covers lines, circles, triangles, RGB565 bitmaps, masks and transparent text. See [fonts and UTF-8](Fonts/README.md) for glyph metrics, text measurement and Flash storage. Buffered monochrome displays use `MonoColor :: on` and `MonoColor :: off`. Direct mode supports only the [aligned operations](Mono/README.md#direct) at 0°.

## Driver matrix

The sizes below have built-in settings. Follow the controller link for wiring, supported variants and initialization details. The format column describes the data sent to the panel.

| Controller | Native visible area | Interface | Format |
|---|---|---|---|
| [ST7796](TFT/ST7796/README.md) | Up to 320×480, including 320×320 | SPI | RGB565 |
| [ILI9341](TFT/ILI9341/README.md) | 240×320 | SPI | RGB565 |
| [ILI9488](TFT/ILI9488/README.md) | 320×480 | SPI | RGB666 from RGB565 |
| [NV3007](TFT/NV3007/README.md) | 168×428 | SPI | RGB565 |
| [ST7735S](TFT/ST7735S/README.md) | 128×160, 128×128, 80×160 | SPI | RGB565 |
| [ST7789](TFT/ST7789/README.md) | 240×240, 172×320, 135×240 | SPI | RGB565 |
| [ST7789V](TFT/ST7789V/README.md) | 240×320 | SPI | RGB565 |
| [GC9A01](TFT/GC9A01/README.md) | 240×240 round | SPI | RGB565 |
| [SSD1306](OLED/SSD1306/README.md) | 128×64, 128×32 | SPI and I²C | 1 bit per pixel |
| [SSD1309](OLED/SSD1309/README.md) | 128×64 | SPI and I²C | 1 bit per pixel |
| [SSD1315](OLED/SSD1315/README.md) | 128×64 | SPI and I²C | 1 bit per pixel |
| [SH1106](OLED/SH1106/README.md) | 128×64 | SPI and I²C | 1 bit per pixel |
| [SH1107](OLED/SH1107/README.md) | 128×128, 64×128 | SPI and I²C | 1 bit per pixel |
| [ST7565](LCD/ST7565/README.md) | 128×64 | SPI | 1 bit per pixel |
| [ST7567S](LCD/ST7567S/README.md) | 128×64 | SPI and I²C | 1 bit per pixel |

TFTs accept RGB565 colors. SPI sends the high byte first on RGB565 panels. The ILI9488 driver expands each pixel into three left-aligned six-bit components. On monochrome panels each byte represents eight vertical pixels with bit zero at the top.

## Panel size and orientation

The driver selects settings at compile time. The driver uses the dimensions you supply without querying the panel. For example, `Display_ST7789 <135, 240, SPI0, D5, D7, D6>` selects the offsets for a 135×240 panel. The [ST7796](TFT/ST7796/README.md) computes the scan length and address window from the requested dimensions. Its maximum native height is 480 rows.

Use `set_rotation()` with 0, 90, 180 or 270 degrees. Read `width()` and `height()` after changing orientation. Existing pixels stay in controller memory.

For a panel with different offsets or polarity, derive settings from a matching profile. The following declaration changes only the ST7789 inversion setting.

```cpp
struct MyPanel : ST7789_240x240
{
    static constexpr bool inverted = false;
};

static Display_ST7789 <240, 240, SPI0, D5, D7, D6, MyPanel> lcd;
```

The profile dimensions must match the first two arguments. For TFTs the optional profile follows reset. For monochrome displays it follows the memory mode. I²C also accepts a final packet length, including the control byte, which defaults to 32 bytes. See the [transport settings](Transport/README.md) for bus sharing and read timing.

## Reading and checking IDs

Identification is optional. For an ILI9341, connect SDO to MISO and select a clock suitable for reads. The following function uses the initialized `lcd` from the TFT example.

```cpp
ResultCode identify_display()
{
    auto r = SPI0 :: init_master(1250000UL);
    if(r != OK)
        return r;

    uint32_t id = 0;
    r = lcd.read_id(id);
    if(r == OK)
        r = lcd.check_id(id);

    const auto restore = SPI0 :: init_master(5000000UL);
    return r == OK ? restore : r;
}
```

`read_id(id)` stores the decoded value in a `uint32_t`. `check_id(id)` compares it locally. Neither initialization nor drawing requires a return wire. For shared SDA on the ST7735S and NV3007, [disable the SPI peripheral before reading](Transport/README.md#reading-from-a-display).

| Controller | Read path | Value checked |
|---|---|---|
| [ILI9341](https://robu-prod-media.s3.ap-south-1.amazonaws.com/uploads/2018/02/ILI9341_v1.11.pdf#page=187) | SPI SDO, D3h | Model `0x9341` |
| [ILI9488](https://files.waveshare.com/upload/2/2d/ILI9488_Data_Sheet.pdf#page=262) | SPI SDO, D3h | Model `0x9488` |
| [ST7796](https://files.waveshare.com/wiki/common/ST7796S_Datasheet.pdf#page=233) | SPI SDO, D3h | Model `0x7796` |
| [ST7789](https://www.ujlight.com.tw/uploadfiles/862/IC-Controller-Datasheet/st7789.pdf#page=162), [ST7789V](https://dl.espressif.com/dl/schematics/ST7789V_SPEC_V1.0.pdf#page=162) | SPI SDO, DAh–DCh | Module default `0x858552`, shared by both types |
| [GC9A01](https://cdn-learn.adafruit.com/assets/assets/000/135/078/original/GC9A01A.pdf#page=97) | SPI SDO, DAh–DCh | Module default `0x009A01` |
| [ST7735S](https://cdn.sparkfun.com/assets/9/0/2/5/8/ST7735S_v1.1.pdf#page=109) | Shared SDA, DAh–DCh | ID1 = 7Ch and ID2 bit 7 set. The other 15 bits vary |
| [NV3007](https://admin.osptek.com/uploads/NV_3007_Datasheet_V1_0_20240619_2_8a0a34f8c5.pdf#page=152) | Shared SDA, DAh–DCh | Programmable ID, default `0x300701` |
| [SH1107](https://files.seeedstudio.com/wiki/Grove-OLED-Display-1.12-%28SH1107%29_V3.0/res/SH1107V2.1.pdf#page=40) | I²C status read | Bits 5…0 = 07h. BUSY and display state are ignored |
| [ST7567S](https://insertnewline.com/downloads/53c0505fed6a18bcf2075577f047c50e/ST7567S.pdf#page=40) | SPI SDA_OUT, FCh with A0 low | Bits 3…0 reflect D7…D4 wiring. Use `lcd.check_id(id, expected)` with a known value from 0 to 15 |

`has_id` is a compile-time capability of the selected display and interface. It is false for SSD1306, SSD1309, SSD1315, SH1106, ST7565, SH1107 over SPI and ST7567S over I²C. These combinations return `ERR_BAD_MODE` without a bus transaction. An I²C address or ACK alone cannot identify a controller.

For D3h the driver skips the first two response bytes. The [ILI9341 driver](TFT/ILI9341/README.md#identification) also retries an empty response with indexed reads. The three single-byte commands DAh, DBh and DCh assemble ID1, ID2 and ID3 in that order. A module ID can vary with the panel and cannot uniquely identify the silicon or panel dimensions. Override `expected_id` and, for programmable TFT fields, `id_mask` in a derived panel when the module documentation specifies different values.

A mismatched value gives `ERR_INVALID`. All-zero and all-one TFT IDs give `ERR_NOT_FOUND`. These patterns can result from an undriven input, a missing SDO connection or an unsupported command. ST7567S has no fixed pin ID. Omitting its expected value or passing a value above 15 gives `ERR_BAD_PARAMETER`. See [read wiring and shared SDA](Transport/README.md#reading-from-a-display).

## Handling errors

Construction performs no I/O. Configure the bus before calling `init()`. Initialization resets the controller, applies the panel settings, clears the visible area and enables output. If it fails, correct the cause and repeat `init()` before drawing.

| Result | What to check |
|---|---|
| `ERR_BUSY` | Finish the current bus transaction before starting another operation. |
| `ERR_BAD_MODE` | Check controller initialization, bus mode and interrupt state. I²C and USART SPI require global interrupts. In Page mode draw inside `render_pages()`. |
| `ERR_BAD_PARAMETER` | Check rotation, image format, stride and mode-specific alignment. |
| `ERR_NOT_FOUND` | For I²C check the seven-bit address and wiring. For TFT identification check the return signal and read clock. |
| `ERR_REJECTED` or `ERR_ABORTED` | The I²C device rejected the first or a later data byte. Check the [transfer contract](Transport/README.md). |

A failed transfer can leave a partly updated screen. Retry the affected rectangle, call `flush()` again in Frame mode, or restart `render_pages()` in Page mode. If a configuration command failed partway through, reinitialize the display.

## Adding a controller

Keep the public display type, panel settings and wiring notes together under [TFT](TFT/README.md), [OLED](OLED/README.md) or [LCD](LCD/README.md). Reuse a backend when its commands match the controller. Check the initialization sequence, pixel order, all four rotations and the first and last visible pixels. Record the bus, memory use and hardware results for each supported configuration.
