/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: avr-macro.h
//----------------------------------------------------------------------------------------------*/
#ifndef AVR_MACRO_H
#define AVR_MACRO_H
//------------------------------------------------------------------------------------------------
#include <avr/io.h>
//------------------------------------------------------------------------------------------------
#define enable_interrupts()     __asm__ volatile ("sei")
#define disable_interrupts()    __asm__ volatile ("cli")
//------------------------------------------------------------------------------------------------
class AtomicBlock
{
private:
    uint8_t sreg;
public:
    AtomicBlock()   { sreg = SREG; disable_interrupts(); }
    ~AtomicBlock()  { SREG = sreg; }
};
#define ATOMIC_BLOCK            AtomicBlock _atomic_;
//------------------------------------------------------------------------------------------------
#endif
