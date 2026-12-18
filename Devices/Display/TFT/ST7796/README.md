# ST7796

Color TFT over SPI, up to 320×480 native pixels. The driver starts in landscape and sets the scan length from the native height.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_ST7796 <W, H, Bus, CS, DC, Reset, Panel>` |

Set `W` to 1–320 columns and `H` to 1–480 rows at 0°. Both values are required. The driver computes the scan length and address window at compile time. Leave `Panel` out for the standard mapping.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

`ST7796_panel <W, H>` assumes the panel starts at the first source and gate outputs. Mirrored axes use the full 320×480 GRAM for addressing. For different wiring or analog settings, derive a profile from `ST7796_panel <W, H>` and override the relevant constants.

## Wiring

| Module | ATmega1284P example |
|---|---|
| GND | Common ground |
| VCC and logic supply | Follow the module schematic |
| RESET active low | PD6 |
| SPI clock and serial input | PB7 SCK and PB5 MOSI |
| SPI CS and D/C | PD5 and PD7 |
| SDO for optional ID reads | PB6 MISO |

Check the supply and logic levels separately. A regulator on the module does not establish the voltage tolerance of its signal pins. Use level translation where required.

## Initialization and drawing

Each drawing call writes to the panel immediately. No `flush()` call is required. Configure the [bus](../../Transport/README.md) before calling `panel.init()`.

### SPI

Set `ENABLE_SPI0(0);` in `config.h`. The example uses mode 0, MSB first, with a separate D/C pin and a requested clock of 5 MHz.

```cpp
static Display_ST7796 <320, 480, SPI0, D5, D7, D6> panel;

void main(Reset_source)
{
    GPIO <D5> :: set_mode(OUTPUT_HIGH);
    if(SPI0 :: init_master(5000000UL) != OK)
        return;
    if(panel.init() != OK)
        return;
    if(panel.fill_rect(4, 4, 32, 12, COLORS :: red) != OK)
        return;

    for(;;) {}
}
```

See the [drawing API](../../Graphics/README.md) for bitmap formats, text and clipping.

## Native dimensions and register values

```cpp
static Display_ST7796 <320, 480, SPI0, D5, D7, D6> landscape;
static Display_ST7796 <320, 320, SPI0, D5, D7, D6> square;
```

These declarations are alternatives for the same wiring. Both start at 90°. The ST7796S driver sets the scan length from the native height before clearing the screen. The clear writes the full visible window through CASET and RASET. Every later draw sets its own window.

| Native pixels | DFC (0xB6) | First CASET (0x2A) | First RASET (0x2B) |
|---|---|---|---|
| 320×480 | 80 02 3B | 0…479 | 0…319 |
| 320×320 | 80 02 27 | 0…319 | 0…319 |

DFC sets the number of driven rows in groups of eight. Integer division gives `NL = (H - 1) / 8`, rounding the scan length up to cover all rows. The write window remains exactly W×H before rotation. The chip has no separate physical width setting. See [ST7796S DFC, pp. 218–221](https://files.waveshare.com/wiki/common/ST7796S_Datasheet.pdf#page=218) and [GRAM mapping, pp. 242–244](https://files.waveshare.com/wiki/common/ST7796S_Datasheet.pdf#page=242).

## Profiles and offsets

The driver starts at 90° with BGR color order and inversion enabled. For a native 320×480 panel, the visible area starts at (0, 0) in all four orientations. The touch interface and backlight are separate.

## Interface and pixel format

The driver sends each RGB565 pixel over SPI, high byte first.

## Limits

Writes are synchronous and cannot detect a missing panel. Redraw after sleep or rotation. A full clear blocks the caller. Use strips to bound each update.

## Memory and test status

ATmega1284P, 20 MHz, AVR-GCC 7.3.0, C++17, `-O1`, section garbage collection.
Flash and SRAM figures are for a minimal application linked with the HAL, startup code and interrupt handlers. Static SRAM includes data and BSS. Stack space is separate.

| Build | Bus | Flash | Static SRAM | Compilation | Protocol | Hardware |
|---|---|---:|---:|---|---|---|
| `ST7796` | SPI | 3692 | 87 | compile-tested | protocol-tested | bench passed with explicit DFC |
| `ST7796_320x320` | SPI | 3656 | 87 | compile-tested | protocol-tested | hardware not tested |

## Device documentation

Controller commands follow the [ST7796S datasheet](https://files.waveshare.com/wiki/common/ST7796S_Datasheet.pdf). The F0 unlock and lock sequences, power settings, VCOM and gamma curves come from LCDWiki’s `ST7796_Init.txt`. Verify these settings and the offsets on your panel.
