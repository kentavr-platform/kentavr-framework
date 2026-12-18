/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: tft.tpp
 *
 * WARNING! This file is included from tft.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
namespace display
{
template <class L, class P>
ResultCode Tft <L, P> :: command(uint8_t cmd, const uint8_t *p, uint8_t n)
{
    auto r = io.begin();
    if(r != OK)
        return r;
    r = io.commands(&cmd, 1);
    if(r == OK && n)
        r = io.data(p, n);
    io.end();
    return r;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: read_register(uint8_t cmd, uint8_t *p, uint8_t n)
{
    if(!ready || P :: shared_sda)
        return ERR_BAD_MODE;
    return io.read(cmd, p, n);
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: read_id(uint32_t &id)
{
    if(!ready)
        return ERR_BAD_MODE;
    if constexpr(P :: id4)
    {
        // RDID4 returns a dummy byte, revision and the two model bytes, MSB first.
        uint8_t data[4];
        auto r = io.read(0xd3, data, sizeof(data));
        if(r != OK)
            return r;
        if constexpr(P :: indexed_id4)
        {
            // Some ILI9341 serial interfaces return only the first byte per D3 command.
            if(data[2] == data[3] && (data[2] == 0 || data[2] == 0xff))
            {
                for(uint8_t i = 2; i < 4; ++i)
                {
                    uint8_t index = 0x10 + i;
                    r = command(0xd9, &index, 1);
                    if(r == OK)
                        r = io.read(0xd3, &data[i], 1);
                    if(r != OK)
                        return r;
                }
            }
        }
        id = (uint16_t(data[2]) << 8) | data[3];
    }
    else
    {
        // Individual RDID commands avoid the extra clock bit of a multi-byte RDDID.
        uint32_t value = 0;
        for(uint8_t cmd = 0xda; cmd <= 0xdc; ++cmd)
        {
            uint8_t data = 0;
            ResultCode r;
            if constexpr(P :: shared_sda)
                r = io.read_sda(cmd, data);
            else
                r = io.read(cmd, &data, 1);
            if(r != OK)
                return r;
            value = (value << 8) | data;
        }
        id = value;
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: check_id(uint32_t id)
{
    constexpr uint32_t full = P :: id4 ? 0xffff : 0xffffff;
    if(!id || id == full)
        return ERR_NOT_FOUND;
    if(id > full || ((id ^ P :: expected_id) & P :: id_mask))
        return ERR_INVALID;
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: configure(uint8_t cmd)
{
    if(!ready)
        return ERR_BAD_MODE;
    auto r = command(cmd);
    if(r != OK && r != ERR_BUSY)
        ready = false;
    return r;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: set_sleep(bool sleep)
{
    auto r = configure(sleep ? 0x10 : 0x11);
    if(r == OK)
        mdelay(120);
    return r;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: sequence()
{
    auto source = flash_resource(P :: setup);
    constexpr uint16_t size = sizeof(P :: setup);
    uint16_t pos = 0;
    while(pos < size)
    {
        if(size - pos < 3)
            return ERR_BAD_PARAMETER;
        uint8_t cmd = source.read(pos++), n = source.read(pos++), ms = source.read(pos++);
        if(n > size - pos || n > sizeof(block))
            return ERR_BAD_PARAMETER;
        for(uint8_t i = 0; i < n; ++i)
            block[i] = source.read(pos++);
        auto r = command(cmd, block, n);
        if(r != OK)
            return r;
        wait_ms(ms);
    }
    return OK;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: initialize()
{
    ready = false;
    auto r = io.init();
    if(r != OK)
        return r;
    r = command(0x01);
    if(r != OK)
        return r;
    mdelay(150);
    if constexpr(P :: wake_first)
    {
        r = command(0x11);
        if(r != OK)
            return r;
        mdelay(120);
    }
    // The panel settings determine whether sleep-out precedes the setup sequence.
    if constexpr(P :: wake_first)
        r = rotate(initial_rotation / 90);
    else
        r = sequence();
    uint8_t fmt = P :: format;
    if(r == OK)
        r = command(P :: pixel_format, &fmt, 1);
    if(r == OK && !P :: wake_first)
    {
        r = command(0x11);
        if(r == OK)
            mdelay(120);
    }
    if(r == OK)
    {
        if constexpr(P :: wake_first)
            r = sequence();
        else
            r = rotate(initial_rotation / 90);
    }
    if(r == OK)
        r = command(P :: inverted ? 0x21 : 0x20);
    if(r == OK)
        r = fill_rect(0, 0, width(), height(), Colors :: black);
    if(r == OK)
        r = command(0x29);
    ready = r == OK;
    if(ready)
        mdelay(20);
    return r;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: rotate(uint8_t turn)
{
    uint8_t mad;
    uint16_t x, y;
    switch(turn)
    {
    case 0:
        mad = P :: mad0;
        x = P :: x0;
        y = P :: y0;
        break;
    case 1:
        mad = P :: mad90;
        x = P :: x90;
        y = P :: y90;
        break;
    case 2:
        mad = P :: mad180;
        x = P :: x180;
        y = P :: y180;
        break;
    default:
        mad = P :: mad270;
        x = P :: x270;
        y = P :: y270;
        break;
    }
    auto r = command(P :: access, &mad, 1);
    if(r == OK)
    {
        rotation = turn;
        x_offset = x;
        y_offset = y;
    }
    else if(r != ERR_BUSY)
        ready = false;
    return r;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: range(uint8_t cmd, uint16_t first, uint16_t length)
{
    uint16_t last = first + length - 1;
    uint8_t data[] = {uint8_t(first >> 8), uint8_t(first), uint8_t(last >> 8), uint8_t(last)};
    return command(cmd, data, 4);
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: window(uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
    auto r = range(P :: column, x + x_offset, w);
    if(r == OK)
        r = range(P :: row, y + y_offset, h);
    if(r != OK)
        return r;
    r = io.begin();
    if(r != OK)
        return r;
    uint8_t cmd = P :: write;
    r = io.commands(&cmd, 1);
    if(r != OK)
        io.end();
    return r;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
__inline void Tft <L, P> :: encode(uint8_t *dst, Color565 c)
{
    if constexpr(bytes == 2)
    {
        dst[0] = c >> 8;
        dst[1] = c;
    }
    else
    {
        uint8_t r = c >> 11, b = c & 31;
        dst[0] = (r << 3) | ((r >> 4) << 2);
        dst[1] = (c >> 3) & 0xfc;
        dst[2] = (b << 3) | ((b >> 4) << 2);
    }
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: write_pixel(uint16_t x, uint16_t y, Color565 c)
{
    return fill_rect(x, y, 1, 1, c);
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
ResultCode Tft <L, P> :: fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, Color565 color)
{
    auto r = window(x, y, w, h);
    if(r != OK)
        return r;
    uint32_t left = uint32_t(w) * h;
    uint8_t count = left > capacity ? capacity : left;
    for(uint8_t i = 0; i < count; ++i)
        encode(block + i * bytes, color);
    while(left && r == OK)
    {
        if(left < count)
            count = left;
        r = io.data(block, count * bytes);
        left -= count;
    }
    io.end();
    return r;
}
//------------------------------------------------------------------------------------------------
template <class L, class P>
template <class Source>
ResultCode Tft <L, P> :: write_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, Source pixel)
{
    auto r = window(x, y, w, h);
    if(r != OK)
        return r;
    uint8_t used = 0;
    for(uint16_t j = 0; j < h && r == OK; ++j)
    {
        for(uint16_t i = 0; i < w; ++i)
        {
            encode(block + used, pixel(i, j));
            used += bytes;
            if(used == sizeof(block))
            {
                r = io.data(block, used);
                if(r != OK)
                    break;
                used = 0;
            }
        }
    }
    if(used && r == OK)
        r = io.data(block, used);
    io.end();
    return r;
}
} // namespace display
//------------------------------------------------------------------------------------------------
