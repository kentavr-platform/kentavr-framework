# Display transports

| Type | Project configuration | Application setup |
|---|---|---|
| `Display_ST7796 <320, 480, SPI0, D4, D6, D7>` | `ENABLE_SPI0(0);` | `SPI0 :: init_master(5000000)` |
| `Display_ST7796 <320, 480, USART_SPI0, D4, D6, D7>` | `ENABLE_USART_SPI0(0);` | `USART_SPI0 :: init_master(2500000)` and global interrupts |
| `Display_SSD1306_I2C <128, 64, I2C0, D7>` | `ENABLE_I2C0(32);` | `I2C0 :: init_master(100000)`, global interrupts and e.g. `Display_SSD1306_I2C <128, 64, I2C0, D7> panel(0x3c);` |

Compile `Core/isr.cpp` once with the same configuration. The adapters never initialize a bus or change the global interrupt state. Hardware SPI uses blocking polling with a null callback. USART SPI waits for transmit-complete interrupts and cannot share its peripheral with UART. Both use four-wire SPI, MSB first. Configure mode 0 for these examples. Choose a clock supported by the controller, module wiring and logic translator. The example frequencies are requests to the HAL.

After native width and height, SPI displays take the bus, CS, D/C and active-low reset. Use `NC` for reset only with an external reset circuit. A permanently selected device requires a dedicated bus and suitable panel. Ensure all selects are high before any clock transitions. A transaction checks master and busy state, selects the chip, sends commands or data and releases CS after the last byte even on error. TFT arguments use data mode. Mono arguments stay in command mode.

I²C displays take native width and height, bus, reset pin, storage mode, panel profile and maximum packet length (4–255 bytes, default 32). Use seven-bit addresses. All supplied profiles use Co=0 and D/C at bit 6. Every packet carries a fresh control byte. Commands and parameters stay together. The controller advances the column between data packets. Blocking writes use the caller's data directly. The HAL asynchronous buffer size is independent of the adapter packet size. Address NACK yields `ERR_NOT_FOUND`, first data NACK yields `ERR_REJECTED`, later data NACK yields `ERR_ABORTED`.

Use display I/O in application code. I²C and USART SPI require the I bit to be set. A callback runs in interrupt context. The HAL may wait indefinitely on a physically stalled bus, including STOP. A future timeout would need a board time source, an abort contract and stuck-bus tests. No recovery or hidden retry loop is provided by graphics.

The caller serializes the whole operation, including address setup and payload. The busy flag is a snapshot. After asynchronous I²C work, call `wait()` in the main loop before issuing the next START. For shared SPI, switch settings only with all selects high. For example, at a CPU clock of 20 MHz an application can request 5 MHz for the display and 2.5 MHz for a MAX6675 on the same bus.

## Reading from a display

For a separate SDO or SDA_OUT pin, connect it to the selected bus MISO. The ILI9341 bench uses SPI0 MISO on PB6 of the ATmega1284P. Allow for the timing of the read path, including any level shifter. The application selects the clock. The SPI adapter keeps CS low across the command and blocking `Bus :: receive()`, then releases CS even on transfer failure.

`lcd.read_register(cmd, buffer, count)` on a TFT with SDO reads whole response bytes, including any dummy bytes. For example, `uint8_t raw[4];` and `lcd.read_register(0xd3, raw, sizeof(raw))` capture the complete ILI9341 RDID4 response. Commands that require an extra clock bit such as RDDID are not byte-aligned. Use `read_id()` for the controller-specific transaction.

For ST7735S and NV3007 the SDA pin must work in both directions. Use a bidirectional connection to MOSI. A write-only level shifter prevents readback. The caller must own the bus, finish pending transfers and disable the SPI peripheral before `read_id()`. The adapter uses the bus pin traits and GPIO to release SDA before the last falling command edge. It restores the clock and data pin modes after each read. The caller restores the desired SPI settings before drawing. An active master gives `ERR_BAD_MODE` during this shared-line read.

```cpp
// After lcd.init() for a display with a shared SDA line.
uint32_t id = 0;
SPI0 :: wait();
SPI0 :: disable();
auto r = lcd.read_id(id);
const auto restored = SPI0 :: init_master(5000000UL);
if(r == OK)
    r = lcd.check_id(id);
if(restored != OK)
    return restored;
return r;
```

A panel with switchable serial interfaces must be wired for the read path in its profile. For DAh–DCh controllers with bidirectional SDA instead of separate SDO, a derived panel may set `static constexpr bool shared_sda = true;`. The SH1107 I²C adapter uses a one-byte master read at the configured address. It sends no command or register index.
