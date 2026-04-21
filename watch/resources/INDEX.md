# Watch Project - Datasheets & Resources

All components communicate over I2C unless otherwise noted.

## MCU - ESP32-C3 (RISC-V)
| File | Description |
|------|-------------|
| `ESP32-C3_Datasheet.pdf` | Pin definitions, electrical specs, peripheral overview |
| `ESP32-C3_Technical_Reference_Manual.pdf` | **The key doc for bare-metal** - I2C controller registers (Ch. 25), GPIO matrix, clock config, SPI, timers |

- I2C controller supports master/slave, 100kHz/400kHz
- Two I2C peripherals available (I2C0, I2C1)
- TRM Chapter 25: I2C register map and programming sequence

## Display - SSD1306 OLED 128x64 (I2C)
| File | Description |
|------|-------------|
| `SSD1306_Datasheet.pdf` | Full command table, GDDRAM layout, init sequence, timing |

- I2C address: `0x3C` (or `0x3D` if SA0 pin high)
- 128x64 pixels, organized in 8 pages of 8 rows each
- Key sections: Command Table (pg 28-32), Init sequence (pg 62), GDDRAM structure (pg 25)

## RTC - DS3231 (I2C)
| File | Description |
|------|-------------|
| `DS3231_RTC_Datasheet.pdf` | Register map, timekeeping, alarm, temp sensor, I2C protocol |

- I2C address: `0x68`
- Registers 0x00-0x12: time, date, alarms, control, status, temp
- BCD encoded time values
- Integrated TCXO, +/-2ppm accuracy

## EEPROM - AT24C32 (I2C)
| File | Description |
|------|-------------|
| `AT24C32_EEPROM_Datasheet.pdf` | Read/write sequences, page write limits, addressing |

- I2C address: `0x57` (configurable via A0-A2 pins)
- 32Kbit (4096 bytes), 32-byte page write
- 2-byte address for random read/write
- 5ms write cycle time

## IMU - LSM6DS3 6-axis Accel+Gyro (I2C)
| File | Description |
|------|-------------|
| `LSM6DS3_IMU_Datasheet.pdf` | Register map, FIFO config, interrupt routing, self-test |

- I2C address: `0x6A` (or `0x6B` if SDO/SA0 high)
- WHO_AM_I register (0x0F) = `0x69`
- Accel: +/-2/4/8/16g | Gyro: +/-125/245/500/1000/2000 dps
- Key registers: CTRL1_XL (0x10), CTRL2_G (0x11), STATUS_REG (0x1E), output regs (0x22-0x2D)

## Heart Rate - MAX30102 Pulse Oximeter (I2C)
| File | Description |
|------|-------------|
| `MAX30102_HeartRate_Datasheet.pdf` | Register map, FIFO config, LED drive, SpO2 algorithm hints |

- I2C address: `0x57`
- **Address conflict with AT24C32** - change AT24C32 address pins
- 32-sample FIFO, red + IR LED channels
- Key registers: FIFO (0x04-0x07), MODE_CONFIG (0x09), SPO2_CONFIG (0x0A), LED_PULSE (0x0C-0x0D)

## I2C Bus Summary

| Device | Address | Notes |
|--------|---------|-------|
| SSD1306 | 0x3C | Display |
| DS3231 | 0x68 | RTC |
| AT24C32 | 0x57 | EEPROM (default) - **change to avoid MAX30102 conflict** |
| LSM6DS3 | 0x6A | IMU |
| MAX30102 | 0x57 | Heart rate - **conflicts with AT24C32 default** |
