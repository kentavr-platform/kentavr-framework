# INA228

Single-channel, 20-bit monitor for a bus from 0 to 85 V.

- Measures bus voltage, signed voltage across an external shunt and die temperature. Calculates signed current and unsigned power.
- Accumulates energy and signed charge in separate 40-bit registers with overflow flags and a shared reset.
- Supports two shunt ranges, shunt temperature compensation, continuous and single-shot conversions, shutdown, independent conversion times, averaging and an initial conversion delay.
- Provides upper and lower voltage thresholds for the bus and shunt, plus upper temperature and power thresholds. The open-drain ALERT pin can signal a threshold crossing or conversion completion.
- Provides device identification and software reset. Supply range is 2.7–5.5 V. Pins A0 and A1 select one of 16 I²C addresses.

[TI datasheet](https://www.ti.com/lit/ds/symlink/ina228.pdf) · [Local copy](INA228.pdf)

## Read bus voltage and current

Enable `ENABLE_I2C0(3);` in `config.h` or use an I²C bus with a transmit buffer of at least three bytes. KentAVR uses interrupts for these transfers. `init_master()` enables them.

`Sensor_INA228 ina(bus);` uses the default 7-bit address `0x40`. Use `Sensor_INA228 ina(bus, 0x41);` when the address pins select `0x41`. Valid device addresses run from `0x40` through `0x4F`.

This code goes in `main()` and uses a 10 mΩ shunt, the default wide shunt range and zero conversion delay.

```cpp
I2C0 bus;
Sensor_INA228 ina(bus);

if(bus.init_master(100000) != OK)
    return;
if(ina.calibrate(10000, 50) != OK)  // 10 mΩ shunt, 50 µA per current count
    return;

INA228_Config config;
config.mode = INA228_SHUNT_BUS_SINGLE_SHOT;
if(ina.set_config(config) != OK)
    return;

mdelay(5);  // Two conversions at 1052 µs each in this configuration
INA228_Status status;
if(ina.read_status(status) != OK)
    return;
if(!status.conversion_ready || status.math_overflow)
    return;

uint32_t bus_uv;
int64_t current_ua;
if(ina.get_bus_voltage(bus_uv) != OK)
    return;
if(ina.get_current(current_ua) != OK)
    return;
```

## Calibration and units

`calibrate(shunt_microohms, current_lsb_microamps)` calculates and writes the chip's calibration factor for the selected shunt range. With a 10 mΩ shunt, 3 A produces 30 mV across the shunt. At 50 µA per count, the chip stores about 60,000 counts and `get_current()` returns about 3,000,000 µA.

Choose a current step in whole µA so the peak current fits within 524,287 positive counts. Check that the peak current times the shunt resistance fits the range set by `set_shunt_range()`. The wide range is ±163.84 mV at 312.5 nV per count. The narrow range is ±40.96 mV at 78.125 nV per count.

Read current, power, energy and charge through the same object that you calibrated. Calibrate again after a range change, reset or power cycle. Read current and power after a new conversion.

| Method | Output on `OK` |
| --- | --- |
| `get_bus_voltage()` | µV, `uint32_t` |
| `get_shunt_voltage()` | nV, `int32_t` |
| `get_temperature()` | Thousandths of a °C in `Temperature::millis_celsius` |
| `get_current()` | µA, `int64_t` |
| `get_power()` | mW, `uint32_t` |
| `get_energy()` | µJ, `uint64_t` |
| `get_charge()` | µC, `int64_t` |

Bus voltage, shunt voltage and die temperature are available before calibration. Failed reads preserve the numeric output. `get_temperature()` clears `Temperature::valid` on error.

## Conversion and accumulation

`INA228_Config{}` selects continuous shunt, bus and die temperature measurements with one sample per input at 1052 µs each. Use `get_config()` before changing a single field to preserve the rest. Each `set_config()` in single-shot mode starts a new sequence. Read the last completed results after `read_status()` reports `conversion_ready`. `set_conversion_delay()` takes 0–510 ms in steps of 2 ms.

Use continuous shunt and bus conversions for valid energy and charge. For a new measurement interval, calibrate and call `reset_accumulators()` to clear counts stored at the previous scale. Check `energy_overflow` and `charge_overflow` in `read_status()` before reading the accumulators. A read of either accumulator clears its own overflow flag.

For shunt temperature compensation, pass the coefficient in ppm/°C to `set_shunt_temperature_coefficient()` and enable it with `set_temperature_compensation(true)`. Include die temperature in the conversion mode. The chip uses its die temperature to estimate the shunt temperature, so the two should be thermally coupled.

## Thresholds and ALERT

| Threshold methods | Unit |
| --- | --- |
| `set_shunt_voltage_upper_limit()`, `set_shunt_voltage_lower_limit()` | Signed nV |
| `set_bus_voltage_upper_limit()`, `set_bus_voltage_lower_limit()` | µV |
| `set_temperature_limit()` | Signed thousandths of a °C |
| `set_power_limit()` | mW, using the current calibration |

Thresholds are truncated to the register step. Reapply shunt thresholds after changing the range, and reapply the power threshold after changing the current scale.

`set_alert_config()` sets pin polarity, latching, averaged threshold comparison and conversion-complete signaling. Connect ALERT with a pull-up. `read_status()` returns the threshold and diagnostic flags in one read and clears conversion-ready and latched threshold flags. `math_overflow` indicates that current and power may be invalid. `memory_ok` reports the trim-memory check.
