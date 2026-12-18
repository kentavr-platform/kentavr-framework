# Monochrome LCD

Use `Display_ST7565 <128, 64, SPI0, D4, D6, D7, MonoMode :: Direct>`. For ST7567S choose [the interface](../Transport/README.md) with `Display_ST7567S_SPI` or `Display_ST7567S_I2C`. Call `init()` after the supply and hardware reset circuit are ready. The three [memory modes](../Mono/README.md) use the same native vertical bytes as OLED.

These profiles select a 128×64 area in 132-column RAM. Verify the glass, supply, bias and external capacitors. Each Flash setup record holds byte count, delay in milliseconds and up to three command bytes. The power sequence and scan direction are profile data. `set_contrast(24)` sets electronic volume. The valid range is 0–63. Hardware inversion is independent of RAM. Use `set_sleep(true)` to enter power save and `set_sleep(false)` to exit before enabling normal display operation.

- [ST7565](ST7565/README.md) for 128×64
- [ST7567S](ST7567S/README.md) for 128×64
