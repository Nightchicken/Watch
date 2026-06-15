#include <Arduino.h>
#include <Wire.h>
#include "screen.h"
#include "rtc.h"
#include "heartRate.h"
#include "images.h"
int I2C_SDA = 6;
int I2C_SCL = 7;

Screen screen = Screen(I2C_SDA, I2C_SCL);
RTC rtc = RTC(I2C_SDA, I2C_SCL);
HeartRateSensor hrs = HeartRateSensor();
void setup() {
  Serial.begin(115200);

  pinMode(I2C_SDA, INPUT_PULLUP);
  pinMode(I2C_SCL, INPUT_PULLUP);
  screen.begin();
  rtc.begin();
  hrs.begin();
  screen.clear();
  rtc.setHour(2);
  rtc.setMinute(4);
}

void watchFace(Screen* screen) {
  int hour = rtc.getHour();
  int minute = rtc.getMinute();
  int second = rtc.getSecond();

  int hour_tens = hour / 10;
  int hour_ones = hour % 10;
  int min_tens = minute / 10;
  int min_ones = minute % 10;
  int sec_tens = second / 10;
  int sec_ones = second % 10;

  int x_pos = 35;
  int y_pos = 28;

  screen->setImage(x_pos, y_pos, images::DIGIT_WIDTH, images::DIGIT_HEIGHT, images::digits[hour_tens]);
  x_pos += images::DIGIT_WIDTH + 1;

  screen->setImage(x_pos, y_pos, images::DIGIT_WIDTH, images::DIGIT_HEIGHT, images::digits[hour_ones]);
  x_pos += images::DIGIT_WIDTH + 1;

  screen->setImage(x_pos, y_pos, images::DIGIT_WIDTH, images::DIGIT_HEIGHT, images::colon);
  x_pos += images::DIGIT_WIDTH + 1;

  screen->setImage(x_pos, y_pos, images::DIGIT_WIDTH, images::DIGIT_HEIGHT, images::digits[min_tens]);
  x_pos += images::DIGIT_WIDTH + 1;

  screen->setImage(x_pos, y_pos, images::DIGIT_WIDTH, images::DIGIT_HEIGHT, images::digits[min_ones]);
  x_pos += images::DIGIT_WIDTH + 1;

  screen->setImage(x_pos, y_pos, images::DIGIT_WIDTH, images::DIGIT_HEIGHT, images::colon);
  x_pos += images::DIGIT_WIDTH + 1;

  screen->setImage(x_pos, y_pos, images::DIGIT_WIDTH, images::DIGIT_HEIGHT, images::digits[sec_tens]);
  x_pos += images::DIGIT_WIDTH + 1;

  screen->setImage(x_pos, y_pos, images::DIGIT_WIDTH, images::DIGIT_HEIGHT, images::digits[sec_ones]);
}

void heartFace(Screen* screen) {
  screen->clear();
  if (hrs.getSampleCount() < HR_BUFFER_SIZE) {
    int x_pos = 35;
    int y_pos = 28;
    screen->setImage(x_pos, y_pos, images::DIGIT_WIDTH, images::DIGIT_HEIGHT, images::letters[14]);
    x_pos += images::DIGIT_WIDTH + 1;

    screen->setImage(x_pos, y_pos, images::DIGIT_WIDTH, images::DIGIT_HEIGHT, images::letters[0]);
    x_pos += images::DIGIT_WIDTH + 1;
    return;
  }
  int x_pos;
  int y_pos;
}


void loop() {
  hrs.collectSamples();
  heartFace(&screen);
  screen.display();
  delay(100);
}
