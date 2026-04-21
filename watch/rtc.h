#ifndef RTC_H
#define RTC_H
#ifndef Arduino_h
#include <Arduino.h>
#endif
#ifndef _TIME_H_
#include <time.h>
#endif
#define RTC_ADDRESS 0x68
class RTC{
private:
	int SDA;
	int SCL;
	uint8_t address;
	void sendCommand(uint8_t cmd);
	void sendData(const uint8_t* data, size_t len);
public:
	RTC(int SDA, int SCL, int address=RTC_ADDRESS);
	void begin();
	time_t* getTime();
	int getYear();
	int getMonth();
	int getDay();
	int getDayofWeek();
	int getHour();
	int getMinute();
	int getSecond();
	void setYear(int year);
	void setMonth(int month);
	void setDay(int day);
	void setHour(int hour);
	void setMinute(int minute);
	void setSecond(int second);
};

#endif
