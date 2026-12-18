# ILI9341

240×320 color TFT over SPI. Draw in RGB565 and call `set_rotation(90)` for a 320×240 landscape view. Connect SDO to MISO for optional controller identification.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_ILI9341 <W, H, Bus, CS, DC, Reset, Panel>` |

Set `W` and `H` to the visible width and height in pixels at 0°. The built-in size is 240×320. An optional `Panel` override must use the same dimensions.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

The default profile is `ILI9341_panel`.

## Wiring

| Module | ATmega1284P example |
|---|---|
| GND | Common ground |
| VCC and logic supply | Follow the module schematic |
| RESET active low | PD6 |
| SPI clock and serial input | PB7 SCK and PB5 MOSI |
| SDO for ID and status reads | PB6 MISO |
| SPI CS and D/C | PD5 and PD7 |

Check the supply and logic levels separately. A regulator on the module does not establish the voltage tolerance of its signal pins. Use level translation where required.

## Initialization and drawing

Each drawing call writes to the panel immediately. No `flush()` call is required. Configure the [bus](../../Transport/README.md) before calling `panel.init()`.

### SPI

Set `ENABLE_SPI0(0);` in `config.h`. The example uses mode 0, MSB first, with a separate D/C pin and a requested clock of 5 MHz.

```cpp
static Display_ILI9341 <240, 320, SPI0, D5, D7, D6> panel;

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

## Identification

After initialization, [read and check the ID](../../README.md#reading-and-checking-ids) with SDO connected. RDID4 (D3h) returns a dummy byte, revision and model bytes 93h and 41h. This extended command depends on EXTC. The module-specific DAh–DCh values can differ from the model code. On SPI, 0Ah, 0Bh and 0Ch each return one byte for power mode, address mode and pixel format respectively.

Some units return zero for sequential D3h reads even when other registers respond. If the two model bytes are 0000h or FFFFh, `read_id()` retries them individually using D9h with 12h and 13h, each followed by a one-byte D3h read. This undocumented index command is specific to the ILI9341 profile. See [indexed reads in Adafruit ILI9341](https://github.com/adafruit/Adafruit_ILI9341/blob/master/Adafruit_ILI9341.cpp#L320-L323) and [a sequential versus indexed trace](https://github.com/ropg/spi_lcd_read). A blank ID alone does not establish that the panel is missing.

## Profiles and offsets

Full native window at (0,0), BGR, normal polarity. The driver programs power controls CF/CB and C0/C1, power sequencing ED, pump ratio F7, driver timing E8/EA and VCOM C5/C7 before leaving sleep. It sets B1 to `00 18`, B6 to `08 82 27 00` and selects gamma curve 1. After SLPOUT it waits 120 ms, sets the orientation and clears the full screen before DISPON. Check VCOM and polarity on the actual glass.

## Interface and pixel format

The driver sends each RGB565 pixel over SPI, high byte first.

## Limits

Writes are synchronous and cannot detect a missing panel. Redraw after sleep or rotation. A full clear blocks the caller. Use strips to bound each update.

## Memory and test status

ATmega1284P, 20 MHz, AVR-GCC 7.3.0, C++17, `-O1`, section garbage collection.
Flash and SRAM figures are for a minimal application linked with the HAL, startup code and interrupt handlers. Static SRAM includes data and BSS. Stack space is separate.

| Build | Bus | Flash | Static SRAM | Compilation | Protocol | Hardware |
|---|---|---:|---:|---|---|---|
| `ILI9341` | SPI | 3674 | 87 | compile-tested | protocol-tested | bench tested at 240×320 |

## Device documentation

[ILI9341 V1.11, registers 2Ah–3Ah and power control](https://robu-prod-media.s3.ap-south-1.amazonaws.com/uploads/2018/02/ILI9341_v1.11.pdf). See also [extended commands, pp. 195–201](https://robu-prod-media.s3.ap-south-1.amazonaws.com/uploads/2018/02/ILI9341_v1.11.pdf#page=195) and the [Linux ILI9341 driver](https://github.com/torvalds/linux/blob/master/drivers/gpu/drm/tiny/ili9341.c) for the power and timing values. Values for analog tuning and offsets apply to the stated profile and still require physical verification.
