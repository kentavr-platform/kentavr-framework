# ST7735S

> [!WARNING]
> Not tested in hardware yet

Color TFT over SPI. Select 128×160, 128×128 or 80×160 to match the visible area and the controller memory offsets.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_ST7735S <W, H, Bus, CS, DC, Reset, Panel>` |

Set `W` and `H` to the visible width and height in pixels at 0°. Built-in sizes are 128×160, 128×128, 80×160. An optional `Panel` override must use the same dimensions.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

Available profiles include `ST7735S_128x160`, `ST7735S_128x128`, `ST7735S_80x160`.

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
static Display_ST7735S <128, 160, SPI0, D4, D6, D7> panel;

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

132×162 RAM, BGR. The green-tab 128×160 profile uses (2,1) and (1,2) alternately. The 128×128 profile uses (2,3), (3,2), (2,1), (1,2) in rotation order. The inverted 80×160 variant uses (26,1) and (1,26). Different tab variants may change color order, polarity and offsets.

## Interface and pixel format

The driver sends each RGB565 pixel over SPI, high byte first.

## Limits

Writes are synchronous and cannot detect a missing panel. Redraw after sleep or rotation. A full clear blocks the caller. Use strips to bound each update.

## Memory and test status

ATmega1284P, 20 MHz, AVR-GCC 7.3.0, C++17, `-O1`, section garbage collection.
Flash and SRAM figures are for a minimal application linked with the HAL, startup code and interrupt handlers. Static SRAM includes data and BSS. Stack space is separate.

| Build | Bus | Flash | Static SRAM | Compilation | Protocol | Hardware |
|---|---|---:|---:|---|---|---|
| `ST7735S_128x160` | SPI | 3776 | 89 | compile-tested | protocol-tested | hardware not tested |
| `ST7735S_128x128` | SPI | 3678 | 89 | compile-tested | protocol-tested | hardware not tested |
| `ST7735S_80x160` | SPI | 3904 | 89 | compile-tested | protocol-tested | hardware not tested |

## Device documentation

[ST7735S V1.1](https://cdn.sparkfun.com/assets/9/0/2/5/8/ST7735S_v1.1.pdf) and [module offsets](https://github.com/adafruit/Adafruit-ST7735-Library/blob/master/Adafruit_ST7735.cpp). Controller commands follow the linked specification. Values for analog tuning and offsets apply to the stated profile and still require physical verification.
