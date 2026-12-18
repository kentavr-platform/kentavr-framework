/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: avr-flash.h
//----------------------------------------------------------------------------------------------*/
#ifndef AVR_FLASH_H
#define AVR_FLASH_H
//------------------------------------------------------------------------------------------------
#include <stdint.h>
#include <avr/pgmspace.h>
//------------------------------------------------------------------------------------------------
/** A string stored entirely in the first 64 KiB of program memory. */
struct FlashStringWrapper { const char *str; };
#define _flash(a)   (FlashStringWrapper{PSTR(a)})
//------------------------------------------------------------------------------------------------
// Only classic ELPM targets need a wide program address.
#if FLASHEND > 0xffff && defined(__AVR_HAVE_ELPM__) && defined(RAMPZ) && !defined(__AVR_XMEGA__)
  using Flash_address = uint_farptr_t;
  #define FAR_FLASH
  #define flash_resource(symbol)  Flash_resource{pgm_get_far_address(symbol)}
#else
  using Flash_address = uintptr_t;
  #define flash_resource(symbol)  Flash_resource{reinterpret_cast <uintptr_t> (&(symbol))}
#endif
//------------------------------------------------------------------------------------------------
/** Byte-addressed program data. Obtain the address from a linker symbol with flash_resource(). */
struct Flash_resource
{
    Flash_address address;

    __inline uint8_t read(uint32_t offset = 0) const
    {
#ifdef FAR_FLASH
        // Restore the caller's bank, including when called inside an ISR.
        uint8_t bank = RAMPZ;
        uint8_t value = pgm_read_byte_far(address + offset);
        RAMPZ = bank;
        return value;
#else
        return pgm_read_byte(address + Flash_address(offset));
#endif
    }

    __inline uint16_t read_word(uint32_t offset = 0) const
    {
        // Each byte computes its own bank, including at the boundary.
        uint16_t lo = read(offset);
        return lo | uint16_t(read(offset + 1)) << 8;
    }

    __inline uint32_t read_dword(uint32_t offset = 0) const
    {
        uint32_t lo = read_word(offset);
        return lo | uint32_t(read_word(offset + 2)) << 16;
    }
};
//------------------------------------------------------------------------------------------------
/** String literal in program memory, including addresses above 64 KiB. */
#define _far_flash(s)                                                                              \
    (__extension__({                                                                               \
        static const char literal[] PROGMEM = s;                                                   \
        flash_resource(literal);                                                                   \
    }))
//------------------------------------------------------------------------------------------------
#endif
