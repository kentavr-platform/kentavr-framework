# INA226

Single-channel, 16-bit current and power monitor for a bus from 0 to 36 V.

- Measures bus voltage and bidirectional shunt voltage. Calculates signed current and unsigned power after calibration.
- Supports continuous and single-shot measurements, shutdown, independent conversion times and sample averaging.
- Provides one programmable threshold for shunt overvoltage or undervoltage, bus overvoltage or undervoltage, or power over-limit. The open-drain ALERT pin also supports conversion-ready signaling, configurable polarity and latching.
- Reports threshold events, conversion completion and arithmetic overflow. Supports device identification and software reset.
- Requires a 2.7–5.5 V supply. Pins A0 and A1 select one of 16 I²C addresses.

[TI datasheet](https://www.ti.com/lit/ds/symlink/ina226.pdf) · [Local copy](INA226.pdf)

## Read a measurement

Enable `ENABLE_I2C0(3);` in `config.h` or use an I²C bus with a transmit buffer of at least three bytes. KentAVR I²C uses interrupts. `init_master()` enables them.

`Sensor_INA226 ina(bus);` uses the default 7-bit address `0x40`. Use `Sensor_INA226 ina(bus, 0x41);` when the address pins select `0x41`. The address can be `0x40` through `0x4F`.

In `main()`, take one measurement with a **2 mΩ shunt**.

```cpp
I2C0 bus;
Sensor_INA226 ina(bus);

if(bus.init_master(100000) != OK)
    return;
if(ina.calibrate(2000, 1000) != OK)  // 2 mΩ shunt, 1 mA per current count
    return;

INA226_Config config;
config.mode = INA226_SHUNT_BUS_SINGLE_SHOT;
if(ina.set_config(config) != OK)
    return;

mdelay(4);  // One shunt and one bus conversion, 1100 µs each
INA226_Status status;
if(ina.read_status(status) != OK)
    return;
if(!status.conversion_ready || status.math_overflow)
    return;

uint32_t bus_mv;
int32_t current_ua;
if(ina.get_bus_voltage(bus_mv) != OK)
    return;
if(ina.get_current(current_ua) != OK)
    return;
```

## Calibration and units

`calibrate(shunt_microohms, lsb_microamps)` writes the calibration factor for the resistance in µΩ and the current step in µA per count. In the example, 10 A produces a 20 mV drop across the shunt. The INA226 stores about 10,000 current counts, and `get_current()` returns about 10,000,000 µA.

Choose the step so the peak current fits within 32,767 positive counts. The peak current times the shunt resistance must also fit the shunt input range of ±81.92 mV. Recalibrate after reset or power cycling and wait for a fresh conversion.

| Method | Output on `OK` |
| --- | --- |
| `get_bus_voltage()` | Unsigned mV, truncated from 1.25 mV per count |
| `get_shunt_voltage()` | Signed µV, truncated toward zero from 2.5 µV per count |
| `get_current()` | Signed µA |
| `get_power()` | Unsigned mW |

Voltage readings are available before calibration. Current and power require successful calibration on the same driver object. Read methods preserve their output on error.

## Conversions and ALERT

`INA226_Config{}` selects continuous measurements of both voltages, with one sample per input at 1100 µs each. Use `get_config()` before editing individual fields to preserve other settings. Each successful `set_config()` with a single-shot mode starts a new sequence.

Program the limit for the desired alert function, then select that function with `set_alert_config()`.

| Threshold | Setter | Unit |
| --- | --- | --- |
| Shunt over or under | `set_shunt_voltage_limit()` | Signed µV |
| Bus over or under | `set_bus_voltage_limit()` | mV |
| Power over-limit | `set_power_limit()` | mW, using the current calibration |

Each setter writes the same threshold register. The `conversion_ready` option can signal conversion completion on ALERT in addition to the selected threshold. Connect the open-drain pin with a pull-up.

`read_status()` returns `limit_alert`, `conversion_ready` and `math_overflow` together. Reading it clears the conversion-ready flag and acknowledges a latched threshold alert. Current and power may be invalid when `math_overflow` is set.
