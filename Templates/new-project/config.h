/*------------------------------------------------------------------------------------------------
 * Project:
 *
 * Based on KentAVR Framework (https://github.com/kentavr-platform/kentavr-framework)
 *
 * File: config.h
//----------------------------------------------------------------------------------------------*/
#ifndef CONFIG_H
#define CONFIG_H
//------------------------------------------------------------------------------------------------
/**
    Enable settings instance and reserves EEPROM space.

    Allocates an EEPROM object of exactly Size bytes and creates a
    global 'settings' storage instance using that region.

 ENABLE_SETTINGS(SETTINGS_SIZE);
                 SETTINGS_SIZE  -- EEPROM size reserved for settings storage
                                   (header + data + index)


    Uncomment and modify the following lines to enable it.
    See settings for details.
                                                                                                */
// ENABLE_SETTINGS(512);

//------------------------------------------------------------------------------------------------
/**
    Enable the global watchdog instance and disable the watchdog during startup.
    Call watchdog.enable() with the desired timeout and mode to start it.
                                                                                                */
// #define ENABLE_WATCHDOG

//------------------------------------------------------------------------------------------------
/**
    Select hardware timers used by the application.

    Enable a timer here before using TimerN in application code. The timer still
    has to be configured and started explicitly where it is used.
                                                                                                */
// ENABLE_TIMER0;
// ENABLE_TIMER1;
// ENABLE_TIMER2;
// ENABLE_TIMER3;
// ENABLE_TIMER4;
// ENABLE_TIMER5;

//------------------------------------------------------------------------------------------------
/** Enable and configure hardware UARTs here

    All UART instances share the same driver implementation.

    Warning: buffer sizes must be power of 2 and <= 256 (8-bit optimized mode). Please note,
    that effective ring buffer capacity is one byte less than the configured buffer size
    (BUFFER_SIZE - 1).

    A buffer size of 0 (zero) completely disables RX or TX respectively - no interrupt,
    no buffer, no code.

    Flow control is not implemented in this design. However you can do it yourself.

 ENABLE_UARTx(
              RX_BUFFER_SIZE,  -- size of reception buffer (required)
              TX_BUFFER_SIZE,  -- size of transmission buffer (required)
             )

    Feel free to uncomment and modify the following lines to enable hardware UARTs.
    See UART for details.
                                                                                                */
// ENABLE_UART0(0, 128);
// ENABLE_UART1(0, 128);
// ENABLE_UART2(0, 128);
// ENABLE_UART3(0, 128);

//------------------------------------------------------------------------------------------------
/**
    Enable and configure I2C busses here
    Feel free to uncomment and modify the following lines to enable hardware I2Cs.
    See I2C for details.

 ENABLE_I2Cx(
              TX_BUF_SIZE,  -- size in bytes of the internal transmit buffer (required)
             )
                                                                                                */
// ENABLE_I2C0(32);
// ENABLE_I2C1(32);

//------------------------------------------------------------------------------------------------
/**
    Enable and configure hardware SPI peripherals here.
    Feel free to uncomment and modify the following lines to enable hardware SPI.

 ENABLE_SPIx(
              TX_BUF_SIZE,  -- size in bytes of the internal transmit buffer (required)
             )

 ENABLE_USART_SPIx(
                    TX_BUF_SIZE,  -- size in bytes of the internal transmit buffer (required)
                   )

    Enabled SPI instance reserves TX_BUF_SIZE bytes of RAM. A non-zero buffer size is useful
    for non-blocking calls (calbacks) only. A buffer size of 0 (zero) saves your RAM and
    disables non-blocking SPI calls.

    Warning: USART_SPI and UART share the same hardware instance. Do not enable UART N and
    USART_SPI N at the same time.
                                                                                                */
// ENABLE_SPI0(0);
// ENABLE_SPI1(0);

// ENABLE_USART_SPI0(0);
// ENABLE_USART_SPI1(0);
// ENABLE_USART_SPI2(0);
// ENABLE_USART_SPI3(0);
//------------------------------------------------------------------------------------------------
/**
    Enable interrupt-driven ADC conversions with a task queue.

    Allows schedule() to enqueue conversions without waiting for their results.
    Each completed task calls its callback with the supplied id and ADC result.

    Callbacks run in ADC interrupt context; global interrupts must be enabled.
    Enabled async mode reserves RAM for the queue and its processing state.

    Uncomment the following line to enable ADC async mode.
                                                                                                */
// #define ENABLE_ADC_ASYNC_MODE
//------------------------------------------------------------------------------------------------
#endif
