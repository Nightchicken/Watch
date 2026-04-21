# LSM6DS3 IMU - Output Reference

All output values are 16-bit signed (two's complement), split across low and high byte registers.
Default byte order: LSB at lower address.


          I2C Details
-------------------------------
                  |   Value   |
-------------------------------
Address (SDO low) |   0x6A    |
-------------------------------
Address (SDO high)|   0x6B    |
-------------------------------
    Write byte    |0xD4 / 0xD6|
-------------------------------
    Read byte     |0xD5 / 0xD7|
-------------------------------
WHO_AM_I register |   0x0F    |
-------------------------------
  WHO_AM_I value  |   0x69    |
-------------------------------
    Max clock     |  400 kHz  |
-------------------------------


## Output Registers

      Gyroscope Output Registers
--------------------------------------
 |  Reg Low  | Reg High  |Description|
--------------------------------------
X|   0x22    |   0x23    |Pitch rate |
--------------------------------------
Y|   0x24    |   0x25    | Roll rate |
--------------------------------------
Z|   0x26    |   0x27    | Yaw rate  |
--------------------------------------

                Accelerometer Output Registers
--------------------------------------------------------------
 |      Reg Low      |     Reg High      |    Description    |
--------------------------------------------------------------
X|       0x28        |       0x29        |X-axis acceleration|
--------------------------------------------------------------
Y|       0x2A        |       0x2B        |Y-axis acceleration|
--------------------------------------------------------------
Z|       0x2C        |       0x2D        |Z-axis acceleration|
--------------------------------------------------------------

Temperature: 0x20 (Low), 0x21 (High)


## Converting Raw to Real Units

int16_t raw = (high_byte << 8) | low_byte;
float real_value = raw * sensitivity;


## Sensitivity

    Accelerometer Sensitivity
----------------------------------
       | FS_XL[1:0] |Sensitivity |
----------------------------------
+/- 2g |     00     |0.061 mg/LSB|
----------------------------------
+/- 16g|     01     |0.488 mg/LSB|
----------------------------------
+/- 4g |     10     |0.122 mg/LSB|
----------------------------------
+/- 8g |     11     |0.244 mg/LSB|
----------------------------------

                  Gyroscope Sensitivity
----------------------------------------------------------
            |  FS_G[1:0]   |    FS_125    | Sensitivity  |
----------------------------------------------------------
+/- 125 dps |      xx      |      1       |4.375 mdps/LSB|
----------------------------------------------------------
+/- 250 dps |      00      |      0       |8.75 mdps/LSB |
----------------------------------------------------------
+/- 500 dps |      01      |      0       |17.50 mdps/LSB|
----------------------------------------------------------
+/- 1000 dps|      10      |      0       |35.0 mdps/LSB |
----------------------------------------------------------
+/- 2000 dps|      11      |      0       |70.0 mdps/LSB |
----------------------------------------------------------


## Data Ready

                 STATUS_REG (0x1E)
----------------------------------------------------
     |         Flag         |       Meaning        |
----------------------------------------------------
Bit 0|         XLDA         |New accelerometer data|
----------------------------------------------------
Bit 1|         GDA          |  New gyroscope data  |
----------------------------------------------------
Bit 2|         TDA          | New temperature data |
----------------------------------------------------


## Init Sequence

1. Read 0x0F - expect 0x69
2. Write 0x12 (CTRL3_C) - set BDU bit6=1, IF_INC bit2=1
3. Write 0x10 (CTRL1_XL) - accel ODR[7:4] + full scale[3:2] + BW[1:0]
4. Write 0x11 (CTRL2_G) - gyro ODR[7:4] + full scale[3:2]
5. Poll 0x1E (STATUS_REG) - check data ready bits
6. Read 12 bytes from 0x22 for all gyro+accel output

ODR Settings (bits 7:4)
----------------
    |   Rate   |
----------------
0000|Power-down|
----------------
0001| 12.5 Hz  |
----------------
0010|  26 Hz   |
----------------
0011|  52 Hz   |
----------------
0100|  104 Hz  |
----------------
0101|  208 Hz  |
----------------
0110|  416 Hz  |
----------------
0111|  833 Hz  |
----------------
1000| 1.66 kHz |
----------------
