#ifndef HEARTRATE_H
#define HEARTRATE_H

#include <Arduino.h>
#include <stdint.h>

#define MAX30102_ADDRESS  0x57
#define HR_SAMPLE_RATE    100   // samples per second (SPO2_SR = 001)
#define HR_BUFFER_SIZE    800   // 4 seconds of samples

class HeartRateSensor {
private:
    uint8_t address;
    uint32_t irBuffer[HR_BUFFER_SIZE];
    uint32_t redBuffer[HR_BUFFER_SIZE];
    int bufferIndex;
    bool bufferFull;

    uint8_t readReg(uint8_t reg);
    void writeReg(uint8_t reg, uint8_t value);
    void readFIFO(uint32_t &red, uint32_t &ir);

public:
    HeartRateSensor(uint8_t address = MAX30102_ADDRESS);
    ~HeartRateSensor();
    void begin();
    void collectSamples(int count = 32);
    int getSampleCount();
    bool isSignalLost();
    float getHeartRate();
    float getO2();
};

#endif
