# ST7789

> [!WARNING]
> Not tested in hardware yet

Color TFT over SPI. The driver selects the address offsets for 240×240, 172×320 or 135×240 panels from the native dimensions.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_ST7789 <W, H, Bus, CS, DC, Reset, Panel>` |

Set `W` and `H` to the visible width and height in pixels at 0°. Built-in sizes are 240×240, 172×320, 135×240. An optional `Panel` override must use the same dimensions.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

Available profiles include `ST7789_240x240`, `ST7789_172x320`, `ST7789_135x240`.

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

Each drawing call writes to the panel immediately. No `flush()` call is required. Configure the [bus](../../Transport/README.md) before calling `panel.init()`.

### SPI

Set `ENABLE_SPI0(0);` in `config.h`. The example uses mode 0, MSB first, with a separate D/C pin and a requested clock of 5 MHz.

```cpp
static Display_ST7789 <240, 240, SPI0, D4, D6, D7> panel;

void main(Reset_source)
{
    GPIO <D4> :: set_mode(OUTPUT_HIGH);
    if(SPI0 :: init_master(5000000UL) != OK)
        return;
    if(panel.init() != OK)
        return;
    if(panel.fill_rect(4, 4, 32, 12, Colors :: red) != OK)
        return;

    for(;;) {}
}
```

See the [drawing API](../../Graphics/README.md) for bitmap formats, text and clipping.

## Profiles and offsets

240×320 RAM, RGB, inversion. Offsets in 0°, 90°, 180°, 270° order are (0,0), (0,0), (0,80), (80,0) for 240×240 and (52,40), (40,53), (53,40), (40,52) for 135×240. The centered 172×320 profile alternates (34,0) and (0,34). Confirm the active RAM window for your panel.

## Interface and pixel format

The driver sends each RGB565 pixel over SPI, high byte first.

## Limits

Writes are synchronous and cannot detect a missing panel. Redraw after sleep or rotation. A full clear blocks the caller. Use strips to bound each update.

## Memory and test status

ATmega1284P, 20 MHz, AVR-GCC 7.3.0, C++17, `-O1`, section garbage collection.
Flash and SRAM figures are for a minimal application linked with the HAL, startup code and interrupt handlers. Static SRAM includes data and BSS. Stack space is separate.

| Build | Bus | Flash | Static SRAM | Compilation | Protocol | Hardware |
|---|---|---:|---:|---|---|---|
| `ST7789_240x240` | SPI | 3648 | 89 | compile-tested | protocol-tested | hardware not tested |
| `ST7789_172x320` | SPI | 3882 | 89 | compile-tested | protocol-tested | hardware not tested |
| `ST7789_135x240` | SPI | 3786 | 89 | compile-tested | protocol-tested | hardware not tested |

## Device documentation

[Sitronix ST7789 command specification](https://www.ujlight.com.tw/uploadfiles/862/IC-Controller-Datasheet/st7789.pdf) and [module orientation reference](https://github.com/russhughes/st7789_mpy/blob/master/st7789/st7789.c). Controller commands follow the linked specification. Values for analog tuning and offsets apply to the stated profile and still require physical verification.
