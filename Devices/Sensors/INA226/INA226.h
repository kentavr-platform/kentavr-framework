/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: INA226.h
//----------------------------------------------------------------------------------------------*/
#ifndef INA226_H
#define INA226_H
//------------------------------------------------------------------------------------------------
enum INA226_Mode : uint8_t
{
    INA226_POWER_DOWN            = 0x0,
    INA226_SHUNT_SINGLE_SHOT     = 0x1,
    INA226_BUS_SINGLE_SHOT       = 0x2,
    INA226_SHUNT_BUS_SINGLE_SHOT = 0x3,
    INA226_SHUNT_CONTINUOUS      = 0x5,
    INA226_BUS_CONTINUOUS        = 0x6,
    INA226_SHUNT_BUS_CONTINUOUS  = 0x7
};
//------------------------------------------------------------------------------------------------
enum INA226_Averaging : uint8_t
{
    INA226_AVG_1,
    INA226_AVG_4,
    INA226_AVG_16,
    INA226_AVG_64,
    INA226_AVG_128,
    INA226_AVG_256,
    INA226_AVG_512,
    INA226_AVG_1024
};
//------------------------------------------------------------------------------------------------
enum INA226_Conversion_Time : uint8_t
{
    INA226_TIME_140_US,
    INA226_TIME_204_US,
    INA226_TIME_332_US,
    INA226_TIME_588_US,
    INA226_TIME_1100_US,
    INA226_TIME_2116_US,
    INA226_TIME_4156_US,
    INA226_TIME_8244_US
};
//------------------------------------------------------------------------------------------------
struct INA226_Config
{
    INA226_Averaging        averaging  = INA226_AVG_1;
    INA226_Conversion_Time  bus_time   = INA226_TIME_1100_US;
    INA226_Conversion_Time  shunt_time = INA226_TIME_1100_US;
    INA226_Mode             mode       = INA226_SHUNT_BUS_CONTINUOUS;
};
//------------------------------------------------------------------------------------------------
enum INA226_Alert_Function : uint16_t
{
    INA226_ALERT_NONE        = 0,
    INA226_ALERT_SHUNT_OVER  = 1u << 15,
    INA226_ALERT_SHUNT_UNDER = 1u << 14,
    INA226_ALERT_BUS_OVER    = 1u << 13,
    INA226_ALERT_BUS_UNDER   = 1u << 12,
    INA226_ALERT_POWER_OVER  = 1u << 11
};
//------------------------------------------------------------------------------------------------
struct INA226_Alert_Config
{
    INA226_Alert_Function function = INA226_ALERT_NONE;
    bool latched                   = false;
    bool conversion_ready          = false;
    bool active_high               = false;
};
//------------------------------------------------------------------------------------------------
struct INA226_Status
{
    bool limit_alert;
    bool conversion_ready;
    bool math_overflow;
};
//------------------------------------------------------------------------------------------------
template <class I2C>
class Sensor_INA226
{
    static constexpr uint8_t DEFAULT_ADDRESS = 0x40;
public:
    explicit Sensor_INA226(uint8_t address = DEFAULT_ADDRESS);
    explicit Sensor_INA226(I2C &, uint8_t address = DEFAULT_ADDRESS);

    ResultCode identify() const;
    ResultCode reset();
    ResultCode set_config(const INA226_Config &config) const;
    ResultCode get_config(INA226_Config &config) const;
    ResultCode calibrate(uint32_t shunt_microohms, uint16_t lsb_microamps);

    ResultCode get_bus_voltage(uint32_t &millivolts) const;
    ResultCode get_shunt_voltage(int32_t &microvolts) const;
    ResultCode get_current(int32_t &microamps) const;
    ResultCode get_power(uint32_t &milliwatts) const;

    ResultCode set_alert_config(const INA226_Alert_Config &config) const;
    ResultCode read_status(INA226_Status &status) const;
    ResultCode set_shunt_voltage_limit(int32_t microvolts) const;
    ResultCode set_bus_voltage_limit(uint32_t millivolts) const;
    ResultCode set_power_limit(uint32_t milliwatts) const;

private:
    enum Register : uint8_t
    {
        REG_CONFIG          = 0x00,
        REG_SHUNT_VOLTAGE   = 0x01,
        REG_BUS_VOLTAGE     = 0x02,
        REG_POWER           = 0x03,
        REG_CURRENT         = 0x04,
        REG_CALIBRATION     = 0x05,
        REG_MASK_ENABLE     = 0x06,
        REG_ALERT_LIMIT     = 0x07,
        REG_MANUFACTURER_ID = 0xFE,
        REG_DEVICE_ID       = 0xFF
    };

    static constexpr uint8_t  CFG_RESET        = 15;
    static constexpr uint16_t CFG_RESERVED     = _bit(14);  // Reserved bits match the power-up value.
    static constexpr uint8_t  CFG_AVG_SHIFT    = 9;
    static constexpr uint8_t  CFG_BUS_SHIFT    = 6;
    static constexpr uint8_t  CFG_SHUNT_SHIFT  = 3;
    static constexpr uint8_t  CFG_FIELD_MASK   = _bits(0, 1, 2);

    const uint8_t address;
    uint16_t current_lsb_microamps = 0;

    static ResultCode _ensure_i2c();
    ResultCode _read(Register reg, uint16_t &value) const;
    ResultCode _write(Register reg, uint16_t value) const;
};
//------------------------------------------------------------------------------------------------
#include "INA226.tpp"
//------------------------------------------------------------------------------------------------
#endif
