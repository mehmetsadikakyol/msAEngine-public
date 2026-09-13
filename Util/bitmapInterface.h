#pragma once

#include "fileManager.h"
#include "glUtil.h"

class bitmapInterface {
	
public:
	
	bitmapInterface();
    
    void load(const char* fileName);
    
    int width;
    int height;
    int comp;
    unsigned char* buffer;

	texture* mTexture;

    GLuint textureId;

    bitmapInterface* getCopy();
    
    void getPixelColor(int x, int y, int* r, int *g, int *b, int *a);
    
    void setPixelColor(int x, int y, int r, int g, int b, int a);
    
    void reloadGPUTexture();
	
};
