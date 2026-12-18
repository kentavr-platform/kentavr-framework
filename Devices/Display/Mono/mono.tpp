/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: mono.tpp
 *
 * WARNING! This file is included from mono.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
namespace display
{
template <class L, class P>
ResultCode Mono_device <L, P> :: read_id(uint32_t &id)
{
    if(!ready)
        return ERR_BAD_MODE;
    uint8_t status = 0;
    if constexpr(!has_id)
        return ERR_BAD_MODE;
    else if constexpr(L :: i2c)
    {
        auto r = io.read_status(status);
        if(r != OK)
            return r;
        id = status & 0x3f;
    }
    else
    {
        // ST7567S keeps A0 low for both FC and the status byte. D7 must be zero.
        auto r = io.read(0xfc, &status, 1, false);
        if(r != OK)
            return r;
        if(test_bit(status, 7))
            return ERR_INVALID;
        id = status & 0x0f;
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Mono_device <L, P> :: check_id(uint32_t id, uint8_t expected)
{
    if constexpr(!has_id)
        return ERR_BAD_MODE;
    if(expected > (L :: i2c ? 0x3f : 0x0f))
        return ERR_BAD_PARAMETER;
    return id == expected ? OK : ERR_INVALID;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Mono_device <L, P> :: control(const uint8_t *p, uint8_t n)
{
    if(!ready)
        return ERR_BAD_MODE;
    auto r = io.begin();
    if(r != OK)
        return r;
    r = io.commands(p, n);
    io.end();
    if(r != OK)
        ready = false;
    return r;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Mono_device <L, P> :: set_contrast(uint8_t value)
{
    if(P :: lcd && value > 63)
        return ERR_BAD_PARAMETER;
    uint8_t cmd[] = {0x81, value};
    return control(cmd, 2);
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Mono_device <L, P> :: set_inverted(bool on)
{
    uint8_t cmd = on ? 0xa7 : 0xa6;
    return control(&cmd, 1);
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Mono_device <L, P> :: set_display_enabled(bool on)
{
    uint8_t cmd = on ? 0xaf : 0xae;
    return control(&cmd, 1);
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Mono_device <L, P> :: set_sleep(bool sleep)
{
    if constexpr(P :: lcd)
    {
        uint8_t cmd[2] = {uint8_t(sleep ? 0xae : 0xa4), uint8_t(sleep ? 0xa5 : 0xaf)};
        return control(cmd, 2);
    }
    return set_display_enabled(!sleep);
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Mono_device <L, P> :: setup()
{
    auto source = flash_resource(P :: setup);
    // Each entry contains an explicit command byte count and settling delay.
    constexpr uint16_t length = sizeof(P :: setup);
    uint16_t i = 0;
    while(i < length)
    {
        if(length - i < 2)
            return ERR_BAD_PARAMETER;
        uint8_t size = source.read(i++), ms = source.read(i++), cmd[3];
        if(!size || size > sizeof(cmd) || size > length - i)
            return ERR_BAD_PARAMETER;
        for(uint8_t j = 0; j < size; ++j)
            cmd[j] = source.read(i++);
        auto r = control(cmd, size);
        if(r != OK)
            return r;
        wait_ms(ms);
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Mono_device <L, P> :: start()
{
    ready = false;
    if constexpr(L :: i2c)
    {
        if(io.slave_address() < 0x3c || io.slave_address() > P :: max_address)
            return ERR_BAD_PARAMETER;
    }
    auto r = io.init();
    if(r != OK)
        return r;
    ready = true;
    r = setup();
    if(r == OK)
        r = blank(0);
    if(r == OK)
        r = set_display_enabled(true);
    ready = r == OK;
    if(ready)
        mdelay(100);
    return r;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Mono_device <L, P> :: write(uint8_t page, uint8_t x, const uint8_t *bytes, uint8_t n)
{
    uint8_t col = x + P :: offset;
    uint8_t cmd[] = {uint8_t(0xb0 + page), uint8_t(0x10 + (col >> 4)), uint8_t(col & 15)};
    auto r = io.begin();
    if(r != OK)
        return r;
    r = io.commands(cmd, 3);
    if(r == OK)
        r = io.data(bytes, n);
    io.end();
    return r;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Mono_device <L, P> :: blank(uint8_t value)
{
    uint8_t row[16];
    memset(row, value, sizeof(row));
    for(uint8_t page = 0; page < pages; ++page)
    {
        for(uint16_t x = 0; x < w; x += sizeof(row))
        {
            auto r = write(page, x, row, smaller(sizeof(row), w - x));
            if(r != OK)
                return r;
        }
    }
    return OK;
}
} // namespace display
//------------------------------------------------------------------------------------------------
