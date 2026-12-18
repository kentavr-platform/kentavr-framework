# SH1106

> [!WARNING]
> Not tested in hardware yet

128×64 monochrome OLED over SPI or I²C. The profile maps the visible columns into the controller’s wider display RAM.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_SH1106_SPI <W, H, Bus, CS, DC, Reset, Mode, Panel>` |
| I²C | `Display_SH1106_I2C <W, H, Bus, Reset, Mode, Panel, Packet>` |

Set `W` and `H` to the visible width and height in pixels at 0°. The built-in size is 128×64. An optional `Panel` override must use the same dimensions.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

Pass the seven-bit I²C address to the constructor. `Packet` limits each I²C transfer to 32 bytes by default, including the control byte.

`Mode` selects the [image buffer](../../Mono/README.md). Use `MonoMode :: Frame` (default) for incremental updates, `MonoMode :: Page` to save SRAM, or `MonoMode :: Direct` for aligned text and icons.

The default profile is `SH1106_panel`.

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
static Display_SH1106_SPI <128, 64, SPI0, D4, D6, D7> panel;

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
static Display_SH1106_I2C <128, 64, I2C0, D7> panel(0x3c);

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

The 128 visible columns occupy columns 2 through 129 in 132-column RAM. Addressing uses a page command followed by high and low column nibbles. AD 8B selects internal DC/DC. Verify the panel offset and supply.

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
| `SH1106` | SPI | 3706 | 1077 | compile-tested | protocol-tested | hardware not tested |
| `SH1106` | I²C | 4276 | 1072 | compile-tested | protocol-tested | hardware not tested |

## Device documentation

[SH1106 command table and memory organization](https://ssd1306.readthedocs.io/en/latest/_downloads/SH1106.pdf). Controller commands follow the linked specification. Values for analog tuning and offsets apply to the stated profile and still require physical verification.
