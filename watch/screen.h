#ifndef SCREEN_H
#define SCREEN_H

#ifndef Arduino_h
#include <Arduino.h>
#endif

#define SCREEN_ADDRESS 0x3C
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

class Screen{
private:
	int SDA;
	int SCL;
	uint8_t address;
	uint8_t framebuffer[SCREEN_WIDTH * SCREEN_HEIGHT / 8];   // 1024 bytes
	uint8_t prevFramebuffer[SCREEN_WIDTH * SCREEN_HEIGHT / 8];   // 1024 bytes
	void sendCommand(uint8_t cmd);
	void sendData(const uint8_t* data, size_t len);
public:
	Screen(int sda, int scl, uint8_t addr = SCREEN_ADDRESS);
	void begin();
	void fill();
	void clear();
	void setPixel(int x, int y, bool on);
	void setImage(int x, int y, int w, int h, const int* data);
	void display();
};



#endif
