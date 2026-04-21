# Watch Project Documentation

## Resources Directory
Created `resources/` containing datasheets for all components listed in `parts.md`.

### Downloaded Datasheets
- ESP32-C3_Datasheet.pdf - MCU pinout and specs
- ESP32-C3_Technical_Reference_Manual.pdf - Register-level programming reference (I2C, GPIO, clocks)
- SSD1306_Datasheet.pdf - OLED display command table, GDDRAM layout, init sequence
- DS3231_RTC_Datasheet.pdf - RTC register map, BCD time format
- AT24C32_EEPROM_Datasheet.pdf - EEPROM read/write protocol
- LSM6DS3_IMU_Datasheet_Gyro.pdf - IMU register map, output data format
- MAX30102_HeartRate_Datasheet.pdf - Heart rate sensor registers, FIFO, LED config

### Reference Files
- `resources/INDEX.md` - Quick reference for I2C addresses, key registers, and datasheet sections
- `resources/notes.md` - LSM6DS3 output register details, sensitivity values, init sequence (tables generated with GenTable)


# Notes
## Board 

### Board Pinout (Seeed XIAO ESP32-C3)

```
         ┌─────USB-C─────┐
     D0 ─┤ GPIO2         GPIO21/TX ├─ D6
     D1 ─┤ GPIO3         GPIO20/RX ├─ D7
     D2 ─┤ GPIO4         GPIO8/SCK ├─ D8
     D3 ─┤ GPIO5        GPIO9/MISO ├─ D9
*SDA*D4 ─┤ GPIO6        GPIO10/MOSI├─ D10
*SCL*D5 ─┤ GPIO7               3V3 ├─ 3V3
     GND ┤ GND                  5V ├─ 5V
         └───────────────┘
```

```
                XIAO ESP32-C3 Pinout
----------------------------------------------------
   |     GPIO      |     Side      |   Function    |
----------------------------------------------------
D0 |     GPIO2     |     Left      |      ADC      |
----------------------------------------------------
D1 |     GPIO3     |     Left      |      ADC      |
----------------------------------------------------
D2 |     GPIO4     |     Left      |      ADC      |
----------------------------------------------------
D3 |     GPIO5     |     Left      |      ADC      |
----------------------------------------------------
D4 |     GPIO6     |     Left      |    I2C SDA    |
----------------------------------------------------
D5 |     GPIO7     |     Left      |    I2C SCL    |
----------------------------------------------------
GND|       -       |     Left      |    Ground     |
----------------------------------------------------
D6 |    GPIO21     |     Right     |    UART TX    |
----------------------------------------------------
D7 |    GPIO20     |     Right     |    UART RX    |
----------------------------------------------------
D8 |     GPIO8     |     Right     |    SPI SCK    |
----------------------------------------------------
D9 |     GPIO9     |     Right     |SPI MISO / BOOT|
----------------------------------------------------
D10|    GPIO10     |     Right     |   SPI MOSI    |
----------------------------------------------------
3V3|       -       |     Right     |   3.3V out    |
----------------------------------------------------
5V |       -       |     Right     |   5V (USB)    |
----------------------------------------------------
```

## Screen

The screen runs on I2C a two pin serial bus.

The two pins are as listed

1. SDA - Serial Data
2. SCL - Serial Clock

Both SDA and SCL are pulled high using 2.2k - 10k ohm resistors

