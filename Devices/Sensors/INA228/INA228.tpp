/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: INA228.tpp
 *
 * WARNING! This file is included from INA228.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
/**
 * @brief Construct a driver for a sensor at a known 7-bit I2C address (0x40 through 0x4F).
 */
template <class I2C>
Sensor_INA228 <I2C> :: Sensor_INA228(uint8_t address) : address(address)
{
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Deduce the static I2C interface from a bus object.
 */
template <class I2C>
Sensor_INA228 <I2C> :: Sensor_INA228(I2C &, uint8_t address) : Sensor_INA228(address)
{
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Check the TI manufacturer ID and the INA228 die ID, independent of device revision.
 * @return OK, ERR_INVALID if the identifiers differ, or an I2C error.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: identify() const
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
    return (id >> 4) == 0x228 ? OK : ERR_INVALID;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Reset the INA228 to its power-up defaults.
 * @return OK if the reset command was written, or an I2C error.
 *
 * Discards the current scale before sending the reset command. Calibrate again
 * before reading current or power.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: reset()
{
    current_lsb_microamps = 0;
    return _write(REG_CONFIG, static_cast <uint16_t> (_bit(CFG_RESET)));
}
//------------------------------------------------------------------------------------------------
/** @brief Clear the energy and charge accumulators and retain the measurement settings. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: reset_accumulators() const
{
    return _update_config(0, _bit(CFG_RESET_ACC));
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Select which inputs are measured, the conversion mode, times and averaging.
 * @param config ADC settings to write.
 *
 * Writing the settings interrupts any conversion in progress. Selecting a
 * single-shot mode starts one new sequence. Selecting a continuous mode
 * starts repeated sequences.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_config(const INA228_Config &config) const
{
    uint16_t value = static_cast <uint16_t> (config.mode & ADC_MODE_MASK) << ADC_MODE_SHIFT;
    value |= (config.bus_time & ADC_FIELD_MASK) << ADC_BUS_SHIFT;
    value |= (config.shunt_time & ADC_FIELD_MASK) << ADC_SHUNT_SHIFT;
    value |= (config.temp_time & ADC_FIELD_MASK) << ADC_TEMP_SHIFT;
    value |= config.averaging & ADC_FIELD_MASK;
    return _write(REG_ADC_CONFIG, value);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read the ADC settings. Both shutdown encodings map to INA228_POWER_DOWN.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_config(INA228_Config &config) const
{
    uint16_t value;
    ResultCode result = _read(REG_ADC_CONFIG, value);
    if(result != OK)
        return result;

    const uint8_t mode = value >> ADC_MODE_SHIFT;
    config.mode = mode == 0x8 ? INA228_POWER_DOWN : static_cast <INA228_Mode> (mode);
    config.bus_time = static_cast <INA228_Conversion_Time> ((value >> ADC_BUS_SHIFT) & ADC_FIELD_MASK);
    config.shunt_time = static_cast <INA228_Conversion_Time> ((value >> ADC_SHUNT_SHIFT) & ADC_FIELD_MASK);
    config.temp_time = static_cast <INA228_Conversion_Time> ((value >> ADC_TEMP_SHIFT) & ADC_FIELD_MASK);
    config.averaging = static_cast <INA228_Averaging> (value & ADC_FIELD_MASK);
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Select the shunt ADC range and preserve the other measurement settings.
 *
 * After changing the range, calibrate again and program the shunt voltage
 * thresholds for the new range before using the results or ALERT.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_shunt_range(INA228_Shunt_Range range)
{
    uint16_t value;
    ResultCode result = _read(REG_CONFIG, value);
    if(result != OK)
        return result;

    const bool narrow = range == INA228_RANGE_40960_UV;
    if(test_bit(value, CFG_RANGE) == narrow)
        return OK;

    value &= CFG_SETTINGS_MASK;
    if(narrow)
        set_bit(value, CFG_RANGE);
    else
        clr_bit(value, CFG_RANGE);

    current_lsb_microamps = 0;
    return _write(REG_CONFIG, value);
}
//------------------------------------------------------------------------------------------------
/** @brief Read the shunt ADC range from CONFIG. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_shunt_range(INA228_Shunt_Range &range) const
{
    uint16_t value;
    ResultCode result = _read(REG_CONFIG, value);
    if(result != OK)
        return result;

    range = test_bit(value, CFG_RANGE) ? INA228_RANGE_40960_UV : INA228_RANGE_163840_UV;
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Set the initial ADC conversion delay and preserve the other measurement settings.
 * @param milliseconds Even delay in milliseconds from 0 through 510.
 * @return OK, ERR_BAD_PARAMETER for an unrepresentable delay, or an I2C error.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_conversion_delay(uint16_t milliseconds) const
{
    if(milliseconds > 510 || test_bit(milliseconds, 0))
        return ERR_BAD_PARAMETER;

    return _update_config(CFG_DELAY_MASK, (milliseconds / 2) << CFG_DELAY_SHIFT);
}
//------------------------------------------------------------------------------------------------
/** @brief Read the initial ADC conversion delay in milliseconds. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_conversion_delay(uint16_t &milliseconds) const
{
    uint16_t value;
    ResultCode result = _read(REG_CONFIG, value);
    if(result != OK)
        return result;

    milliseconds = ((value & CFG_DELAY_MASK) >> CFG_DELAY_SHIFT) * 2;
    return OK;
}
//------------------------------------------------------------------------------------------------
/** @brief Enable or disable compensation using the die temperature and the shunt coefficient. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_temperature_compensation(bool enabled) const
{
    return _update_config(_bit(CFG_TEMP_COMP), enabled ? _bit(CFG_TEMP_COMP) : 0);
}
//------------------------------------------------------------------------------------------------
/** @brief Read whether shunt temperature compensation is enabled. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_temperature_compensation(bool &enabled) const
{
    uint16_t value;
    const ResultCode result = _read(REG_CONFIG, value);
    if(result != OK)
        return result;

    enabled = test_bit(value, CFG_TEMP_COMP);
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Set the shunt temperature coefficient relative to 25 °C.
 * @param ppm_per_celsius Coefficient from 0 to 16383 ppm/°C.
 * @return OK on success, ERR_BAD_PARAMETER if the coefficient exceeds the register range,
 *         or an I2C error.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_shunt_temperature_coefficient(uint16_t ppm_per_celsius) const
{
    if(ppm_per_celsius > SHUNT_TEMPCO_MAX)
        return ERR_BAD_PARAMETER;

    return _write(REG_SHUNT_TEMPCO, ppm_per_celsius);
}
//------------------------------------------------------------------------------------------------
/** @brief Read the shunt temperature coefficient in ppm/°C. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_shunt_temperature_coefficient(uint16_t &ppm_per_celsius) const
{
    return _read(REG_SHUNT_TEMPCO, ppm_per_celsius);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Calculate and write the INA228 calibration factor for the selected shunt range.
 * @param shunt_microohms Resistance of the external shunt in microohms.
 * @param lsb_microamps Microamps represented by one count of the signed current register.
 * @return OK on success, ERR_BAD_PARAMETER if the rounded calibration factor is
 *         outside 1 to 32767, or an I2C error.
 *
 * A successful write stores the current scale for this driver object.
 * Wait for a new conversion before reading current or power. Clear the
 * accumulators to start a new measurement interval after changing the scale.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: calibrate(uint32_t shunt_microohms, uint16_t lsb_microamps)
{
    INA228_Shunt_Range range;
    ResultCode result = get_shunt_range(range);
    if(result != OK)
        return result;

    // 13107.2e6 * R[ohms] * LSB[amps] equals (1024 / 78125) * R[microohms] * LSB[microamps].
    static constexpr uint32_t CAL_DIVISOR = 78125;
    const uint16_t factor = range == INA228_RANGE_40960_UV ? 4096 : 1024;
    const uint64_t product = static_cast <uint64_t> (shunt_microohms) * lsb_microamps * factor;
    const uint64_t calibration = (product + CAL_DIVISOR / 2) / CAL_DIVISOR;
    if(calibration == 0 || calibration > INT16_MAX)
        return ERR_BAD_PARAMETER;

    current_lsb_microamps = 0;
    result = _write(REG_SHUNT_CAL, static_cast <uint16_t> (calibration));
    if(result == OK)
        current_lsb_microamps = lsb_microamps;
    return result;
}
//------------------------------------------------------------------------------------------------
/** @brief Read the last bus voltage in microvolts, rounded down from 195.3125 µV per count. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_bus_voltage(uint32_t &microvolts) const
{
    uint32_t value;
    const ResultCode result = _read_24(REG_BUS_VOLTAGE, value);
    if(result != OK)
        return result;

    microvolts = (value >> 4) * 3125UL / 16;
    return OK;
}
//------------------------------------------------------------------------------------------------
/** @brief Read the last signed shunt voltage in nanovolts, truncated toward zero. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_shunt_voltage(int32_t &nanovolts) const
{
    INA228_Shunt_Range range;
    ResultCode result = get_shunt_range(range);
    if(result != OK)
        return result;

    int32_t counts;
    result = _read_signed_20(REG_SHUNT_VOLTAGE, counts);
    if(result != OK)
        return result;

    nanovolts = counts * 625 / (range == INA228_RANGE_40960_UV ? 8 : 2);
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read the last die temperature in millidegrees Celsius.
 * @param[out] temp The result in millis_celsius. On error valid is cleared
 *                  and millis_celsius is preserved.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_temperature(Temperature &temp) const
{
    uint16_t value;
    ResultCode result = _read(REG_DIE_TEMP, value);
    temp.valid = result == OK;
    if(result != OK)
        return result;

    temp.millis_celsius = static_cast <int32_t> (static_cast <int16_t> (value)) * 125 / 16;
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read the last signed current in microamps.
 * @return OK, ERR_BAD_MODE if calibration is required, or an I2C error.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_current(int64_t &microamps) const
{
    if(!current_lsb_microamps)
        return ERR_BAD_MODE;

    int32_t counts;
    const ResultCode result = _read_signed_20(REG_CURRENT, counts);
    if(result != OK)
        return result;

    microamps = static_cast <int64_t> (counts) * current_lsb_microamps;
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read the last unsigned power in milliwatts, rounded down.
 * @return OK, ERR_BAD_MODE if calibration is required, or an I2C error.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_power(uint32_t &milliwatts) const
{
    if(!current_lsb_microamps)
        return ERR_BAD_MODE;

    uint32_t counts;
    const ResultCode result = _read_24(REG_POWER, counts);
    if(result != OK)
        return result;

    // 3.2 µW per count for each µA of current scale.
    milliwatts = static_cast <uint64_t> (counts) * current_lsb_microamps * 2 / 625;
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read accumulated energy in microjoules during continuous conversions.
 *
 * Reading ENERGY clears the chip's energy overflow flag. Read status first
 * when checking for overflow. A successful calibration is required.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_energy(uint64_t &microjoules) const
{
    if(!current_lsb_microamps)
        return ERR_BAD_MODE;

    uint64_t counts;
    const ResultCode result = _read_40(REG_ENERGY, counts);
    if(result != OK)
        return result;

    // The energy scale is 51.2 µJ per count for each µA of current scale.
    microjoules = counts * current_lsb_microamps * 256 / 5;
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read accumulated signed charge in microcoulombs during continuous conversions.
 *
 * Reading CHARGE clears the chip's charge overflow flag. Read status first
 * when checking for overflow. A successful calibration is required.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: get_charge(int64_t &microcoulombs) const
{
    if(!current_lsb_microamps)
        return ERR_BAD_MODE;

    uint64_t value;
    const ResultCode result = _read_40(REG_CHARGE, value);
    if(result != OK)
        return result;

    constexpr uint64_t sign = 1ULL << 39;
    const int64_t counts = static_cast <int64_t> (value ^ sign) - static_cast <int64_t> (sign);
    microcoulombs = counts * current_lsb_microamps;
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Configure how the open-drain ALERT pin reports thresholds and conversion completion.
 * @param config Polarity, latching, averaged threshold comparison and conversion-ready signaling.
 *
 * Writing DIAG_ALRT clears latched flags. Read the status first if they are needed.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_alert_config(const INA228_Alert_Config &config) const
{
    static constexpr uint8_t LATCHED     = 15;
    static constexpr uint8_t READY       = 14;
    static constexpr uint8_t AVERAGE     = 13;
    static constexpr uint8_t ACTIVE_HIGH = 12;

    uint16_t value = 0;
    if(config.latched)
        set_bit(value, LATCHED);
    if(config.conversion_ready)
        set_bit(value, READY);
    if(config.averaged)
        set_bit(value, AVERAGE);
    if(config.active_high)
        set_bit(value, ACTIVE_HIGH);
    return _write(REG_DIAG_ALERT, value);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read all threshold and diagnostic flags in one register access.
 * @param[out] status Flags returned on success.
 *
 * The read clears the conversion-ready flag and any latched threshold alerts.
 * Math overflow indicates that current and power can be invalid. A false
 * memory_ok flag indicates a trim-memory checksum error. Energy and charge
 * overflow flags clear when their respective accumulator registers are read.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: read_status(INA228_Status &status) const
{
    uint16_t value;
    ResultCode result = _read(REG_DIAG_ALERT, value);
    if(result != OK)
        return result;

    status.energy_overflow        = test_bit(value, 11);
    status.charge_overflow        = test_bit(value, 10);
    status.math_overflow          = test_bit(value, 9);
    status.temperature_over_limit = test_bit(value, 7);
    status.shunt_over_limit       = test_bit(value, 6);
    status.shunt_under_limit      = test_bit(value, 5);
    status.bus_over_limit         = test_bit(value, 4);
    status.bus_under_limit        = test_bit(value, 3);
    status.power_over_limit       = test_bit(value, 2);
    status.conversion_ready       = test_bit(value, 1);
    status.memory_ok              = test_bit(value, 0);
    return OK;
}
//------------------------------------------------------------------------------------------------
/** @brief Set the signed upper shunt voltage threshold in nanovolts. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_shunt_voltage_upper_limit(int32_t nanovolts) const
{
    return _set_shunt_limit(REG_SHUNT_OVER, nanovolts);
}
//------------------------------------------------------------------------------------------------
/** @brief Set the signed lower shunt voltage threshold in nanovolts. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_shunt_voltage_lower_limit(int32_t nanovolts) const
{
    return _set_shunt_limit(REG_SHUNT_UNDER, nanovolts);
}
//------------------------------------------------------------------------------------------------
/** @brief Set the upper bus voltage threshold in microvolts. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_bus_voltage_upper_limit(uint32_t microvolts) const
{
    return _set_bus_limit(REG_BUS_OVER, microvolts);
}
//------------------------------------------------------------------------------------------------
/** @brief Set the lower bus voltage threshold in microvolts. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_bus_voltage_lower_limit(uint32_t microvolts) const
{
    return _set_bus_limit(REG_BUS_UNDER, microvolts);
}
//------------------------------------------------------------------------------------------------
/** @brief Set the signed upper die temperature threshold in millidegrees Celsius. */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_temperature_limit(int32_t millis_celsius) const
{
    if(millis_celsius < -256000L || millis_celsius >= 256000L)
        return ERR_BAD_PARAMETER;

    const int32_t counts = millis_celsius * 16 / 125;
    return _write(REG_TEMP_LIMIT, static_cast <uint16_t> (counts));
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Set the upper power threshold in milliwatts, using the current calibration.
 * @return OK, ERR_BAD_MODE if calibration is required, ERR_BAD_PARAMETER if the threshold
 *         exceeds the register range, or an I2C error.
 */
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: set_power_limit(uint32_t milliwatts) const
{
    if(!current_lsb_microamps)
        return ERR_BAD_MODE;

    // One limit count is 256 power counts, each at 2/625 mW per µA of current scale.
    const uint64_t counts = static_cast <uint64_t> (milliwatts) * 625 / (512UL * current_lsb_microamps);
    if(counts > UINT16_MAX)
        return ERR_BAD_PARAMETER;

    return _write(REG_POWER_LIMIT, static_cast <uint16_t> (counts));
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: _update_config(uint16_t mask, uint16_t settings) const
{
    uint16_t value;
    const ResultCode result = _read(REG_CONFIG, value);
    if(result != OK)
        return result;

    return _write(REG_CONFIG, (value & CFG_SETTINGS_MASK & ~mask) | settings);
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: _set_shunt_limit(Register reg, int32_t nanovolts) const
{
    INA228_Shunt_Range range;
    const ResultCode result = get_shunt_range(range);
    if(result != OK)
        return result;

    const int32_t step = range == INA228_RANGE_40960_UV ? 1250 : 5000;
    const int32_t full_scale = 32768L * step;
    if(nanovolts < -full_scale || nanovolts >= full_scale)
        return ERR_BAD_PARAMETER;

    return _write(reg, static_cast <uint16_t> (nanovolts / step));
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: _set_bus_limit(Register reg, uint32_t microvolts) const
{
    const uint32_t counts = microvolts / 3125;
    if(counts > INT16_MAX)
        return ERR_BAD_PARAMETER;

    return _write(reg, static_cast <uint16_t> (counts));
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: _ensure_i2c()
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
ResultCode Sensor_INA228 <I2C> :: _read_data(Register reg, uint8_t *data, uint8_t size) const
{
    ResultCode result = _ensure_i2c();
    if(result != OK)
        return result;

    const uint8_t pointer = reg;
    result = I2C :: send(address, &pointer, 1);
    if(result != OK)
        return result;

    return I2C :: receive(address, data, size);
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: _read(Register reg, uint16_t &value) const
{
    uint8_t data[2];
    ResultCode result = _read_data(reg, data, sizeof(data));
    if(result != OK)
        return result;

    value = (static_cast <uint16_t> (data[0]) << 8) | data[1];
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: _read_24(Register reg, uint32_t &value) const
{
    uint8_t data[3];
    const ResultCode result = _read_data(reg, data, sizeof(data));
    if(result != OK)
        return result;

    value = (static_cast <uint32_t> (data[0]) << 16)
          | (static_cast <uint16_t> (data[1]) << 8) | data[2];
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: _read_40(Register reg, uint64_t &value) const
{
    uint8_t data[5];
    const ResultCode result = _read_data(reg, data, sizeof(data));
    if(result != OK)
        return result;

    const uint32_t low = (static_cast <uint32_t> (data[1]) << 24)
                       | (static_cast <uint32_t> (data[2]) << 16)
                       | (static_cast <uint16_t> (data[3]) << 8) | data[4];
    value = (static_cast <uint64_t> (data[0]) << 32) | low;
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: _read_signed_20(Register reg, int32_t &counts) const
{
    uint32_t value;
    const ResultCode result = _read_24(reg, value);
    if(result != OK)
        return result;

    constexpr uint32_t sign = 1UL << 19;
    counts = static_cast <int32_t> ((value >> 4) ^ sign) - static_cast <int32_t> (sign);
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class I2C>
ResultCode Sensor_INA228 <I2C> :: _write(Register reg, uint16_t value) const
{
    ResultCode result = _ensure_i2c();
    if(result != OK)
        return result;

    const uint8_t data[3] = {reg, static_cast <uint8_t> (value >> 8), static_cast <uint8_t> (value)};
    return I2C :: send(address, data, sizeof(data));
}
