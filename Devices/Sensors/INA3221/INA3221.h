#ifndef INA3221_H
#define INA3221_H
//------------------------------------------------------------------------------------------------
enum INA3221_Mode : uint8_t
{
    INA3221_POWER_DOWN            = 0x00,
    INA3221_SHUNT_SINGLE_SHOT     = 0x01,
    INA3221_BUS_SINGLE_SHOT       = 0x02,
    INA3221_SHUNT_BUS_SINGLE_SHOT = 0x03,
    INA3221_SHUNT_CONTINUOUS      = 0x05,
    INA3221_BUS_CONTINUOUS        = 0x06,
    INA3221_SHUNT_BUS_CONTINUOUS  = 0x07
};
//------------------------------------------------------------------------------------------------
enum INA3221_Averaging : uint8_t
{
    INA3221_AVG_1,
    INA3221_AVG_4,
    INA3221_AVG_16,
    INA3221_AVG_64,
    INA3221_AVG_128,
    INA3221_AVG_256,
    INA3221_AVG_512,
    INA3221_AVG_1024
};
//------------------------------------------------------------------------------------------------
enum INA3221_Conversion_Time : uint8_t
{
    INA3221_TIME_140_US,
    INA3221_TIME_204_US,
    INA3221_TIME_332_US,
    INA3221_TIME_588_US,
    INA3221_TIME_1100_US,
    INA3221_TIME_2116_US,
    INA3221_TIME_4156_US,
    INA3221_TIME_8244_US
};
//------------------------------------------------------------------------------------------------
struct INA3221_Config
{
    INA3221_Averaging        averaging  = INA3221_AVG_1;
    INA3221_Conversion_Time  bus_time   = INA3221_TIME_1100_US;
    INA3221_Conversion_Time  shunt_time = INA3221_TIME_1100_US;
    INA3221_Mode             mode       = INA3221_SHUNT_BUS_CONTINUOUS;
};
//------------------------------------------------------------------------------------------------
struct INA3221_Alert_Config
{
    uint8_t  sum_channels     = 0;
    bool     warning_latched  = false;
    bool     critical_latched = false;
};
//------------------------------------------------------------------------------------------------
struct INA3221_Status
{
    uint8_t  warning_channels;
    uint8_t  critical_channels;
    bool     sum_limit_exceeded;
    bool     power_valid;
    bool     timing_control_high;
    bool     conversion_ready;
};
//------------------------------------------------------------------------------------------------
template <class I2C>
class Sensor_INA3221
{
    static constexpr uint8_t DEFAULT_ADDRESS = 0x40;
public:
    static constexpr uint8_t channels_count = 3;
    explicit Sensor_INA3221(uint8_t address = DEFAULT_ADDRESS);
    explicit Sensor_INA3221(I2C &, uint8_t address = DEFAULT_ADDRESS);

    class Channel
    {
    public:
        ResultCode enable() const;
        ResultCode disable() const;
        ResultCode is_enabled(bool &enabled) const;
        ResultCode get_bus_voltage(int32_t &millivolts) const;
        ResultCode get_shunt_voltage(int32_t &microvolts) const;
        ResultCode set_shunt_voltage_warning(int32_t microvolts) const;
        ResultCode set_shunt_voltage_critical(int32_t microvolts) const;

    private:
        Channel(uint8_t index, uint8_t address);
        ResultCode _set_enabled(bool enabled) const;
        const uint8_t index;
        const uint8_t address;
        friend class Sensor_INA3221;
    };

    Channel channel[channels_count];
    ResultCode identify() const;
    ResultCode reset() const;
    ResultCode set_config(const INA3221_Config &config) const;
    ResultCode get_config(INA3221_Config &config) const;
    ResultCode set_alert_config(const INA3221_Alert_Config &config) const;
    ResultCode read_status(INA3221_Status &status) const;
    ResultCode get_shunt_voltage_sum(int32_t &microvolts) const;
    ResultCode set_shunt_voltage_sum_limit(int32_t microvolts) const;
    ResultCode set_power_valid_upper_limit(uint32_t microvolts) const;
    ResultCode set_power_valid_lower_limit(uint32_t microvolts) const;

private:
    const uint8_t address;
    static ResultCode _read(uint8_t address, uint8_t reg, uint16_t &value);
    static ResultCode _write(uint8_t address, uint8_t reg, uint16_t value);
    static __inline ResultCode _ensure_i2c();
    static __inline uint8_t _reverse_channel_mask(uint8_t mask);
    static __inline ResultCode _read_voltage(uint8_t address, uint8_t reg, uint8_t padding,
                                             uint16_t step, int32_t &microvolts);
    static ResultCode _set_shunt_limit(uint8_t address, uint8_t reg, uint8_t padding, int32_t microvolts);
    ResultCode _set_power_valid_limit(uint8_t reg, uint32_t microvolts) const;
};
//------------------------------------------------------------------------------------------------
#include "INA3221.tpp"
//------------------------------------------------------------------------------------------------
#endif
