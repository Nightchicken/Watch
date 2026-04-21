#include <Wire.h>
#include "screen.h"

Screen::Screen(int sda, int scl, uint8_t addr){
	this->address = addr;
	this->SDA = sda;
	this->SCL = scl;
	memset(this->framebuffer, 0, sizeof(this->framebuffer));
	memset(this->prevFramebuffer, 0xFF, sizeof(this->prevFramebuffer));
}

void Screen::sendCommand(uint8_t cmd) {
	Wire.beginTransmission(this->address);
	Wire.write(0x00);
	Wire.write(cmd);
	Wire.endTransmission();
}

void Screen::sendData(const uint8_t* data, size_t len) {
	Wire.beginTransmission(this->address);
	Wire.write(0x40);                       // control byte: next bytes are DATA
	for (size_t i = 0; i < len; i++) {
		Wire.write(data[i]);
	}
	Wire.endTransmission();
}

void Screen::begin() {
	Wire.begin(this->SDA, this->SCL, 100000);

	sendCommand(0xAE);                      // display off (always start here)

	sendCommand(0xD5); sendCommand(0x80);   // clock: divide ratio=0, osc freq=8 (default)
	sendCommand(0xA8); sendCommand(0x3F);   // multiplex ratio = 63 (64-line panel)
	sendCommand(0xD3); sendCommand(0x00);   // display offset = 0
	sendCommand(0x40);                      // start line = 0

	sendCommand(0x8D); sendCommand(0x14);   // CHARGE PUMP ENABLE  <-- required!
	sendCommand(0x20); sendCommand(0x00);   // memory addressing mode = horizontal

	sendCommand(0xA1);                      // segment remap (flip horizontal)
	sendCommand(0xC8);                      // COM scan direction (flip vertical)
	sendCommand(0xDA); sendCommand(0x12);   // COM pins: alternative, no L/R remap

	sendCommand(0x81); sendCommand(0x7F);   // contrast = 127 (mid brightness)
	sendCommand(0xD9); sendCommand(0xF1);   // pre-charge period
	sendCommand(0xDB); sendCommand(0x40);   // VCOMH deselect level

	sendCommand(0xA4);                      // output follows GDDRAM (not "all-on" test)
	sendCommand(0xA6);                      // non-inverted (0xA7 would invert)

	sendCommand(0xAF);                      // DISPLAY ON (last, after charge pump stabilizes)
}

void Screen::fill(){
	memset(this->framebuffer, 0xFF, sizeof(this->framebuffer));
	display();
}

void Screen::clear() {
	memset(this->framebuffer, 0, sizeof(this->framebuffer));
	display();
}

void Screen::setPixel(int x, int y, bool on){
	if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) return;
	// framebuffer is [page][col]: index = (y/8)*128 + x, bit = (y%8) within that byte
	int index = (y / 8) * SCREEN_WIDTH + x;
	uint8_t mask = 1 << (y % 8);
	if (on)	this->framebuffer[index] |=  mask;
	else	this->framebuffer[index] &= ~mask;
}

void Screen::setImage(int x, int y, int w, int h, const int* data){
	// data is a flat row-major 1-bit bitmap: data[row*w + col] = 0 or 1
	for (int row = 0; row < h; row++){
		for (int col = 0; col < w; col++){
			setPixel(x + col, y + row, data[row * w + col] != 0);
		}
	}
}

void Screen::display(){
	if (memcmp(this->framebuffer, this->prevFramebuffer, sizeof(this->framebuffer)) == 0) {
		return;
	}

	sendCommand(0x21); sendCommand(0x00); sendCommand(0x7F);   // column window 0..127
	sendCommand(0x22); sendCommand(0x00); sendCommand(0x07);   // page   window 0..7

	for (int i = 0; i < (int)sizeof(this->framebuffer); i += 16) {
		sendData(this->framebuffer + i, 16);
	}

	memcpy(this->prevFramebuffer, this->framebuffer, sizeof(this->framebuffer));
}
