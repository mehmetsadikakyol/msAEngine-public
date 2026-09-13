
#include "bitmapInterface.h"


bitmapInterface::bitmapInterface()
{
	buffer = NULL;
    width = 0;
    height = 0;

    textureId = 0;

	mTexture = new texture();
}

void bitmapInterface::load(const char* fileName)
{
	buffer = fileManager::getRGBBuffer(fileName,&width, &height, &comp);
}

bitmapInterface* bitmapInterface::getCopy()
{
    bitmapInterface* ret = new bitmapInterface;
    
    ret->width = width;
    ret->height = height;
    ret->comp = comp;
    
    ret->buffer = (unsigned char*) malloc(width * height * comp);
    
    memcpy(ret->buffer, buffer, width * height * comp);
    
    return ret;
}

void bitmapInterface::getPixelColor(int x, int y, int* r, int *g, int *b, int *a)
{
	if (x >= width || x < 0)
		return;

	if (y >= height || y < 0)
		return;

    (*r) = buffer[(y * width + x) * comp + 0];
    (*g) = buffer[(y * width + x) * comp + 1];
    (*b) = buffer[(y * width + x) * comp + 2];
	if (comp == 4)
		(*a) = buffer[(y * width + x) * comp + 3];
}

void bitmapInterface::setPixelColor(int x, int y, int r, int g, int b, int a)
{

	if (x >= width || x < 0)
		return;

	if (y >= height || y < 0)
		return;

    buffer[(y * width + x) * comp + 0] = r;
    buffer[(y * width + x) * comp + 1] = g;
    buffer[(y * width + x) * comp + 2] = b;
	if (comp == 4)
		buffer[(y * width + x) * comp + 3] = a;
}

void bitmapInterface::reloadGPUTexture()
{

    if (textureId > 0)
    {
        glDeleteTextures( 1, &textureId );
    }

    textureId = 0;
    
    if (buffer != NULL)
    {
        bool wrap = true;
        
        glGenTextures(1, &textureId);
        
        glBindTexture(GL_TEXTURE_2D, textureId);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,  GL_NEAREST);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,  GL_LINEAR);
        if (wrap)
        {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,      GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,      GL_REPEAT);
        }
        else
        {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,     GL_CLAMP_TO_EDGE );
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,     GL_CLAMP_TO_EDGE );
            
        }
        
        if (comp == 4)
        {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                         width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, buffer);
        }
        else
        {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB,
                         width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, buffer);
        }
    }

	
	mTexture->setTextureID(textureId);
	mTexture->mDirty = false;
}

