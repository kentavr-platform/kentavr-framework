/*------------------------------------------------------------------------------------------------
 * Project: KentAVR Framework
 *
 * File: core.h
//----------------------------------------------------------------------------------------------*/
#ifndef CORE_H
#define CORE_H
//------------------------------------------------------------------------------------------------
#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include "AVR/avr-family.h"
//------------------------------------------------------------------------------------------------
// core modules
#include "Core/oscillator.h"
#include "Core/macro.h"
#include "Core/errors.h"
#include "Core/type_traits.h"
#include "Core/units.h"
#include "Core/format.h"
#include "Core/nostream.h"
#include "Core/bcd.h"

// hardware-specific drivers
#include "AVR/avr-macro.h"
#include "AVR/avr-flash.h"
#include "AVR/avr-delay.h"
#include "Core/reset.h"
#include "Services/Console/debug.h"
#include "AVR/GPIO/avr-gpio.h"
#include "AVR/Timer/avr-timer.h"
#include "AVR/UART/avr-uart.h"
#include "AVR/I2C/avr-i2c.h"
#include "AVR/SPI/avr-spi.h"
#include "AVR/SPI/avr-usart-spi.h"
#include "AVR/USB/avr-usb.h"
#include "AVR/EEPROM/avr-eeprom.h"
#include "AVR/Watchdog/avr-watchdog.h"
#include "AVR/PowerSave/avr-powersave.h"

// services
#include "Services/Settings/settings.h"

// drivers with config-defined settings
#include "AVR/ADC/avr-adc.h"
#include "AVR/ADC/Temperature/avr-temperature.h"

// interfaces
#include "Interfaces/OneWire/one-wire.h"
#include "Interfaces/Serial/serial-bit-out.h"
#include "Interfaces/SerialUSB/serial-usb.h"
#include "Interfaces/AVR-ISP/avr-isp.h"

// external drivers
#include "Devices/LED/led.h"
#include "Devices/Servo/servo.h"
#include "Services/Console/console.h"
#include "Devices/Sensors/DS1820/DS18x20.h"
#include "Devices/Sensors/DS1820/DS1820.h"
#include "Devices/Sensors/DS18S20/DS18S20.h"
#include "Devices/Sensors/DS18B20/DS18B20.h"
#include "Devices/Sensors/INA226/INA226.h"
#include "Devices/Sensors/INA228/INA228.h"
#include "Devices/Sensors/INA238/INA238.h"
#include "Devices/Sensors/INA3221/INA3221.h"
#include "Devices/Sensors/MAX6675/MAX6675.h"
#include "Devices/RTC/DS3231/DS3231.h"

// display drivers
#include "Devices/Display/TFT/ST7796/st7796.h"
#include "Devices/Display/TFT/ILI9341/ili9341.h"
#include "Devices/Display/TFT/ILI9488/ili9488.h"
#include "Devices/Display/TFT/ST7735S/st7735s.h"
#include "Devices/Display/TFT/ST7789/st7789.h"
#include "Devices/Display/TFT/ST7789V/st7789v.h"
#include "Devices/Display/TFT/NV3007/nv3007.h"
#include "Devices/Display/TFT/GC9A01/gc9a01.h"
#include "Devices/Display/OLED/SSD1306/ssd1306.h"
#include "Devices/Display/OLED/SSD1309/ssd1309.h"
#include "Devices/Display/OLED/SSD1315/ssd1315.h"
#include "Devices/Display/OLED/SH1106/sh1106.h"
#include "Devices/Display/OLED/SH1107/sh1107.h"
#include "Devices/Display/LCD/ST7565/st7565.h"
#include "Devices/Display/LCD/ST7567S/st7567s.h"
//------------------------------------------------------------------------------------------------
#endif
