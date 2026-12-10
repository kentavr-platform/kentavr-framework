/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: MAX6675.tpp
 *
 * WARNING! This file is included from MAX6675.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
/**
 * @brief Drive CS high to allow temperature conversion.
 *
 * Configure the SPI bus separately as a master, mode 0, MSB first, at up to 4.3 MHz.
 */
template <class SPI_bus, class CS_PIN>
Sensor_MAX6675 <SPI_bus, CS_PIN> :: Sensor_MAX6675()
{
    GPIO <CS_PIN> :: set_mode(OUTPUT_HIGH);
}
//------------------------------------------------------------------------------------------------
/**
 * @brief Read the completed conversion and start the next one by releasing CS.
 *
 * Keep CS high for at least conversion_time_ms after construction and after each
 * transfer before calling this method. Serialize access to the shared SPI bus.
 * @param[out] temp Temperature in millidegrees Celsius. On error, clears valid
 *                  and preserves millis_celsius.
 * @return OK on success, ERR_NOT_FOUND for an open thermocouple, ERR_INVALID
 *         for an invalid frame, or an SPI error.
 */
template <class SPI_bus, class CS_PIN>
ResultCode Sensor_MAX6675 <SPI_bus, CS_PIN> :: read_temperature(Temperature &temp)
{
    temp.valid = false;
    if(SPI_bus :: get_mode() != SPI_MASTER)
        return ERR_BAD_MODE;
    if(SPI_bus :: is_busy())
        return ERR_BUSY;

    uint8_t data[2];
    GPIO <CS_PIN> :: write_low();
    udelay(0.1);  // CS-to-SCK setup time is at least 100 ns.
    const ResultCode result = SPI_bus :: receive(data, sizeof(data));
    GPIO <CS_PIN> :: write_high();
    if(result != OK)
        return result;

    const uint16_t frame = (uint16_t(data[0]) << 8) | data[1];
    // D15 (dummy sign) and D1 (device ID) are both zero.
    if(test_bit(frame, 15) || test_bit(frame, 1))
        return ERR_INVALID;
    if(test_bit(frame, 2))
        return ERR_NOT_FOUND;

    temp.millis_celsius = int32_t(frame >> 3) * 250;
    temp.valid = true;
    return OK;
}
//------------------------------------------------------------------------------------------------

