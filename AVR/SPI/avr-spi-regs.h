/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 * File: avr-spi-regs.h
//----------------------------------------------------------------------------------------------*/
#ifndef AVR_SPI_REGS_H
#define AVR_SPI_REGS_H
//------------------------------------------------------------------------------------------------
template <uint8_t N>
struct SPI_traits
{
    static constexpr bool exists = false;
};
//------------------------------------------------------------------------------------------------
#define DEFINE_SPI_REGS(N, _CONTROL, _STATUS,                   \
                        _DATA, _ENABLE, _MASTER,                \
                        _ORDER, _PHASE, _POLARITY,              \
                        _PRESCALE, _DOUBLE, _INTERRUPT)         \
template <>                                                     \
struct SPI_traits <N>                                           \
{                                                               \
    static constexpr bool exists              = true;           \
    static inline volatile uint8_t& CONTROL   = _CONTROL;       \
    static inline volatile uint8_t& STATUS    = _STATUS;        \
    static inline volatile uint8_t& DATA      = _DATA;          \
    static constexpr uint8_t ENABLE           = _ENABLE;        \
    static constexpr uint8_t MASTER           = _MASTER;        \
    static constexpr uint8_t ORDER            = _ORDER;         \
    static constexpr uint8_t PHASE            = _PHASE;         \
    static constexpr uint8_t POLARITY         = _POLARITY;      \
    static constexpr uint8_t PRESCALE         = _PRESCALE;      \
    static constexpr uint8_t DOUBLE           = _DOUBLE;        \
    static constexpr uint8_t INTERRUPT        = _INTERRUPT;     \
    static constexpr uint8_t TRANSFER_COMPLETE = SPIF;          \
};
//------------------------------------------------------------------------------------------------
#if defined(SPI_STC_vect)
  DEFINE_SPI_REGS(0, SPCR, SPSR, SPDR, SPE, MSTR, DORD, CPHA, CPOL, SPR0, SPI2X, SPIE)
  #define SPI0_SUPPORTED
#endif
//------------------------------------------------------------------------------------------------
#endif // AVR_SPI_REGS_H
