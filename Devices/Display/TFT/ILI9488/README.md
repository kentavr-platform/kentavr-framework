# ILI9488

> [!WARNING]
> Not tested in hardware yet

320×480 color TFT over SPI. Pass RGB565 colors to drawing functions. The driver sends three bytes per pixel in RGB666 format.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_ILI9488 <W, H, Bus, CS, DC, Reset, Panel>` |

Set `W` and `H` to the visible width and height in pixels at 0°. The built-in size is 320×480. An optional `Panel` override must use the same dimensions.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

The default profile is `ILI9488_panel`.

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
static Display_ILI9488 <320, 480, SPI0, D4, D6, D7> panel;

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

Full native window at (0,0), BGR. The serial profile uses PIXSET 66h and three bytes per pixel. A full fill carries 460800 data bytes. The profile supplies C0/C1/C5 power settings and F7 adjustment. Check VCOM and analog tuning against the module.

## Interface and pixel format

The driver expands RGB565 colors to RGB666 and left-aligns each six-bit component in its own byte.

## Limits

Writes are synchronous and cannot detect a missing panel. Redraw after sleep or rotation. A full clear blocks the caller. Use strips to bound each update.

## Memory and test status

ATmega1284P, 20 MHz, AVR-GCC 7.3.0, C++17, `-O1`, section garbage collection.
Flash and SRAM figures are for a minimal application linked with the HAL, startup code and interrupt handlers. Static SRAM includes data and BSS. Stack space is separate.

| Build | Bus | Flash | Static SRAM | Compilation | Protocol | Hardware |
|---|---|---:|---:|---|---|---|
| `ILI9488` | SPI | 3814 | 89 | compile-tested | protocol-tested | hardware not tested |

## Device documentation

[ILI9488 V1.00, serial interface and PIXSET](https://files.waveshare.com/upload/2/2d/ILI9488_Data_Sheet.pdf). Controller commands follow the linked specification. Values for analog tuning and offsets apply to the stated profile and still require physical verification.
