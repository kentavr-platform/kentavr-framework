/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: font.tpp
 *
 * WARNING! This file is included from font.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
__inline Glyph Font :: lookup(uint32_t code) const
{
    if(columns)
    {
        uint8_t index = '?' - 32;
        if(code >= 32 && code <= 126)
            index = code - 32;
        else if(code >= 0x410 && code <= 0x44f)
            index = 95 + code - 0x410;
        else if(code == 0x401)
            index = 159;
        else if(code == 0x451)
            index = 160;
        else if(code == 0xb0)
            index = 161;
        return {uint32_t(index) * columns,
                uint8_t(index ? columns : 0),
                7,
                uint8_t(columns + 1),
                0,
                -7};
    }
    // Proportional records: Unicode, bitmap offset, dimensions, advance, bearings.
    // Record zero is the fallback. Glyphs are packed MSB-first with byte-aligned rows.
    uint32_t pos = 0;
    for(uint16_t i = 1; i < count; ++i)
    {
        uint32_t p = uint32_t(i) * 13;
        if(data.read_dword(p) == code)
        {
            pos = p;
            break;
        }
    }
    return {data.read_dword(pos + 4), data.read(pos + 8),          data.read(pos + 9),
            data.read(pos + 10),      int8_t(data.read(pos + 11)), int8_t(data.read(pos + 12))};
}
//------------------------------------------------------------------------------------------------
__inline bool Font :: ink(const Glyph &g, uint8_t x, uint8_t y) const
{
    if(columns)
        return test_bit(data.read(g.offset + x), y);
    return test_bit(data.read(g.offset + ((g.width + 7) / 8) * y + x / 8), (7 - x % 8));
}
//------------------------------------------------------------------------------------------------
