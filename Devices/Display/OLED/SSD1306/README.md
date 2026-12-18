# SSD1306

> [!WARNING]
> Not tested in hardware yet

128×64 or 128×32 monochrome OLED over SPI or I²C. The height selects the multiplex ratio and COM pin configuration. Both sizes use the internal charge pump by default.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_SSD1306_SPI <W, H, Bus, CS, DC, Reset, Mode, Panel>` |
| I²C | `Display_SSD1306_I2C <W, H, Bus, Reset, Mode, Panel, Packet>` |

Set `W` and `H` to the visible width and height in pixels at 0°. Built-in sizes are 128×64, 128×32. An optional `Panel` override must use the same dimensions.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

Pass the seven-bit I²C address to the constructor. `Packet` limits each I²C transfer to 32 bytes by default, including the control byte.

`Mode` selects the [image buffer](../../Mono/README.md). Use `MonoMode :: Frame` (default) for incremental updates, `MonoMode :: Page` to save SRAM, or `MonoMode :: Direct` for aligned text and icons.

The two defaults are `SSD1306_128x64` and `SSD1306_128x32`. For a 128×64 module with an external supply, pass `SSD1306_external` explicitly, as in `Display_SSD1306_I2C <128, 64, I2C0, NC, MonoMode :: Frame, SSD1306_external> panel(0x3c);`.

## Wiring

| Module | ATmega1284P example |
|---|---|
| GND | Common ground |
| VCC and logic supply | Follow the module schematic |
| RESET active low | PD7 |
| SPI clock and serial input | PB7 SCK and PB5 MOSI |
| SPI CS and D/C | PD4 and PD6 |
| I²C SCL and SDA | PC0 and PC1 with pull-ups to a compatible logic rail |

Check the supply and logic levels separately. A regulator on the module does not establish the voltage tolerance of its signal pins. Use level translation where required.

## Initialization and drawing

Choose the example for the interface selected on the module. The default mode is Frame. Drawing changes the image in SRAM. Call `flush()` to send the modified regions. Configure the [bus](../../Transport/README.md) before calling `panel.init()`.

### SPI

Set `ENABLE_SPI0(0);` in `config.h`. The example uses mode 0, MSB first, with a separate D/C pin and a requested clock of 5 MHz.

```cpp
static Display_SSD1306_SPI <128, 64, SPI0, D4, D6, D7> panel;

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

### I²C

Set `ENABLE_I2C0(32);` in `config.h`. The example requests 100 kHz. Enable global interrupts before initializing the display and match the constructor address to the module wiring.

```cpp
static Display_SSD1306_I2C <128, 64, I2C0, D7> panel(0x3c);

void main(Reset_source)
{
    if(I2C0 :: init_master(100000UL) != OK)
        return;
    enable_interrupts();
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

Page mode 20 02, column offset zero. The 64-row and 32-row profiles set different multiplex and COM pin configurations. Both enable the internal charge pump with 8D 14. SSD1306_external is the 64-row external VCC variant with 8D 10 and a different precharge setting. Select the supply before calling init().

## Interface and pixel format

On both buses each byte encodes eight vertical pixels, with bit zero at the top.
The I²C command prefix is 00h and the data prefix is 40h. Use a seven-bit address in 0x3C–0x3D.

## Limits

Frame and Page support all four rotations. Direct requires full native page bytes. See [buffer contracts](../../Mono/README.md). Contrast is 0–255. Sleep uses display-off. Verify RAM retention and redraw on wake.

## Memory and test status

ATmega1284P, 20 MHz, AVR-GCC 7.3.0, C++17, `-O1`, section garbage collection.
Flash and SRAM figures are for a minimal application linked with the HAL, startup code and interrupt handlers in Frame mode. Static SRAM includes data and BSS. Stack space is separate.

| Build | Bus | Flash | Static SRAM | Compilation | Protocol | Hardware |
|---|---|---:|---:|---|---|---|
| `SSD1306_128x64` | SPI | 3712 | 1077 | compile-tested | protocol-tested | hardware not tested |
| `SSD1306_128x64` | I²C | 4282 | 1072 | compile-tested | protocol-tested | hardware not tested |
| `SSD1306_128x32` | SPI | 3732 | 557 | compile-tested | protocol-tested | hardware not tested |
| `SSD1306_128x32` | I²C | 4302 | 552 | compile-tested | protocol-tested | hardware not tested |
| `SSD1306_external` | SPI | 3712 | 1077 | compile-tested | protocol-tested | hardware not tested |
| `SSD1306_external` | I²C | 4282 | 1072 | compile-tested | protocol-tested | hardware not tested |

## Device documentation

[SSD1306 controller specification, page addressing and charge pump](https://www.olimex.com/Products/Modules/LCD/MOD-OLED-128x64/resources/SSD1306.pdf). Controller commands follow the linked specification. Values for analog tuning and offsets apply to the stated profile and still require physical verification.
