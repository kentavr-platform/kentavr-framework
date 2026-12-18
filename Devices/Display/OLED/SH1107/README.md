# SH1107

> [!WARNING]
> Not tested in hardware yet

128×128 or 64×128 monochrome OLED over SPI or I²C. A full 128×128 image uses 2,048 bytes of SRAM. Page mode reduces image storage to 128 bytes.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_SH1107_SPI <W, H, Bus, CS, DC, Reset, Mode, Panel>` |
| I²C | `Display_SH1107_I2C <W, H, Bus, Reset, Mode, Panel, Packet>` |

Set `W` and `H` to the visible width and height in pixels at 0°. Built-in sizes are 128×128, 64×128. An optional `Panel` override must use the same dimensions.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

Pass the seven-bit I²C address to the constructor. `Packet` limits each I²C transfer to 32 bytes by default, including the control byte.

`Mode` selects the [image buffer](../../Mono/README.md). Use `MonoMode :: Frame` (default) for incremental updates, `MonoMode :: Page` to save SRAM, or `MonoMode :: Direct` for aligned text and icons.

Available profiles include `SH1107_128x128`, `SH1107_64x128`.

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
static Display_SH1107_SPI <128, 128, SPI0, D4, D6, D7> panel;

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
static Display_SH1107_I2C <128, 128, I2C0, D7> panel(0x3c);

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

The profiles use 16 native pages, column zero, A0/C0 scan, page mode 20 and two-byte start line DC 00. The 128-column variant uses D3 00. The narrow glass uses D3 60 with 64 bytes per page. The supply follows the module reset configuration. Check the COM layout before use. A rotated 128×64 mounting uses set_rotation(90) on the narrow profile.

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
| `SH1107_128x128` | SPI | 3550 | 2117 | compile-tested | protocol-tested | hardware not tested |
| `SH1107_128x128` | I²C | 4118 | 2112 | compile-tested | protocol-tested | hardware not tested |
| `SH1107_64x128` | SPI | 3712 | 1093 | compile-tested | protocol-tested | hardware not tested |
| `SH1107_64x128` | I²C | 4280 | 1088 | compile-tested | protocol-tested | hardware not tested |

## Device documentation

[SH1107 V2.1, memory addressing](https://files.seeedstudio.com/wiki/Grove-OLED-Display-1.12-%28SH1107%29_V3.0/res/SH1107V2.1.pdf) and [SH1107 module mapping reference](https://github.com/olikraus/u8g2/blob/master/csrc/u8x8_d_sh1107.c). Controller commands follow the linked specification. Values for analog tuning and offsets apply to the stated profile and still require physical verification.
