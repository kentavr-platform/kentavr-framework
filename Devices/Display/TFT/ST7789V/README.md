# ST7789V

> [!WARNING]
> Not tested in hardware yet

240×320 color TFT over SPI. Use the full native dimensions even when drawing in landscape.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_ST7789V <W, H, Bus, CS, DC, Reset, Panel>` |

Set `W` and `H` to the visible width and height in pixels at 0°. The built-in size is 240×320. An optional `Panel` override must use the same dimensions.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

The default profile is `ST7789V_panel`.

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
static Display_ST7789V <240, 320, SPI0, D4, D6, D7> panel;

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

Full 240×320 RAM at (0,0), RGB and inversion. Uses the shared DCS write protocol. This profile selects VCOM 1Fh and a full-height window. The ST7789 profiles use 19h and cropped windows. These tuning choices are panel-specific.

## Interface and pixel format

The driver sends each RGB565 pixel over SPI, high byte first.

## Limits

Writes are synchronous and cannot detect a missing panel. Redraw after sleep or rotation. A full clear blocks the caller. Use strips to bound each update.

## Memory and test status

ATmega1284P, 20 MHz, AVR-GCC 7.3.0, C++17, `-O1`, section garbage collection.
Flash and SRAM figures are for a minimal application linked with the HAL, startup code and interrupt handlers. Static SRAM includes data and BSS. Stack space is separate.

| Build | Bus | Flash | Static SRAM | Compilation | Protocol | Hardware |
|---|---|---:|---:|---|---|---|
| `ST7789V` | SPI | 3690 | 89 | compile-tested | protocol-tested | hardware not tested |

## Device documentation

[ST7789V V1.0, MADCTL, COLMOD and power control](https://dl.espressif.com/dl/schematics/ST7789V_SPEC_V1.0.pdf). Controller commands follow the linked specification. Values for analog tuning and offsets apply to the stated profile and still require physical verification.
