# NV3007

> [!WARNING]
> Not tested in hardware yet

168×428 color TFT over SPI. The supplied profile addresses the full panel, starting at column and row zero.

## Template parameters

| Interface | Display type |
|---|---|
| SPI | `Display_NV3007 <W, H, Bus, CS, DC, Reset, Panel>` |

Set `W` and `H` to the visible width and height in pixels at 0°. The built-in size is 168×428. An optional `Panel` override must use the same dimensions.

`Bus` selects the peripheral. On SPI, `CS` selects the display and `DC` switches between commands and data. `Reset` drives the active-low reset line and defaults to `NC` for modules with an external reset circuit.

The default profile is `NV3007_panel`.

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
static Display_NV3007 <168, 428, SPI0, D4, D6, D7> panel;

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

Full 168×428 address space at (0,0), RGB. This profile opens the private command bank with FF A5 and restores the public bank with FF 00. Analog settings are from the LVGL reference. Confirm the panel dimensions, GIP sequence and offsets before use. A 142×428 panel requires its own mapping.

## Interface and pixel format

The driver sends each RGB565 pixel over SPI, high byte first.

## Limits

Writes are synchronous and cannot detect a missing panel. Redraw after sleep or rotation. A full clear blocks the caller. Use strips to bound each update.

## Memory and test status

ATmega1284P, 20 MHz, AVR-GCC 7.3.0, C++17, `-O1`, section garbage collection.
Flash and SRAM figures are for a minimal application linked with the HAL, startup code and interrupt handlers. Static SRAM includes data and BSS. Stack space is separate.

| Build | Bus | Flash | Static SRAM | Compilation | Protocol | Hardware |
|---|---|---:|---:|---|---|---|
| `NV3007` | SPI | 4130 | 89 | compile-tested | protocol-tested | hardware not tested |

## Device documentation

[NV3007 V1.0, section 6](https://admin.osptek.com/uploads/NV_3007_Datasheet_V1_0_20240619_2_8a0a34f8c5.pdf), [LVGL reference](https://github.com/lvgl/lvgl/blob/master/src/drivers/display/mipi/lv_nv3007.c) and [MIT notice](NOTICE.md). Controller commands follow the linked specification. Values for analog tuning and offsets apply to the stated profile and still require physical verification.
