#pragma once
#include "definitions.h"

#include <stdio.h>
#include <stdlib.h>
#include <string>
#include "texture.h"


#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif



class wavBuffer
{
public:
	unsigned char* buffer;
	int bufferSize;

	int numChannels;
	int sampleRate;
	int bitsPerSample;
	int byteRate;
	int audioFormat;
};

class textureCache 
{
public:
	textureCache();
	
	std::string mFileName;


	texture* mTexture;

	unsigned char* mRgb;
	int mX, mY, mComp;
	bool mDirty;
};



class fileManager 
{
	public:

#ifndef IS_ANDROID
	static void setRootPath(std::string path);
#endif

	
#ifdef IS_ANDROID
	static void createZipPackage(const char *buffer);
#endif

	static void close();
	
	static bool fileExists(const char* fname);
	
	static bool FileOpen( const char* fname );
	
	static unsigned char* GetFileBuffer( const char* fname , int* fileLength);

	static unsigned char* getRGBBuffer(const char* fname,int *xout, int *yout, int *compout);

	static void deleteFileBuffer();

	static texture* loadTexture( const char* fname, bool wrap = true, bool pointSampling = false);


	static GLuint loadCubeTexture(const char* leftfname,
			const char* rightfname,
			const char* frontfname,
			const char* backfname,
			const char* upfname,
			const char* downfname);

	static GLuint loadJPGTextureFromBuffer(  unsigned  char* buffer, int size);

	static bool isEof();
	
	static void setFile(unsigned char *fileBuffer);
	
	static void skip(int n);
	
	static bool getBool();
	
	static int get8();
	
	static int get16();

	static int get32();

	static int get16le();

	static int get32le();
	
	static float getFloat();
	
	static float getFloatle();
	
	static unsigned char* loadBitmap(int *x, int *y, int *comp, int req_comp);
	
	static unsigned char* loadPNG(int *x, int *y, int *comp, int req_comp);
	
	static unsigned char* loadJPG(int *x, int *y, int *comp, int req_comp);

	static unsigned char* loadLr8(int *x, int *y, int *comp, int req_comp);	
	
	static textureCache* getTextureCache(const char* fileName);
	
	static void removeTexturefromCache( const char* fname);

	static void clearTextureCache();
	
	static void deleteTextures();

	static wavBuffer* loadWav(const char* fileName);

	static void getnle(void *outbuf, size_t size);


};
