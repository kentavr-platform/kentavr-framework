# ST7565

> [!WARNING]
> Not tested in hardware yet

128×64 monochrome LCD over four-wire SPI. The default profile uses the DOGM128 panel settings. Check the bias and contrast settings for your glass.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_ST7565 <W, H, Bus, CS, DC, Reset, Mode, Panel>` |

Set `W` and `H` to the visible width and height in pixels at 0°. The built-in size is 128×64. An optional `Panel` override must use the same dimensions.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

`Mode` selects the [image buffer](../../Mono/README.md). Use `MonoMode :: Frame` (default) for incremental updates, `MonoMode :: Page` to save SRAM, or `MonoMode :: Direct` for aligned text and icons.

The default profile is `ST7565_DOGM128`.

## Wiring

| Module | ATmega1284P example |
|---|---|
| GND | Common ground |
| VCC and logic supply | Follow the module schematic |
| RESET active low | PD7 |
| SPI clock and serial input | PB7 SCK and PB5 MOSI |
| SPI CS and D/C | PD4 and PD6 |

Check the supply and logic levels separately. A regulator on the module does not establish the voltage tolerance of its signal pins. Use level translation where required.

## Initialization and drawing

The default mode is Frame. Drawing changes the image in SRAM. Call `flush()` to send the modified regions. Configure the [bus](../../Transport/README.md) before calling `panel.init()`.

### SPI

Set `ENABLE_SPI0(0);` in `config.h`. The example uses mode 0, MSB first, with a separate D/C pin and a requested clock of 5 MHz.

```cpp
static Display_ST7565 <128, 64, SPI0, D4, D6, D7> panel;

void main(Reset_source)
{
    GPIO <D4> :: set_mode(OUTPUT_HIGH);
    if(SPI0 :: init_master(5000000UL) != OK)
        return;
    if(panel.init() != OK)
        return;
    if(panel.fill_rect(4, 4, 32, 12, MonoColor :: on) != OK)
        return;
    if(panel.flush() != OK)
        return;

    for(;;) {}
}
```

See the [drawing API](../../Graphics/README.md) for bitmap formats, text and clipping.

## Profiles and offsets

DOGM128-style ST7565R glass with column offset zero, A1/C0 scan, 1/9 bias, fourfold booster, resistor setting 7 and initial electronic volume 24. Confirm the specific glass, booster capacitors and bias network before applying these settings.

## Interface and pixel format

Each SPI data byte encodes eight vertical pixels, with bit zero at the top.

## Limits

Frame and Page support all four rotations. Direct requires full native page bytes. See [buffer contracts](../../Mono/README.md). Contrast is 0–63. Sleep uses AE A5 and wake uses A4 AF.

## Memory and test status

ATmega1284P, 20 MHz, AVR-GCC 7.3.0, C++17, `-O1`, section garbage collection.
Flash and SRAM figures are for a minimal application linked with the HAL, startup code and interrupt handlers in Frame mode. Static SRAM includes data and BSS. Stack space is separate.

| Build | Bus | Flash | Static SRAM | Compilation | Protocol | Hardware |
|---|---|---:|---:|---|---|---|
| `ST7565` | SPI | 3692 | 1077 | compile-tested | protocol-tested | hardware not tested |

## Device documentation

[ST7565R datasheet](https://www.lcd-module.de/eng/pdf/zubehoer/st7565r.pdf), [DOGM128 module](https://www.displayvisions.us/fileadmin/pdf/grafik/dogm128.pdf) and [DOGM128 reference](https://github.com/olikraus/u8g2/blob/master/csrc/u8x8_d_st7565.c). Controller commands follow the linked specification. Values for analog tuning and offsets apply to the stated profile and still require physical verification.
