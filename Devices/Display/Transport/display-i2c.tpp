/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: display-i2c.tpp
 *
 * WARNING! This file is included from display-i2c.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
template <class Bus, class Reset, uint8_t Packet>
ResultCode Display_I2C <Bus, Reset, Packet> :: begin() const
{
    if(address < 0x08 || address > 0x77)
        return ERR_BAD_PARAMETER;
    if(!test_bit(SREG, SREG_I) || Bus :: get_mode() != I2C_MASTER)
        return ERR_BAD_MODE;
    return Bus :: is_busy() ? ERR_BUSY : OK;
}
//------------------------------------------------------------------------------------------------
template <class Bus, class Reset, uint8_t Packet>
ResultCode Display_I2C <Bus, Reset, Packet> :: init()
{
    auto r = begin();
    if(r != OK)
        return r;
    if constexpr(!display :: same <Reset, NC>)
    {
        GPIO <Reset> :: set_mode(OUTPUT_LOW);
        mdelay(10);
        GPIO <Reset> :: write_high();
    }
    mdelay(100);
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class Bus, class Reset, uint8_t Packet>
ResultCode Display_I2C <Bus, Reset, Packet> :: read_status(uint8_t &status)
{
    auto r = begin();
    if(r != OK)
        return r;
    return Bus :: receive(address, &status, 1, nullptr);
}
//------------------------------------------------------------------------------------------------
template <class Bus, class Reset, uint8_t Packet>
ResultCode Display_I2C <Bus, Reset, Packet> :: commands(const uint8_t *p, uint8_t n)
{
    if(n >= Packet)
        return ERR_BAD_PARAMETER;
    return send(0, p, n);
}
//------------------------------------------------------------------------------------------------
template <class Bus, class Reset, uint8_t Packet>
ResultCode Display_I2C <Bus, Reset, Packet> :: send(uint8_t control, const uint8_t *p, uint16_t n)
{
    uint8_t packet[Packet];
    packet[0] = control;
    while(n)
    {
        uint8_t count = n >= Packet ? Packet - 1 : n;
        memcpy(packet + 1, p, count);
        auto r = Bus :: send(address, packet, count + 1);
        if(r != OK)
            return r;
        p += count;
        n -= count;
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
