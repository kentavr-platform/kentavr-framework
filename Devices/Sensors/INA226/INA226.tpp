/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: INA226.tpp
 *
 * WARNING! This file is included from INA226.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
/** @brief Construct a driver for a 7-bit I2C address from 0x40 through 0x4F. */
template <class I2C>
Sensor_INA226 <I2C> :: Sensor_INA226(uint8_t address) : address(address)
{
}
//------------------------------------------------------------------------------------------------
/** @brief Deduce the static I2C interface from the bus object. */
template <class I2C>
Sensor_INA226 <I2C> :: Sensor_INA226(I2C &, uint8_t address) : Sensor_INA226(address)
{
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Check the TI manufacturer ID and INA226 die ID independently of revision.
 * @return OK on success, ERR_INVALID for mismatched IDs, or an I2C error.
 */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: identify() const
{
    uint16_t id;
    ResultCode result = _read(REG_MANUFACTURER_ID, id);
    if(result != OK)
        return result;
    if(id != 0x5449)
        return ERR_INVALID;

    result = _read(REG_DEVICE_ID, id);
    if(result != OK)
        return result;

    return (id >> 4) == 0x226 ? OK : ERR_INVALID;
}
//------------------------------------------------------------------------------------------------
/** @brief Reset the device to its power-up defaults and discard the current scale. */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: reset()
{
    current_lsb_microamps = 0;
    return _write(REG_CONFIG, CFG_RESERVED | _bit(CFG_RESET));
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Set conversion mode, times and averaging.
 *
 * The write interrupts the current conversion. Selecting a single-shot mode
 * starts one new sequence. Selecting a continuous mode starts repeated sequences.
 */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: set_config(const INA226_Config &config) const
{
    uint16_t value = CFG_RESERVED;
    value |= (config.averaging & CFG_FIELD_MASK) << CFG_AVG_SHIFT;
    value |= (config.bus_time & CFG_FIELD_MASK) << CFG_BUS_SHIFT;
    value |= (config.shunt_time & CFG_FIELD_MASK) << CFG_SHUNT_SHIFT;
    value |= config.mode & CFG_FIELD_MASK;
    return _write(REG_CONFIG, value);
}
//------------------------------------------------------------------------------------------------
/** @brief Read conversion settings. Both shutdown encodings map to INA226_POWER_DOWN. */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: get_config(INA226_Config &config) const
{
    uint16_t value;
    const ResultCode result = _read(REG_CONFIG, value);
    if(result != OK)
        return result;

    const uint8_t mode = value & CFG_FIELD_MASK;
    config.mode = mode == 0x4 ? INA226_POWER_DOWN : static_cast <INA226_Mode> (mode);
    config.averaging = static_cast <INA226_Averaging> ((value >> CFG_AVG_SHIFT) & CFG_FIELD_MASK);
    config.bus_time = static_cast <INA226_Conversion_Time> ((value >> CFG_BUS_SHIFT) & CFG_FIELD_MASK);
    config.shunt_time = static_cast <INA226_Conversion_Time> ((value >> CFG_SHUNT_SHIFT) & CFG_FIELD_MASK);
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Calculate and write the INA226 current and power calibration factor.
 * @param shunt_microohms Resistance of the external shunt in microohms.
 * @param lsb_microamps Microamps per count of the signed current register.
 * @return OK on success, ERR_BAD_PARAMETER for a zero input or an unrepresentable
 *         calibration factor, or an I2C error.
 *
 * A successful write stores the scale for this object. Wait for a new
 * conversion before reading current or power.
 */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: calibrate(uint32_t shunt_microohms, uint16_t lsb_microamps)
{
    if(!shunt_microohms || !lsb_microamps)
        return ERR_BAD_PARAMETER;

    // 0.00512 / (R[ohms] * LSB[amps]) = 5120000000 / (R[µΩ] * LSB[µA]).
    const uint64_t product = static_cast <uint64_t> (shunt_microohms) * lsb_microamps;
    const uint64_t calibration = (5120000000ULL + product / 2) / product;
    if(calibration == 0 || calibration > INT16_MAX)
        return ERR_BAD_PARAMETER;

    current_lsb_microamps = 0;
    const ResultCode result = _write(REG_CALIBRATION, static_cast <uint16_t> (calibration));
    if(result == OK)
        current_lsb_microamps = lsb_microamps;
    return result;
}
//------------------------------------------------------------------------------------------------
/** @brief Read bus voltage in millivolts, rounded down from 1.25 mV per count. */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: get_bus_voltage(uint32_t &millivolts) const
{
    uint16_t value;
    const ResultCode result = _read(REG_BUS_VOLTAGE, value);
    if(result != OK)
        return result;

    millivolts = static_cast <uint32_t> (value) * 5 / 4;
    return OK;
}
//------------------------------------------------------------------------------------------------
/** @brief Read signed shunt voltage in microvolts, truncated toward zero from 2.5 µV per count. */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: get_shunt_voltage(int32_t &microvolts) const
{
    uint16_t value;
    const ResultCode result = _read(REG_SHUNT_VOLTAGE, value);
    if(result != OK)
        return result;

    microvolts = static_cast <int32_t> (static_cast <int16_t> (value)) * 5 / 2;
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read signed current in microamps.
 * @return OK on success, ERR_BAD_MODE if calibration is required, or an I2C error.
 */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: get_current(int32_t &microamps) const
{
    if(!current_lsb_microamps)
        return ERR_BAD_MODE;

    uint16_t value;
    const ResultCode result = _read(REG_CURRENT, value);
    if(result != OK)
        return result;

    microamps = static_cast <int32_t> (static_cast <int16_t> (value)) * current_lsb_microamps;
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read unsigned power in milliwatts, rounded down.
 * @return OK on success, ERR_BAD_MODE if calibration is required, or an I2C error.
 */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: get_power(uint32_t &milliwatts) const
{
    if(!current_lsb_microamps)
        return ERR_BAD_MODE;

    uint16_t value;
    const ResultCode result = _read(REG_POWER, value);
    if(result != OK)
        return result;

    // One power count represents 25 µW for each µA of current scale.
    milliwatts = static_cast <uint32_t> (value) * current_lsb_microamps / 40;
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Select the threshold function, ALERT behavior and conversion-ready signaling.
 *
 * The selected threshold function uses the single shared Alert Limit register.
 * Use the corresponding limit setter to write its threshold.
 */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: set_alert_config(const INA226_Alert_Config &config) const
{
    static constexpr uint8_t READY = 10;
    static constexpr uint8_t ACTIVE_HIGH = 1;
    static constexpr uint8_t LATCHED = 0;

    uint16_t value = config.function;
    if(config.conversion_ready)
        set_bit(value, READY);
    if(config.active_high)
        set_bit(value, ACTIVE_HIGH);
    if(config.latched)
        set_bit(value, LATCHED);
    return _write(REG_MASK_ENABLE, value);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read threshold, conversion-ready and arithmetic overflow flags in one access.
 *
 * The read clears conversion-ready and acknowledges a latched threshold alert.
 * Math overflow indicates that current and power can be invalid.
 */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: read_status(INA226_Status &status) const
{
    uint16_t value;
    const ResultCode result = _read(REG_MASK_ENABLE, value);
    if(result != OK)
        return result;

    status.limit_alert      = test_bit(value, 4);
    status.conversion_ready = test_bit(value, 3);
    status.math_overflow    = test_bit(value, 2);
    return OK;
}
//------------------------------------------------------------------------------------------------
/** @brief Write the shared threshold in signed microvolts for a shunt alert. */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: set_shunt_voltage_limit(int32_t microvolts) const
{
    if(microvolts < -81920L || microvolts >= 81920L)
        return ERR_BAD_PARAMETER;

    return _write(REG_ALERT_LIMIT, static_cast <uint16_t> (microvolts * 2 / 5));
}
//------------------------------------------------------------------------------------------------
/** @brief Write the shared threshold in millivolts for a bus voltage alert. */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: set_bus_voltage_limit(uint32_t millivolts) const
{
    if(millivolts >= 40960UL)
        return ERR_BAD_PARAMETER;

    return _write(REG_ALERT_LIMIT, static_cast <uint16_t> (millivolts * 4 / 5));
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Write the shared threshold in milliwatts for a power alert.
 * @return OK on success, ERR_BAD_MODE if calibration is required,
 *         ERR_BAD_PARAMETER if the threshold exceeds the register range,
 *         or an I2C error.
 */
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: set_power_limit(uint32_t milliwatts) const
{
    if(!current_lsb_microamps)
        return ERR_BAD_MODE;

    const uint64_t counts = static_cast <uint64_t> (milliwatts) * 40 / current_lsb_microamps;
    if(counts > UINT16_MAX)
        return ERR_BAD_PARAMETER;

    return _write(REG_ALERT_LIMIT, static_cast <uint16_t> (counts));
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: _ensure_i2c()
{
    using Mode = decltype(I2C :: get_mode());

    const Mode mode = I2C :: get_mode();
    if(mode == Mode :: I2C_DISABLED)
        return I2C :: init_master(100000);
    if(mode != Mode :: I2C_MASTER)
        return ERR_BAD_MODE;

    return OK;
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: _read(Register reg, uint16_t &value) const
{
    ResultCode result = _ensure_i2c();
    if(result != OK)
        return result;

    const uint8_t pointer = reg;
    result = I2C :: send(address, &pointer, 1);
    if(result != OK)
        return result;

    uint8_t data[2];
    result = I2C :: receive(address, data, sizeof(data));
    if(result != OK)
        return result;

    value = (static_cast <uint16_t> (data[0]) << 8) | data[1];
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA226 <I2C> :: _write(Register reg, uint16_t value) const
{
    const ResultCode result = _ensure_i2c();
    if(result != OK)
        return result;

    const uint8_t data[3] = {reg, static_cast <uint8_t> (value >> 8), static_cast <uint8_t> (value)};
    return I2C :: send(address, data, sizeof(data));
}
