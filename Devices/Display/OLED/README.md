# OLED

Select `Display_SSD1306_I2C <128, 64, I2C0, D7> panel(0x3c);` or `Display_SSD1306_SPI <128, 64, SPI0, D4, D6, D7> panel;`. Wire the address and supply options for the selected module. Call `init()`, draw and `flush()` in Frame mode. Page and Direct have [separate contracts](../Mono/README.md). `set_contrast(128)` changes segment current. Inversion is independent of buffer contents. Display off and sleep use AE. Wake uses AF.

Setup records contain byte count, delay in milliseconds, then one command and its arguments. The command bytes stay together in the [transport](../Transport/README.md). Profiles select page addressing, RAM offset, pump settings, multiplex, start line and COM/SEG mapping.

- [SSD1306](SSD1306/README.md) for 128×64, 128×32
- [SSD1309](SSD1309/README.md) for 128×64
- [SSD1315](SSD1315/README.md) for 128×64
- [SH1106](SH1106/README.md) for 128×64
- [SH1107](SH1107/README.md) for 128×128, 64×128
