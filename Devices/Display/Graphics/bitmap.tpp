/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: bitmap.tpp
 *
 * WARNING! This file is included from bitmap.h and must NOT be built.
//----------------------------------------------------------------------------------------------*/
__inline uint16_t Image_source :: read_word(uint32_t pos) const
{
    if(!ram)
        return flash.read_word(pos);
    return ram[pos] | uint16_t(ram[pos + 1]) << 8;
}
//------------------------------------------------------------------------------------------------
__inline bool Bitmap :: valid() const
{
    uint32_t row = format == mask ? (uint32_t(width) + 7) / 8 : uint32_t(width) * 2;
    return source.valid() && (format == mask || format == rgb) && stride >= row &&
           (height <= 1 || stride <= (UINT32_MAX - row) / (height - 1));
}
//------------------------------------------------------------------------------------------------
__inline Color565 Bitmap :: color(uint16_t x, uint16_t y) const
{
    return source.read_word(stride * y + uint32_t(x) * 2);
}
//------------------------------------------------------------------------------------------------
