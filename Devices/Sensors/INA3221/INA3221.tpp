/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: INA3221.tpp
 *
 * WARNING! This file is included from INA3221.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
/**
 * @brief Initialize channel[0..2] for INA3221 inputs CH1 through CH3.
 * @param address 7-bit I2C address.
 * @pre address is from 0x40 through 0x43.
 */
template <class I2C>
Sensor_INA3221 <I2C> :: Sensor_INA3221(uint8_t address)
    : channel{Channel(0, address), Channel(1, address), Channel(2, address)},
      address(address)
{
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Deduce the I2C type from a bus object.
 *
 * The bus object is used for type deduction. Register transfers use the static
 * API of the deduced bus type.
 * @param address 7-bit I2C address.
 * @pre address is from 0x40 through 0x43.
 */
template <class I2C>
Sensor_INA3221 <I2C> :: Sensor_INA3221(I2C &, uint8_t address)
    : Sensor_INA3221(address)
{
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Bind a channel to a chip address and a zero-based index.
 *
 * @param index Channel index from 0 to 2.
 * @param address 7-bit I2C address.
 */
template <class I2C>
Sensor_INA3221 <I2C> :: Channel :: Channel(uint8_t index, uint8_t address)
    : index(index), address(address)
{
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Enable measurements on this channel.
 *
 * All channels are enabled at power-on.
 *
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: Channel :: enable() const
{
    return _set_enabled(true);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Disable measurements on this channel.
 *
 * The measurement registers retain the last converted values.
 *
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: Channel :: disable() const
{
    return _set_enabled(false);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read the channel's enable bit from Configuration.
 *
 * @param[out] enabled Channel enable state.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: Channel :: is_enabled(bool &enabled) const
{
    static constexpr uint8_t REG_CONFIG = 0x00;
    static constexpr uint8_t CFG_CH1EN  = 14;

    uint16_t config;
    ResultCode result = _read(address, REG_CONFIG, config);
    if(result != OK)
        return result;

    const uint8_t bit = CFG_CH1EN - index;
    enabled = test_bit(config, bit);
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read the last bus voltage measurement in millivolts.
 *
 * @param[out] millivolts Bus voltage in 8 mV steps.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: Channel :: get_bus_voltage(int32_t &millivolts) const
{
    static constexpr uint8_t  REG_BUS_VOLTAGE_1 = 0x02;
    static constexpr uint8_t  PADDING           = 3;
    static constexpr uint16_t STEP_UV           = 8;

    const uint8_t reg = REG_BUS_VOLTAGE_1 + 2 * index;
    return _read_voltage(address, reg, PADDING, STEP_UV, millivolts);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read the last signed shunt voltage measurement in microvolts.
 *
 * @param[out] microvolts Shunt voltage in 40 µV steps.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: Channel :: get_shunt_voltage(int32_t &microvolts) const
{
    static constexpr uint8_t  REG_SHUNT_VOLTAGE_1 = 0x01;
    static constexpr uint8_t  PADDING             = 3;
    static constexpr uint16_t STEP_UV             = 40;

    const uint8_t reg = REG_SHUNT_VOLTAGE_1 + 2 * index;
    return _read_voltage(address, reg, PADDING, STEP_UV, microvolts);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Set the Warning threshold for the averaged shunt voltage.
 *
 * @param microvolts Signed threshold in microvolts. Values between 40 µV
 *        steps are truncated toward zero.
 * @return OK on success or a ResultCode returned by the I2C driver.
 * @return ERR_BAD_PARAMETER if the threshold is outside the register range.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: Channel :: set_shunt_voltage_warning(int32_t microvolts) const
{
    static constexpr uint8_t REG_WARNING_LIMIT_1 = 0x08;
    static constexpr uint8_t PADDING             = 3;

    const uint8_t reg = REG_WARNING_LIMIT_1 + 2 * index;
    return _set_shunt_limit(address, reg, PADDING, microvolts);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Set the Critical threshold for individual shunt voltage samples.
 *
 * @param microvolts Signed threshold in microvolts. Values between 40 µV
 *        steps are truncated toward zero.
 * @return OK on success or a ResultCode returned by the I2C driver.
 * @return ERR_BAD_PARAMETER if the threshold is outside the register range.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: Channel :: set_shunt_voltage_critical(int32_t microvolts) const
{
    static constexpr uint8_t REG_CRITICAL_LIMIT_1 = 0x07;
    static constexpr uint8_t PADDING              = 3;

    const uint8_t reg = REG_CRITICAL_LIMIT_1 + 2 * index;
    return _set_shunt_limit(address, reg, PADDING, microvolts);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Check that the addressed device is an INA3221.
 *
 * @return OK if the manufacturer and die identifiers match.
 * @return ERR_INVALID if an identifier differs from the expected value.
 * @return Other ResultCode values returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: identify() const
{
    static constexpr uint8_t  REG_MANUFACTURER_ID = 0xFE;
    static constexpr uint8_t  REG_DIE_ID          = 0xFF;
    static constexpr uint16_t MANUFACTURER_ID     = 0x5449;
    static constexpr uint16_t DIE_ID              = 0x3220;

    uint16_t id;
    ResultCode result = _read(address, REG_MANUFACTURER_ID, id);
    if(result != OK)
        return result;
    if(id != MANUFACTURER_ID)
        return ERR_INVALID;

    result = _read(address, REG_DIE_ID, id);
    if(result != OK)
        return result;
    return id == DIE_ID ? OK : ERR_INVALID;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Restore register defaults and restart the power-on timing check.
 *
 * PV holds its state until the next power-valid check completes.
 *
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: reset() const
{
    static constexpr uint8_t REG_CONFIG = 0x00;
    static constexpr uint8_t CFG_RST    = 15;
    return _write(address, REG_CONFIG, static_cast <uint16_t> (_bit(CFG_RST)));
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Set the shared conversion settings and preserve the channel enables.
 *
 * Each write selecting a single-shot mode triggers a measurement cycle,
 * including a write that repeats the same settings.
 * Writing Configuration before the power-on timing check completes disables
 * that check until a power cycle or software reset.
 *
 * @param config Averaging, conversion times, and measurement mode.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: set_config(const INA3221_Config &config) const
{
    static constexpr uint8_t  REG_CONFIG       = 0x00;
    static constexpr uint8_t  CFG_AVG_SHIFT    = 9;
    static constexpr uint8_t  CFG_BUS_CT_SHIFT = 6;
    static constexpr uint8_t  CFG_SH_CT_SHIFT  = 3;
    static constexpr uint8_t  FIELD_MASK       = _bits(0, 1, 2);
    static constexpr uint16_t CFG_CHANNEL_MASK = _bits(12, 13, 14);

    uint16_t value;
    ResultCode result = _read(address, REG_CONFIG, value);
    if(result != OK)
        return result;

    value &= CFG_CHANNEL_MASK;
    value |= (config.averaging & FIELD_MASK) << CFG_AVG_SHIFT;
    value |= (config.bus_time & FIELD_MASK) << CFG_BUS_CT_SHIFT;
    value |= (config.shunt_time & FIELD_MASK) << CFG_SH_CT_SHIFT;
    value |= config.mode & FIELD_MASK;
    return _write(address, REG_CONFIG, value);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read the shared conversion settings.
 *
 * Both register encodings of power-down are returned as INA3221_POWER_DOWN.
 *
 * @param[out] config Averaging, conversion times, and measurement mode.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: get_config(INA3221_Config &config) const
{
    static constexpr uint8_t REG_CONFIG               = 0x00;
    static constexpr uint8_t CFG_AVG_SHIFT            = 9;
    static constexpr uint8_t CFG_BUS_CT_SHIFT         = 6;
    static constexpr uint8_t CFG_SH_CT_SHIFT          = 3;
    static constexpr uint8_t FIELD_MASK               = _bits(0, 1, 2);
    static constexpr uint8_t CFG_ALTERNATE_POWER_DOWN = 0x04;

    uint16_t value;
    ResultCode result = _read(address, REG_CONFIG, value);
    if(result != OK)
        return result;

    const uint8_t mode = value & FIELD_MASK;
    config.mode = mode == CFG_ALTERNATE_POWER_DOWN ? INA3221_POWER_DOWN : static_cast <INA3221_Mode> (mode);
    config.averaging = static_cast <INA3221_Averaging> ((value >> CFG_AVG_SHIFT) & FIELD_MASK);
    config.bus_time = static_cast <INA3221_Conversion_Time> ((value >> CFG_BUS_CT_SHIFT) & FIELD_MASK);
    config.shunt_time = static_cast <INA3221_Conversion_Time> ((value >> CFG_SH_CT_SHIFT) & FIELD_MASK);
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Select the channels to sum and configure alert latching.
 *
 * The channel mask uses bits 0 through 2 for channels 1 through 3.
 * A zero mask disables summation. Selecting two or three channels enables it.
 * The write preserves pending flags in the Mask/Enable register.
 *
 * @param config Summation channel mask and Warning and Critical latch settings.
 * @return OK on success.
 * @return ERR_BAD_PARAMETER if the summation mask is invalid.
 * @return Other ResultCode values returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: set_alert_config(const INA3221_Alert_Config &config) const
{
    static constexpr uint8_t REG_MASK_ENABLE  = 0x0F;
    static constexpr uint8_t STATUS_SCC_SHIFT = 12;
    static constexpr uint8_t STATUS_WEN       = 11;
    static constexpr uint8_t STATUS_CEN       = 10;
    static constexpr uint8_t CHANNEL_MASK     = _bits(0, 1, 2);

    const uint8_t channels = config.sum_channels;
    if(channels > CHANNEL_MASK || (channels != 0 && (channels & (channels - 1)) == 0))
        return ERR_BAD_PARAMETER;

    uint16_t value = _reverse_channel_mask(channels) << STATUS_SCC_SHIFT;
    if(config.warning_latched)
        set_bit(value, STATUS_WEN);
    if(config.critical_latched)
        set_bit(value, STATUS_CEN);

    return _write(address, REG_MASK_ENABLE, value);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read alert flags and conversion status in one I2C register read.
 *
 * The read clears Warning, Critical, summation and conversion-ready flags.
 * The power-valid and timing-control flags reflect the PV and TC pin states.
 * Bits 0 through 2 of each returned channel mask correspond to CH1 through CH3.
 *
 * @param[out] status Snapshot of the flags before clearing.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: read_status(INA3221_Status &status) const
{
    static constexpr uint8_t REG_MASK_ENABLE = 0x0F;
    static constexpr uint8_t STATUS_CF_SHIFT = 7;
    static constexpr uint8_t STATUS_SF       = 6;
    static constexpr uint8_t STATUS_WF_SHIFT = 3;
    static constexpr uint8_t STATUS_PVF      = 2;
    static constexpr uint8_t STATUS_TCF      = 1;
    static constexpr uint8_t STATUS_CVRF     = 0;

    uint16_t value;
    ResultCode result = _read(address, REG_MASK_ENABLE, value);
    if(result != OK)
        return result;

    status.warning_channels    = _reverse_channel_mask(value >> STATUS_WF_SHIFT);
    status.critical_channels   = _reverse_channel_mask(value >> STATUS_CF_SHIFT);
    status.sum_limit_exceeded  = test_bit(value, STATUS_SF);
    status.power_valid         = test_bit(value, STATUS_PVF);
    status.timing_control_high = test_bit(value, STATUS_TCF);
    status.conversion_ready    = test_bit(value, STATUS_CVRF);
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read the sum of the selected shunt voltages in microvolts.
 *
 * @param[out] microvolts Signed sum in 40 µV steps.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: get_shunt_voltage_sum(int32_t &microvolts) const
{
    static constexpr uint8_t  REG_SHUNT_SUM = 0x0D;
    static constexpr uint8_t  PADDING       = 1;
    static constexpr uint16_t STEP_UV       = 40;

    return _read_voltage(address, REG_SHUNT_SUM, PADDING, STEP_UV, microvolts);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Set the Critical threshold for the sum of the selected shunt voltages.
 *
 * @param microvolts Signed threshold in microvolts. Values between 40 µV
 *        steps are truncated toward zero.
 * @return OK on success or a ResultCode returned by the I2C driver.
 * @return ERR_BAD_PARAMETER if the threshold is outside the register range.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: set_shunt_voltage_sum_limit(int32_t microvolts) const
{
    static constexpr uint8_t REG_SHUNT_SUM_LIMIT = 0x0E;
    static constexpr uint8_t PADDING             = 1;

    return _set_shunt_limit(address, REG_SHUNT_SUM_LIMIT, PADDING, microvolts);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Set the voltage that all monitored rails must exceed to assert PV.
 *
 * @param microvolts Threshold in microvolts, rounded down to an 8 mV step.
 * @return OK on success or a ResultCode returned by the I2C driver.
 * @return ERR_BAD_PARAMETER if the threshold is outside the register range.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: set_power_valid_upper_limit(uint32_t microvolts) const
{
    static constexpr uint8_t REG_POWER_VALID_UPPER = 0x10;

    return _set_power_valid_limit(REG_POWER_VALID_UPPER, microvolts);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Set the voltage below which any monitored rail deasserts PV.
 *
 * @param microvolts Threshold in microvolts, rounded down to an 8 mV step.
 * @return OK on success or a ResultCode returned by the I2C driver.
 * @return ERR_BAD_PARAMETER if the threshold is outside the register range.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: set_power_valid_lower_limit(uint32_t microvolts) const
{
    static constexpr uint8_t REG_POWER_VALID_LOWER = 0x11;

    return _set_power_valid_limit(REG_POWER_VALID_LOWER, microvolts);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Change the channel's enable bit in Configuration.
 *
 * Changing the bit restarts conversions in active modes and disables any
 * power-on timing check that is still pending. If the state already matches,
 * the method returns OK after reading Configuration.
 *
 * @param enabled Requested channel enable state.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: Channel :: _set_enabled(bool enabled) const
{
    static constexpr uint8_t REG_CONFIG = 0x00;
    static constexpr uint8_t CFG_CH1EN  = 14;

    uint16_t config;
    ResultCode result = _read(address, REG_CONFIG, config);
    if(result != OK)
        return result;

    const uint8_t bit = CFG_CH1EN - index;
    if(test_bit(config, bit) == enabled)
        return OK;

    if(enabled)
        set_bit(config, bit);
    else
        clr_bit(config, bit);

    return _write(address, REG_CONFIG, config);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read a 16-bit INA3221 register.
 *
 * Writes the register pointer first, then reads the high and low bytes.
 *
 * @param address 7-bit I2C address.
 * @param reg Register address.
 * @param[out] value Destination for the register value.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: _read(uint8_t address, uint8_t reg, uint16_t &value)
{
    ResultCode result = _ensure_i2c();
    if(result != OK)
        return result;

    result = I2C :: send(address, &reg, 1);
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
/**
 * @brief Write a 16-bit INA3221 register with the high byte first.
 *
 * @param address 7-bit I2C address.
 * @param reg Register address.
 * @param value Register value.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: _write(uint8_t address, uint8_t reg, uint16_t value)
{
    ResultCode result = _ensure_i2c();
    if(result != OK)
        return result;

    const uint8_t data[3] = {reg, static_cast <uint8_t> (value >> 8), static_cast <uint8_t> (value)};
    return I2C :: send(address, data, sizeof(data));
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Ensure that the I2C bus is ready for INA3221 communication.
 *
 * A disabled bus is initialized in master mode at 100 kHz.
 *
 * @return OK if the bus is ready.
 * @return ERR_BAD_MODE if the bus is enabled in a non-master mode.
 * @return Other ResultCode values returned by I2C initialization.
 */
template <class I2C>
__inline ResultCode Sensor_INA3221 <I2C> :: _ensure_i2c()
{
    static constexpr uint32_t INA3221_I2C_FREQ = 100000;
    using Mode = decltype(I2C :: get_mode());

    const Mode mode = I2C :: get_mode();
    if(mode == Mode :: I2C_DISABLED)
        return I2C :: init_master(INA3221_I2C_FREQ);

    if(mode != Mode :: I2C_MASTER)
        return ERR_BAD_MODE;

    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Convert between register and API channel masks.
 *
 * In the register, channel 1 occupies the high bit of the three-bit field.
 * In the API, bit 0 corresponds to channel 1.
 *
 * @param mask Channel mask in the low three bits.
 * @return Channel mask with the bit order reversed.
 */
template <class I2C>
__inline uint8_t Sensor_INA3221 <I2C> :: _reverse_channel_mask(uint8_t mask)
{
    return (test_bit(mask, 0) << 2) | (mask & _bit(1)) | test_bit(mask, 2);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read a signed voltage register and scale the result.
 *
 * @param address 7-bit I2C address.
 * @param reg Register address.
 * @param padding Number of reserved low bits.
 * @param step Voltage per ADC count in the requested output unit.
 * @param[out] microvolts Result in millivolts for bus voltage or microvolts
 *             for shunt voltage and its sum.
 * @return OK on success or a ResultCode returned by the I2C driver.
 */
template <class I2C>
__inline ResultCode Sensor_INA3221 <I2C> :: _read_voltage(uint8_t address, uint8_t reg, uint8_t padding,
                                                          uint16_t step, int32_t &microvolts)
{
    uint16_t raw;
    ResultCode result = _read(address, reg, raw);
    if(result != OK)
        return result;

    // The left-aligned register value already includes the factor from the padding bits.
    const uint16_t padding_mask = _bit(padding) - 1;
    const int16_t aligned = static_cast <int16_t> (raw & ~padding_mask);
    microvolts = static_cast <int32_t> (aligned) * (step >> padding);
    return OK;
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Write a shunt voltage threshold in 40-microvolt steps.
 *
 * @param address 7-bit I2C address.
 * @param reg Register address.
 * @param padding Number of reserved low bits.
 * @param microvolts Signed threshold in microvolts.
 * @return OK on success or a ResultCode returned by the I2C driver.
 * @return ERR_BAD_PARAMETER if the value is outside the register range.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: _set_shunt_limit(uint8_t address, uint8_t reg, uint8_t padding,
                                                   int32_t microvolts)
{
    static constexpr uint16_t STEP_UV = 40;

    const int32_t full_scale = static_cast <int32_t> (_bit(15 - padding)) * STEP_UV;
    if(microvolts < -full_scale || microvolts > full_scale - STEP_UV)
        return ERR_BAD_PARAMETER;

    const int32_t counts = microvolts / STEP_UV;  // truncate towards zero
    return _write(address, reg, static_cast <uint16_t> (counts * _bit(padding)));
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Write a power-valid threshold in 8 mV steps.
 *
 * @param reg Upper or lower power-valid threshold register address.
 * @param microvolts Threshold in microvolts.
 * @return OK on success or a ResultCode returned by the I2C driver.
 * @return ERR_BAD_PARAMETER if the value is outside the register range.
 */
template <class I2C>
ResultCode Sensor_INA3221 <I2C> :: _set_power_valid_limit(uint8_t reg, uint32_t microvolts) const
{
    static constexpr uint8_t  PADDING = 3;
    static constexpr uint16_t STEP_UV = 8000;
    static constexpr uint32_t MAX_UV  = (_bit(15 - PADDING) - 1) * static_cast <uint32_t> (STEP_UV);

    if(microvolts > MAX_UV)
        return ERR_BAD_PARAMETER;

    const uint16_t counts = microvolts / STEP_UV;
    return _write(address, reg, counts << PADDING);
}
//------------------------------------------------------------------------------------------------
