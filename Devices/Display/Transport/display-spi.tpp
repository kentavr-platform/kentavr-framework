/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: display-spi.tpp
 *
 * WARNING! This file is included from display-spi.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
template <class Bus, class CS, class DC, class Reset>
ResultCode Display_SPI <Bus, CS, DC, Reset> :: check() const
{
    if constexpr(DISPLAY :: needs_irq <Bus>)
        if(!test_bit(SREG, SREG_I))
            return ERR_BAD_MODE;
    if(Bus :: get_mode() != SPI_MASTER)
        return ERR_BAD_MODE;
    return Bus :: is_busy() ? ERR_BUSY : OK;
}
//------------------------------------------------------------------------------------------------
template <class Bus, class CS, class DC, class Reset>
ResultCode Display_SPI <Bus, CS, DC, Reset> :: init()
{
    auto r = check();
    if(r != OK)
        return r;
    GPIO <CS> :: set_mode(OUTPUT_HIGH);
    GPIO <DC> :: set_mode(OUTPUT_HIGH);
    if constexpr(!DISPLAY :: same <Reset, NC>)
    {
        GPIO <Reset> :: set_mode(OUTPUT_LOW);
        mdelay(100);
        GPIO <Reset> :: write_high();
    }
    mdelay(150);
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class Bus, class CS, class DC, class Reset>
ResultCode Display_SPI <Bus, CS, DC, Reset> :: begin()
{
    auto r = check();
    if(r == OK)
        GPIO <CS> :: write_low();
    return r;
}
//------------------------------------------------------------------------------------------------
template <class Bus, class CS, class DC, class Reset>
ResultCode Display_SPI <Bus, CS, DC, Reset> :: commands(const uint8_t *p, uint8_t n)
{
    GPIO <DC> :: write_low();
    return Bus :: send(p, n, nullptr);
}
//------------------------------------------------------------------------------------------------
template <class Bus, class CS, class DC, class Reset>
ResultCode Display_SPI <Bus, CS, DC, Reset> :: data(const uint8_t *p, uint16_t n)
{
    GPIO <DC> :: write_high();
    return Bus :: send(p, n, nullptr);
}
//------------------------------------------------------------------------------------------------
template <class Bus, class CS, class DC, class Reset>
ResultCode Display_SPI <Bus, CS, DC, Reset> :: read(uint8_t cmd, uint8_t *p, uint8_t n, bool data_mode)
{
    if(!p || !n)
        return ERR_BAD_PARAMETER;
    auto r = begin();
    if(r != OK)
        return r;
    r = commands(&cmd, 1);
    if(r == OK)
    {
        if(data_mode)
            GPIO <DC> :: write_high();
        r = Bus :: receive(p, n, nullptr);
    }
    end();
    return r;
}
//------------------------------------------------------------------------------------------------
template <class Bus, class CS, class DC, class Reset>
ResultCode Display_SPI <Bus, CS, DC, Reset> :: read_sda(uint8_t cmd, uint8_t &value)
{
    // Hardware SPI cannot release MOSI before the final falling command edge.
    if(Bus :: is_busy())
        return ERR_BUSY;
    if(Bus :: get_mode() != SPI_DISABLED)
        return ERR_BAD_MODE;
    using Clock = GPIO <typename Bus :: pins :: SCK>;
    using Data = GPIO <typename Bus :: pins :: MOSI>;
    const auto clock_mode = Clock :: get_mode();
    const auto data_mode = Data :: get_mode();
    Clock :: set_mode(OUTPUT_LOW);
    Data :: set_mode(OUTPUT_LOW);
    GPIO <DC> :: write_low();
    GPIO <CS> :: write_low();
    for(uint8_t bit = 8; bit; --bit)
    {
        if(test_bit(cmd, (bit - 1)))
            Data :: write_high();
        else
            Data :: write_low();
        udelay(1);
        Clock :: write_high();
        udelay(1);
        if(bit == 1)
            Data :: set_mode(INPUT_OPEN);
        Clock :: write_low();
    }
    GPIO <DC> :: write_high();
    value = 0;
    for(uint8_t bit = 0; bit < 8; ++bit)
    {
        udelay(1);
        Clock :: write_high();
        udelay(1);
        value = (value << 1) | (Data :: read() != 0);
        Clock :: write_low();
    }
    end();
    udelay(1);
    Data :: set_mode(data_mode);
    Clock :: set_mode(clock_mode);
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class Bus, class CS, class DC, class Reset>
ResultCode Display_SPI <Bus, CS, DC, Reset> :: data(Flash_resource src, uint32_t n)
{
    uint8_t block[16];
    while(n)
    {
        uint8_t count = n > sizeof(block) ? sizeof(block) : n;
        for(uint8_t i = 0; i < count; ++i)
            block[i] = src.read(i);
        auto r = data(block, count);
        if(r != OK)
            return r;
        src.address += count;
        n -= count;
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
