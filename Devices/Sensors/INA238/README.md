# INA238

Single-channel monitor for a power bus from 0 to 85 V

- Calibrated voltage, current and power measurement
- Internal die temperature measurement
- Independent conversion times, averaging and an initial conversion delay
- Upper and lower shunt and bus voltage thresholds, plus upper power and die temperature thresholds
- Open-drain ALERT output with selectable polarity, latching, averaging and conversion-ready signaling
- Conversion-ready, arithmetic overflow and trim memory status, device identification and software reset
- Supply voltage from 2.7 to 5.5 V and
- 16 I2C pin-configurable addresses

[TI datasheet](https://www.ti.com/lit/ds/symlink/ina238.pdf) · [Local copy](INA238.pdf)

## Read a current measurement

Enable `ENABLE_I2C0(3);` in `config.h` or use an existing I²C bus with a transmit buffer of at least three bytes. I²C transfers use interrupts, which KentAVR enables in `init_master()`.

`Sensor_INA238 ina(bus);` uses the default 7-bit address `0x40`. Use `Sensor_INA238 ina(bus, 0x41);` for a device whose address pins select `0x41`. The supported addresses are `0x40` through `0x4F`.

In `main()`, take one measurement with a **10 mΩ shunt**. The example uses the power-up shunt range (±163.84 mV) and conversion delay (0 ms).

```cpp
I2C0 bus;
Sensor_INA238 ina(bus);
INA238_Config config;
INA238_Status status;
int32_t current_ua;
config.mode = INA238_SHUNT_BUS_SINGLE_SHOT;

ina.calibrate(10000, 1000) != OK  // 10 mΩ shunt, 1 mA per current count

if(ina.set_config(config) != OK)
    return;

if(ina.read_status(status) != OK)
    return;

if(!status.conversion_ready || status.math_overflow)
    return;

if(ina.get_current(current_ua) == OK)
    console.log(current_ua);  // µA
```

## Shunt calibration and units

`calibrate(shunt_microohms, current_lsb_microamps)` calculates and writes the chip's calibration factor from the shunt resistance in µΩ, the current scale in µA per count and the selected shunt range. With a 10 mΩ shunt, 3 A produces 30 mV across the shunt. At a scale of 1 mA per count the INA238 stores about 3000 counts, and `get_current()` returns about 3,000,000 µA.

Choose the shunt range with `set_shunt_range()`. The wide range (`INA238_RANGE_163840_UV`) uses 5 µV steps. The narrow range (`INA238_RANGE_40960_UV`) uses 1.25 µV steps. Check that the peak current times the shunt resistance fits the selected range and that the positive peak current fits within 32,767 current counts.

`get_current()` and `get_power()` return `ERR_BAD_MODE` until calibration succeeds on that driver object. Calibrate again after changing the shunt range, resetting the INA238 or cycling its power. Wait for a fresh conversion after calibration.

| Method | Output on `OK` |
| --- | --- |
| `get_bus_voltage()` | Unsigned bus voltage in mV (`uint32_t`) |
| `get_shunt_voltage()` | Signed shunt voltage in µV |
| `get_temperature()` | Die temperature in `Temperature::millis_celsius`, in thousandths of a °C |
| `get_current()` | Signed current in µA |
| `get_power()` | Unsigned power in mW |

Bus voltage, shunt voltage and die temperature are available without shunt calibration. A failed read leaves the numeric output untouched. `get_temperature()` also clears `Temperature::valid` on error.

## Conversion settings

`INA238_Config{}` selects continuous measurement of shunt voltage, bus voltage and die temperature, with one sample per input and 1052 µs per conversion. To keep the other settings when changing one field, start with `get_config()`. Each successful `set_config()` in single-shot mode starts a new cycle.

A cycle takes approximately the sum of the enabled conversion times multiplied by the averaging count. The read methods return the last completed values. Check `conversion_ready` with `read_status()` when the application needs fresh data.

`set_conversion_delay()` sets the delay before the first conversion in steps of 2 ms from 0 to 510 ms. `identify()` checks the manufacturer and device IDs. `reset()` restores the device defaults and discards the current scale.

## Thresholds and ALERT

| Method | Threshold unit |
| --- | --- |
| `set_shunt_voltage_upper_limit()`, `set_shunt_voltage_lower_limit()` | Signed µV |
| `set_bus_voltage_upper_limit()`, `set_bus_voltage_lower_limit()` | mV |
| `set_temperature_limit()` | Signed thousandths of a °C |
| `set_power_limit()` | mW, using the current calibration |

Values are truncated to the register step. Reprogram the shunt thresholds after changing the shunt range and the power threshold after changing the current scale.

Configure the pin with `set_alert_config()`. Set `latched` to hold alerts until acknowledged, `averaged` to compare averaged readings, `conversion_ready` to signal conversion completion on the pin, and `active_high` to invert the default active-low polarity. Use a pull-up resistor when connecting the open-drain ALERT pin.

`read_status()` returns the threshold flags, `conversion_ready`, `math_overflow` and `memory_ok`. A read clears `conversion_ready` and latched threshold flags, so check them from the same result. `set_alert_config()` also clears latched threshold flags. `math_overflow` means current and power may be invalid, and `memory_ok == false` means the chip detected a trim-memory checksum error.