> SSD1306 has to recognize the slave address before transmitting or receiving any information by the
> I2C-bus. The device will respond to the slave address following by the slave address bit (“SA0” bit)
> and the read/write select bit (“R/W#” bit) with the following byte format,
> b7 b6 b5 b4 b3 b2 b1 b0
> 0 1 1 1 1 0 SA0 R/W#
> “SA0” bit provides an extension bit for the slave address. Either “0111100” or “0111101”, can be
> selected as the slave address of SSD1306. D/C# pin acts as SA0 for slave address selection.
> “R/W#” bit is used to determine the operation mode of the I2C-bus interface. R/W#=1, it is in read
> mode. R/W#=0, it is in write mode.

### SSD1306 Init Commands

All commands below reference Section 9 of `resources/SSD1306_Datasheet.pdf` unless noted.

```
                        SSD1306 Init Commands
----------------------------------------------------------------------
         |           Command           |           Section           |
----------------------------------------------------------------------
0xAE/0xAF|      Display OFF / ON       |         Fundamental         |
----------------------------------------------------------------------
0xD5 0x80|   Clock divide + osc freq   |           Timing            |
----------------------------------------------------------------------
0xA8 0x3F|    Multiplex ratio = 63     |          HW config          |
----------------------------------------------------------------------
0xD3 0x00|     Display offset = 0      |          HW config          |
----------------------------------------------------------------------
  0x40   |   Display start line = 0    |          HW config          |
----------------------------------------------------------------------
0x8D 0x14|     Charge pump ENABLE      |         Charge Pump         |
----------------------------------------------------------------------
0x20 0x00|  Memory mode = horizontal   |         Addressing          |
----------------------------------------------------------------------
  0xA1   |  Segment remap (H-mirror)   |          HW config          |
----------------------------------------------------------------------
  0xC8   |COM scan direction (V-mirror)|          HW config          |
----------------------------------------------------------------------
0xDA 0x12|       COM pins config       |          HW config          |
----------------------------------------------------------------------
0x81 0x7F|       Contrast = 127        |          Contrast           |
----------------------------------------------------------------------
0xD9 0xF1|      Pre-charge period      |           Timing            |
----------------------------------------------------------------------
0xDB 0x40|    VCOMH deselect level     |           Timing            |
----------------------------------------------------------------------
0xA4/0xA6|  RAM follow / non-inverted  |         Fundamental         |
----------------------------------------------------------------------
0x00/0x40| I2C control byte (cmd/data) |   §8.1.5.2 I2C protocol     |
----------------------------------------------------------------------
```





### Writing to screen

You can send data in commands that are at most 16 bytes
The bytes correspond with 8 pixels of a column

## Digit Bitmaps

`watch.ino` embeds ten P1 (1-bit) PPM-style digit bitmaps in the `digits[10]`
array. Each bitmap is 5 wide × 7 tall (`DIGIT_WIDTH` × `DIGIT_HEIGHT`), stored
row-major with 1 = pixel on, 0 = pixel off. `digits[n]` is the glyph for the
character `'0' + n`, so `digits[0]` draws "0" and `digits[9]` draws "9".

Usage with `Screen::setImage(x, y, w, h, data)`:

```cpp
screen.setImage(0, 0, DIGIT_WIDTH, DIGIT_HEIGHT, digits[3]); // draw "3" at (0,0)
```

## Letter Bitmaps

`watch.ino` also embeds the full uppercase alphabet in `letters[26]`, using the
same 5×7 row-major format as `digits`. `letters[n]` is the glyph for
`'A' + n` — `letters[0]` is "A", `letters[25]` is "Z". A separate
`colon[DIGIT_WIDTH * DIGIT_HEIGHT]` glyph is provided for punctuation
(e.g. `HH:MM` time displays); it uses two stacked 2×2 dot blocks.

```cpp
screen.setImage(0, 0, DIGIT_WIDTH, DIGIT_HEIGHT, letters['H' - 'A']); // draw "H"
screen.setImage(6, 0, DIGIT_WIDTH, DIGIT_HEIGHT, colon);              // draw ":"
```

`watch.ino` runs a 0x00000–0xFFFFF hex counter centered on the 128×64 screen.
`loop()` clears the screen, calls `drawNumber(counter)`, flushes with
`screen.display()`, waits 500 ms, then increments the counter and masks with
`0xFFFFF` so it wraps back to 0 after `FFFFF`.

`drawNumber(n)` extracts the base-16 nibbles of `n` (or a single `0` when
`n == 0`), picks `digits[nibble]` for 0–9 and `letters[nibble - 10]` for A–F,
computes the total pixel width (`count * DIGIT_WIDTH + (count - 1)` with 1 px
gaps), and horizontally centers the glyphs. It uses the module-level `screen`
object, which is declared at file scope so both `setup()` and `loop()` can
share it.


