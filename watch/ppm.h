#ifndef PPM_H
#define PPM_H
#include <memory.h>
struct PPM{
public:
	char header[2];
	int size[2];
	int* data;
	PPM(char header[2], int size[2]){
		if (header == "P1"){
			this->header[0] = header[0];
			this->header[1] = header[1];
			this->size[0] = size[0];
			this->size[1] = size[1];
			this->data = (int*)malloc(sizeof(int)*size[0]*size[1]);
		}
		if (header =="P3"){
			this->header[0] = header[0];
			this->header[1] = header[1];
			this->size[0] = size[0];
			this->size[1] = size[1];
			this->data = (int*)malloc(sizeof(int)*size[0]*size[1]*3);
		}
	}
	~PPM(){
		free(data);
	}
	int* getData(){
		if (this->header[1] == '1'){
			return this->data;
		}
		if (this->header[1] == '3'){
			// Convert RGB triplets to 1-bit grayscale, in-place.
			// Input  layout: data[0..W*H*3-1] = R0,G0,B0, R1,G1,B1, ...
			// Output layout: data[0..W*H-1]   = 0 or 1 per pixel.
			// Reads (index 3k..3k+2) always stay ahead of writes (index k), so in-place is safe.
			int pixels = this->size[0] * this->size[1];
			const int threshold = 3 * 127;   // 50% of (R+G+B) with maxval=255
			for (int i = 0; i < pixels; i++){
				int r = this->data[i * 3 + 0];
				int g = this->data[i * 3 + 1];
				int b = this->data[i * 3 + 2];
				this->data[i] = ((r + g + b) > threshold) ? 1 : 0;
			}
			return this->data;
		}
		return nullptr;
	}
};





#endif

