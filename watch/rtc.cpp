#include "rtc.h" 
#include <Wire.h>

#define RTC_SEC_REG 0x00
#define RTC_MIN_REG 0x01
#define RTC_HOUR_REG 0x02
#define RTC_DAY_REG 0x03
#define RTC_DATE_REG 0x04
#define RTC_MONTH_REG 0x05
#define RTC_YEAR_REG 0x06

uint8_t bcdToDec(uint8_t bcd) { // The rtc stores values in nibbles rather than binary 60 (000111100) it is (0110 0000)
  return (bcd >> 4) * 10 + (bcd & 0x0F);
}

uint8_t decToBcd(uint8_t dec) {
  return ((dec / 10) << 4) | (dec % 10);
}

RTC::RTC(int SDA, int SCL, int address){
	this->SDA = SDA;
	this->SCL = SCL;
	this->address = address;
}

void RTC::begin() {
  Wire.begin(this->SDA, this->SCL);
}

void RTC::sendCommand(uint8_t cmd) {
  Wire.beginTransmission(this->address);
  Wire.write(cmd);
  Wire.endTransmission();
}

void RTC::sendData(const uint8_t* data, size_t len) {
  Wire.beginTransmission(this->address);
  for (size_t i = 0; i < len; i++) {
    Wire.write(data[i]);
  }
  Wire.endTransmission();
}

time_t* RTC::getTime() {
  static time_t timestamp;
  struct tm timeinfo = {};

  timeinfo.tm_year = getYear() - 1900;
  timeinfo.tm_mon = getMonth() - 1;
  timeinfo.tm_mday = getDay();
  timeinfo.tm_hour = getHour();
  timeinfo.tm_min = getMinute();
  timeinfo.tm_sec = getSecond();
  timeinfo.tm_wday = getDayofWeek();

  timestamp = mktime(&timeinfo);
  return &timestamp;
}

int RTC::getYear() {
  Wire.beginTransmission(this->address);
  Wire.write(RTC_YEAR_REG);
  Wire.endTransmission();
  Wire.requestFrom(this->address, 1);
  uint8_t year = Wire.read();
  return 2000 + bcdToDec(year);
}

int RTC::getMonth() {
  Wire.beginTransmission(this->address);
  Wire.write(RTC_MONTH_REG);
  Wire.endTransmission();
  Wire.requestFrom(this->address, 1);
  uint8_t month = Wire.read();
  return bcdToDec(month & 0x1F); // mask the first 5 bits because bcd of 12 needs 1 2
}

int RTC::getDay() {
  Wire.beginTransmission(this->address);
  Wire.write(RTC_DATE_REG);
  Wire.endTransmission();
  Wire.requestFrom(this->address, 1);
  uint8_t day = Wire.read();
  return bcdToDec(day);
}

int RTC::getDayofWeek() {
  Wire.beginTransmission(this->address);
  Wire.write(RTC_DAY_REG);
  Wire.endTransmission();
  Wire.requestFrom(this->address, 1);
  uint8_t dow = Wire.read();
  return bcdToDec(dow);
}

int RTC::getHour() {
  Wire.beginTransmission(this->address);
  Wire.write(RTC_HOUR_REG);
  Wire.endTransmission();
  Wire.requestFrom(this->address, 1);
  uint8_t hour = Wire.read();
  return bcdToDec(hour & 0x3F); // mask the the first 6 bits, hour is formed in 24 hour periods
}

int RTC::getMinute() {
  Wire.beginTransmission(this->address);
  Wire.write(RTC_MIN_REG);
  Wire.endTransmission();
  Wire.requestFrom(this->address, 1);
  uint8_t minute = Wire.read();
  return bcdToDec(minute);
}

int RTC::getSecond() {
  Wire.beginTransmission(this->address);
  Wire.write(RTC_SEC_REG);
  Wire.endTransmission();
  Wire.requestFrom(this->address, 1);
  uint8_t second = Wire.read();
  return bcdToDec(second & 0x7F); // masking the first 7 bits needs it for 60 seconds
}

void RTC::setYear(int year) {
  uint8_t data[] = {RTC_YEAR_REG, decToBcd(year - 2000)};
  sendData(data, 2);
}

void RTC::setMonth(int month) {
  uint8_t data[] = {RTC_MONTH_REG, decToBcd(month)};
  sendData(data, 2);
}

void RTC::setDay(int day) {
  uint8_t data[] = {RTC_DATE_REG, decToBcd(day)};
  sendData(data, 2);
}

void RTC::setHour(int hour) {
  uint8_t data[] = {RTC_HOUR_REG, decToBcd(hour)};
  sendData(data, 2);
}

void RTC::setMinute(int minute) {
  uint8_t data[] = {RTC_MIN_REG, decToBcd(minute)};
  sendData(data, 2);
}

void RTC::setSecond(int second) {
  uint8_t data[] = {RTC_SEC_REG, decToBcd(second)};
  sendData(data, 2);
}
