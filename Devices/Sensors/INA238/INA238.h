#ifndef INA238_H
#define INA238_H
//------------------------------------------------------------------------------------------------
enum INA238_Mode : uint8_t
{
    INA238_POWER_DOWN                    = 0x0,
    INA238_BUS_SINGLE_SHOT               = 0x1,
    INA238_SHUNT_SINGLE_SHOT             = 0x2,
    INA238_SHUNT_BUS_SINGLE_SHOT         = 0x3,
    INA238_TEMP_SINGLE_SHOT              = 0x4,
    INA238_BUS_TEMP_SINGLE_SHOT          = 0x5,
    INA238_SHUNT_TEMP_SINGLE_SHOT        = 0x6,
    INA238_SHUNT_BUS_TEMP_SINGLE_SHOT    = 0x7,
    INA238_BUS_CONTINUOUS                = 0x9,
    INA238_SHUNT_CONTINUOUS              = 0xA,
    INA238_SHUNT_BUS_CONTINUOUS          = 0xB,
    INA238_TEMP_CONTINUOUS               = 0xC,
    INA238_BUS_TEMP_CONTINUOUS           = 0xD,
    INA238_SHUNT_TEMP_CONTINUOUS         = 0xE,
    INA238_SHUNT_BUS_TEMP_CONTINUOUS     = 0xF
};
//------------------------------------------------------------------------------------------------
enum INA238_Averaging : uint8_t
{
    INA238_AVG_1,
    INA238_AVG_4,
    INA238_AVG_16,
    INA238_AVG_64,
    INA238_AVG_128,
    INA238_AVG_256,
    INA238_AVG_512,
    INA238_AVG_1024
};
//------------------------------------------------------------------------------------------------
enum INA238_Conversion_Time : uint8_t
{
    INA238_TIME_50_US,
    INA238_TIME_84_US,
    INA238_TIME_150_US,
    INA238_TIME_280_US,
    INA238_TIME_540_US,
    INA238_TIME_1052_US,
    INA238_TIME_2074_US,
    INA238_TIME_4120_US
};
//------------------------------------------------------------------------------------------------
enum INA238_Shunt_Range : uint8_t
{
    INA238_RANGE_163840_UV,
    INA238_RANGE_40960_UV
};
//------------------------------------------------------------------------------------------------
struct INA238_Config
{
    INA238_Averaging        averaging  = INA238_AVG_1;
    INA238_Conversion_Time  bus_time   = INA238_TIME_1052_US;
    INA238_Conversion_Time  shunt_time = INA238_TIME_1052_US;
    INA238_Conversion_Time  temp_time  = INA238_TIME_1052_US;
    INA238_Mode             mode       = INA238_SHUNT_BUS_TEMP_CONTINUOUS;
};
//------------------------------------------------------------------------------------------------
struct INA238_Alert_Config
{
    bool latched          = false;
    bool conversion_ready = false;
    bool averaged         = false;
    bool active_high      = false;
};
//------------------------------------------------------------------------------------------------
struct INA238_Status
{
    bool math_overflow;
    bool temperature_over_limit;
    bool shunt_over_limit;
    bool shunt_under_limit;
    bool bus_over_limit;
    bool bus_under_limit;
    bool power_over_limit;
    bool conversion_ready;
    bool memory_ok;
};
//------------------------------------------------------------------------------------------------
template <class I2C>
class Sensor_INA238
{
    static constexpr uint8_t DEFAULT_ADDRESS = 0x40;
public:
    explicit Sensor_INA238(uint8_t address = DEFAULT_ADDRESS);
    explicit Sensor_INA238(I2C &, uint8_t address = DEFAULT_ADDRESS);

    ResultCode identify() const;
    ResultCode reset();
    ResultCode set_config(const INA238_Config &config) const;
    ResultCode get_config(INA238_Config &config) const;
    ResultCode set_shunt_range(INA238_Shunt_Range range);
    ResultCode get_shunt_range(INA238_Shunt_Range &range) const;
    ResultCode set_conversion_delay(uint16_t milliseconds) const;
    ResultCode get_conversion_delay(uint16_t &milliseconds) const;
    ResultCode calibrate(uint32_t shunt_microohms, uint16_t current_lsb_microamps);

    ResultCode get_bus_voltage(uint32_t &millivolts) const;
    ResultCode get_shunt_voltage(int32_t &microvolts) const;
    ResultCode get_temperature(Temperature &temp) const;
    ResultCode get_current(int32_t &microamps) const;
    ResultCode get_power(uint32_t &milliwatts) const;

    ResultCode set_alert_config(const INA238_Alert_Config &config) const;
    ResultCode read_status(INA238_Status &status) const;
    ResultCode set_shunt_voltage_upper_limit(int32_t microvolts) const;
    ResultCode set_shunt_voltage_lower_limit(int32_t microvolts) const;
    ResultCode set_bus_voltage_upper_limit(uint32_t millivolts) const;
    ResultCode set_bus_voltage_lower_limit(uint32_t millivolts) const;
    ResultCode set_temperature_limit(int32_t millis_celsius) const;
    ResultCode set_power_limit(uint32_t milliwatts) const;

private:
    enum Register : uint8_t
    {
        REG_CONFIG          = 0x00,
        REG_ADC_CONFIG      = 0x01,
        REG_SHUNT_CAL       = 0x02,
        REG_SHUNT_VOLTAGE   = 0x04,
        REG_BUS_VOLTAGE     = 0x05,
        REG_DIE_TEMP        = 0x06,
        REG_CURRENT         = 0x07,
        REG_POWER           = 0x08,
        REG_DIAG_ALERT      = 0x0B,
        REG_SHUNT_OVER      = 0x0C,
        REG_SHUNT_UNDER     = 0x0D,
        REG_BUS_OVER        = 0x0E,
        REG_BUS_UNDER       = 0x0F,
        REG_TEMP_LIMIT      = 0x10,
        REG_POWER_LIMIT     = 0x11,
        REG_MANUFACTURER_ID = 0x3E,
        REG_DEVICE_ID       = 0x3F
    };

    static constexpr uint8_t  CFG_RESET       = 15;
    static constexpr uint8_t  CFG_RANGE       = 4;
    static constexpr uint8_t  CFG_DELAY_SHIFT = 6;
    static constexpr uint16_t CFG_DELAY_MASK  = 0xFFu << CFG_DELAY_SHIFT;
    static constexpr uint8_t  ADC_MODE_SHIFT  = 12;
    static constexpr uint8_t  ADC_BUS_SHIFT   = 9;
    static constexpr uint8_t  ADC_SHUNT_SHIFT = 6;
    static constexpr uint8_t  ADC_TEMP_SHIFT  = 3;
    static constexpr uint8_t  ADC_FIELD_MASK  = _bits(0, 1, 2);
    static constexpr uint8_t  ADC_MODE_MASK   = _bits(0, 1, 2, 3);

    const uint8_t address;
    uint16_t current_lsb_microamps = 0;

    static ResultCode _ensure_i2c();
    ResultCode _read_data(Register reg, uint8_t *data, uint8_t size) const;
    ResultCode _read(Register reg, uint16_t &value) const;
    ResultCode _write(Register reg, uint16_t value) const;
    ResultCode _get_shunt_step(uint8_t &quarter_microvolts) const;
    ResultCode _set_shunt_limit(Register reg, int32_t microvolts) const;
    ResultCode _set_bus_limit(Register reg, uint32_t millivolts) const;
};
//------------------------------------------------------------------------------------------------
#include "INA238.tpp"
//------------------------------------------------------------------------------------------------
#endif
