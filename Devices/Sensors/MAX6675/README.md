# MAX6675

## High-temperature external K-type thermocouple sensor

- SPI-compatible read-only interface
- Measures the hot junction from 0 to 1024 °C
- 12-bit resolution with a 0.25 °C step.
- Compensates for the cold junction internally and detects an open thermocouple.
- Outputs one 16-bit read-only SPI frame. Each conversion takes up to 220 ms.
- 3.0 ~ 5.5V supply voltage
- Up to 4 MHz clock frequency

[MAX6675 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max6675.pdf) · [Local copy](MAX6675.pdf)

### KentAVR driver

`Sensor_MAX6675 <Bus, CS_PIN>` uses a KentAVR `SPI` or `USART_SPI` master and one GPIO for CS. Connect MAX6675 SO to the bus input (MISO or USART RX), SCK to the bus clock, and CS to the selected GPIO. Ground T− near the MAX6675 GND pin for open-thermocouple detection.

- `init()` sets CS high so the sensor can convert.
- Configure the bus for mode 0, MSB first, with SCK at or below 4.3 MHz. The sensor updates SO after the falling edge and the master samples on the next rising edge.
- `read_temperature(temp)` reads both bytes under one CS assertion and starts the next conversion when it raises CS. Keep CS high for at least `conversion_time_ms` after initialization and between transfers, including after a transfer error. The application can use its own timer to schedule reads.
- On `OK`, `temp.millis_celsius` contains the temperature and `temp.valid` is true. An open thermocouple returns `ERR_NOT_FOUND`, unexpected fixed frame bits return `ERR_INVALID`, and SPI errors are passed through. On error, `temp.valid` is false.

Call `read_temperature()` from application code. On a shared SPI bus, serialize access and ensure the MAX6675 bus settings are active before reading. With `USART_SPI`, enable global interrupts before reading.

### Minimal example

Enable `ENABLE_SPI0(0);` in `config.h` and choose the CS pin for your board.

```cpp
SPI0 :: spi.init_master(1000000UL);
Sensor_MAX6675 <SPI0, D3> tc;
Temperature temp;
enable_interrupts();
tc.read_temperature(temp);
```
