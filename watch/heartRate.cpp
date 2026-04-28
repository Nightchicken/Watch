#include "heartRate.h"
#include <Wire.h>

// Register addresses (datasheet pg 10-11)
#define REG_FIFO_WR_PTR   0x04
#define REG_OVF_COUNTER   0x05
#define REG_FIFO_RD_PTR   0x06
#define REG_FIFO_DATA     0x07
#define REG_FIFO_CONFIG   0x08
#define REG_MODE_CONFIG   0x09
#define REG_SPO2_CONFIG   0x0A
#define REG_LED1_PA       0x0C  // Red LED current
#define REG_LED2_PA       0x0D  // IR LED current

// Mode config bits
#define MODE_RESET        0x40
#define MODE_SPO2         0x03  // Red + IR channels

HeartRateSensor::HeartRateSensor(uint8_t address)
    : address(address), bufferIndex(0), bufferFull(false) {}

HeartRateSensor::~HeartRateSensor() {}

uint8_t HeartRateSensor::readReg(uint8_t reg) {
    Wire.beginTransmission(address);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(address, (uint8_t)1);
    return Wire.read();
}

void HeartRateSensor::writeReg(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(address);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

void HeartRateSensor::begin() {
    writeReg(REG_MODE_CONFIG, MODE_RESET);
    delay(10);

    // Clear FIFO pointers before enabling
    writeReg(REG_FIFO_WR_PTR, 0x00);
    writeReg(REG_OVF_COUNTER, 0x00);
    writeReg(REG_FIFO_RD_PTR, 0x00);

    // FIFO: no averaging, rollover enabled, A_FULL threshold = 17 unread samples
    writeReg(REG_FIFO_CONFIG, 0x1F);

    // SpO2 config: ADC range 4096nA (01), 100 SPS (001), 411µs pulse / 18-bit ADC (11)
    // Bits: [6:5]=01, [4:2]=001, [1:0]=11 → 0x27
    writeReg(REG_SPO2_CONFIG, 0x27);

    // LED current ~12.6mA each (0x3F per Table 8)
    writeReg(REG_LED1_PA, 0x3F);
    writeReg(REG_LED2_PA, 0x3F);

    writeReg(REG_MODE_CONFIG, MODE_SPO2);
}

void HeartRateSensor::readFIFO(uint32_t &red, uint32_t &ir) {
    Wire.beginTransmission(address);
    Wire.write(REG_FIFO_DATA);
    Wire.endTransmission(false);
    Wire.requestFrom(address, (uint8_t)6);

    // Red = LED1 (3 bytes), IR = LED2 (3 bytes); data is left-justified 18-bit
    uint32_t r0 = Wire.read(), r1 = Wire.read(), r2 = Wire.read();
    uint32_t i0 = Wire.read(), i1 = Wire.read(), i2 = Wire.read();

    red = ((r0 & 0x03) << 16) | (r1 << 8) | r2;
    ir  = ((i0 & 0x03) << 16) | (i1 << 8) | i2;
}

void HeartRateSensor::collectSamples(int count) {
    uint8_t wrPtr    = readReg(REG_FIFO_WR_PTR) & 0x1F;
    uint8_t rdPtr    = readReg(REG_FIFO_RD_PTR)  & 0x1F;
    uint8_t ovf      = readReg(REG_OVF_COUNTER);

    // wrPtr == rdPtr means empty OR overflowed — check OVF to tell them apart
    int available = (ovf > 0) ? 32 : ((wrPtr - rdPtr + 32) & 0x1F);
    if (available == 0) return;
    if (ovf > 0) writeReg(REG_OVF_COUNTER, 0);

    int toRead = (count < available) ? count : available;
    for (int i = 0; i < toRead; i++) {
        uint32_t red, ir;
        readFIFO(red, ir);
        redBuffer[bufferIndex] = red;
        irBuffer[bufferIndex]  = ir;
        bufferIndex = (bufferIndex + 1) % HR_BUFFER_SIZE;
        if (bufferIndex == 0) bufferFull = true;
    }
}

bool HeartRateSensor::isSignalLost() {
    int available = bufferFull ? HR_BUFFER_SIZE : bufferIndex;
    if (available == 0) return false;
    int count = (available < 32) ? available : 32;
    for (int i = 0; i < count; i++) {
        int idx = (bufferIndex - 1 - i + HR_BUFFER_SIZE) % HR_BUFFER_SIZE;
        if (irBuffer[idx] > 0) return false;
    }
    return true;
}

int HeartRateSensor::getSampleCount() {
    return bufferFull ? HR_BUFFER_SIZE : bufferIndex;
}

float HeartRateSensor::getHeartRate() {
}

float HeartRateSensor::getO2() {
    int len = bufferFull ? HR_BUFFER_SIZE : bufferIndex;
    if (len < 50) return -1.0f;

    uint32_t redMax = 0, redMin = 0xFFFFFF;
    uint32_t irMax  = 0, irMin  = 0xFFFFFF;
    uint32_t redSum = 0, irSum  = 0;

    for (int i = 0; i < len; i++) {
        if (redBuffer[i] > redMax) redMax = redBuffer[i];
        if (redBuffer[i] < redMin) redMin = redBuffer[i];
        if (irBuffer[i]  > irMax)  irMax  = irBuffer[i];
        if (irBuffer[i]  < irMin)  irMin  = irBuffer[i];
        redSum += redBuffer[i];
        irSum  += irBuffer[i];
    }

    float dcRed = (float)redSum / len;
    float dcIr  = (float)irSum  / len;
    float acRed = redMax - redMin;
    float acIr  = irMax  - irMin;

    if (dcRed == 0.0f || dcIr == 0.0f || acIr == 0.0f) return 0.0f;

    // R = (AC_red/DC_red) / (AC_ir/DC_ir); SpO2 empirical fit for MAX30102
    float R = (acRed / dcRed) / (acIr / dcIr);
    float spo2 = 104.0f - 17.0f * R;

    if (spo2 > 100.0f) spo2 = 100.0f;
    if (spo2 <   0.0f) spo2 =   0.0f;
    return spo2;
}
