# INA3221

## Three-channel high-side shunt and bus voltage monitor.

- Bus voltage from 0 to 26 V and bidirectional shunt voltage on each channel
- Independent channel enables, programmable conversion times and averaging
- Continuous, single-shot and power-down modes
- Per-channel Warning and Critical alerts with optional latching
- Shunt voltage summation with a separate Critical threshold
- Power Valid (PV) output with upper and lower thresholds
- Timing Control (TC) output for power-rail sequencing
- Conversion-ready flag, device identification and software reset
- Supply voltage from 2.7 to 5.5 V
- I²C/SMBus interface with four addresses selected by the A0 pin

[TI datasheet](https://www.ti.com/lit/ds/symlink/ina3221.pdf) · [Local copy](INA3221.pdf)

### KentAVR driver

`Sensor_INA3221 ina(i2c_bus);`

- uses default address `0x40`.

`Sensor_INA3221 ina(i2c_bus, 0x41);`

- Pass a 7-bit address from `0x40` to `0x43` to select another device.

### Read a channel

```cpp
ENABLE_I2C0(3);    // in config.h

I2C0 bus;
bus.init_master(100000);
enable_interrupts();

Sensor_INA3221 ina(bus);
int32_t bus_mv;
int32_t shunt_uv;
ina.channel[0].get_bus_voltage(bus_mv);
ina.channel[0].get_shunt_voltage(shunt_uv);
```

`channel[0]` through `channel[2]` correspond to CH1 through CH3. Use `enable()`, `disable()` or `is_enabled(bool &)` on a channel. A disabled channel retains its last readings.

Read methods fill their output on `OK`. The values come from the last completed measurements. Bus voltage is in millivolts and shunt voltage is in signed microvolts. Divide the shunt voltage in µV by the shunt resistance in mΩ to get current in mA.

### Configure conversions

`INA3221_Config{}` selects continuous bus and shunt measurements, one sample per result and 1.1 ms per measurement. Use `get_config()` to retrieve the current settings before changing individual fields. `set_config()` preserves the channel enables.

```cpp
INA3221_Config config;
config.mode = INA3221_SHUNT_BUS_SINGLE_SHOT;
ina.set_config(config);
```

Each successful write in single-shot mode starts a conversion cycle. After `set_config()` returns `OK`, check `conversion_ready` before reading the new measurements.

### Set thresholds and read status

Apply summation and latching settings together with `set_alert_config()`.

| Purpose | API |
| --- | --- |
| Per-channel alerts | `set_shunt_voltage_warning()` compares averaged samples and `set_shunt_voltage_critical()` compares individual samples. Both take signed µV. |
| Summation | Set `sum_channels` in `INA3221_Alert_Config` to select two or three channels, or zero to disable summation. `get_shunt_voltage_sum()` and `set_shunt_voltage_sum_limit()` use signed µV. |
| Alert latching | Set `warning_latched` and `critical_latched` in `INA3221_Alert_Config`. |
| Power Valid | `set_power_valid_upper_limit()` and `set_power_valid_lower_limit()` take bus voltage thresholds in µV, with 8 mV resolution. |

`sum_channels`, `warning_channels` and `critical_channels` use bits 0–2 for CH1–CH3. `read_status()` returns the alert flags, including `sum_limit_exceeded`, along with the `power_valid` and `timing_control_high` pin states and `conversion_ready`. Each read clears the Warning, Critical, summation and conversion-ready flags. Use the same snapshot for alerts and conversion completion.

```cpp
INA3221_Status status;
ina.read_status(status);
```

### Identify, reset and check startup

`identify()` checks the manufacturer and die IDs. `reset()` restores register defaults and restarts the TC check. The PV output keeps its state until the next power-valid check completes.

At startup, TC signals a fault if CH2 fails to reach 1.2 V within about 28.6 ms after CH1 reaches 1.2 V. To use this check, wait until the startup sequence finishes before changing conversion settings or channel enables.
