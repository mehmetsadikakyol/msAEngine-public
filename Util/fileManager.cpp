#include "definitions.h"



#include "fileManager.h"
#include <string.h>
#include <vector>

#include "glUtil.h"
#ifdef IS_ANDORID
#include <unistd.h>
#endif
#ifdef IS_IOS
#include <unistd.h>
#endif
#include <iostream>
#include <fstream>



#ifdef IS_ANDROID

#include <zip.h>
#include <zipint.h>

zip   *gPkgZip = NULL;
char packageName[1024] = {0};

#endif

#ifndef IS_ANDROID
std::string gRootPath;
#endif



unsigned char *gFileBuffer = NULL;
int gPos = 0;
int gLength = 0;



std::vector<textureCache*> gTextureCacheList;
int gFastReload = 0;


#ifndef IS_ANDROID


std::ifstream::pos_type filesize(const char* filename)
{
    std::ifstream in(filename, std::ifstream::in | std::ifstream::binary);
    in.seekg(0, std::ifstream::end);
    return in.tellg();
}

std::string getFileNamelocal(const char* fileName)
{

	int strlength = strlen(fileName);

	int lastSlashIndex = 0;
	for (int i = 0; i < strlength; i ++)
	{
		if ( fileName[i] == '\\' || fileName[i] == '/')
		{
			lastSlashIndex = i + 1;
		}
	}
    std::string name;

	for (int i = lastSlashIndex; i <= strlength; i ++)
	{
		name += fileName[i];
	}

	return name;
}


void fileManager::setRootPath(std::string path)
{
    gRootPath = path;

}

#endif



textureCache::textureCache()
{
	mDirty = true;
}

void fileManager::deleteFileBuffer()
{
   if (gFileBuffer != NULL)
      free(gFileBuffer);

   gFileBuffer = NULL;
   gPos = 0; 
}

textureCache* fileManager::getTextureCache(const char* fileName)
{
	for (int i = 0; i < gTextureCacheList.size(); i++)
	{
		textureCache* tc = gTextureCacheList[i];
		if(tc->mFileName.compare(fileName) == 0)
		{
			return tc;
		}
	}
	return NULL;
}
void fileManager::removeTexturefromCache( const char* fname)
{
    for (int i = 0; i < gTextureCacheList.size(); i++)
	{
		textureCache* tc = gTextureCacheList[i];
		if(tc->mFileName.compare(fname) == 0)
		{
            gTextureCacheList.erase(gTextureCacheList.begin() + i, gTextureCacheList.begin() +i + 1);
			break;
		}
	}
}

void fileManager::deleteTextures()
{

	for (int i = 0; i < gTextureCacheList.size(); i++)
	{
		textureCache* tc = gTextureCacheList[i];
		GLuint id = tc->mTexture->getTextureID();
		glDeleteTextures( 1, &id );
		tc->mDirty = true;	
	}
	gTextureCacheList.clear();

}

void fileManager::clearTextureCache()
{
	if (gFastReload != 1)
	{
		gTextureCacheList.clear();
	}
	else
	{
		for (int i = 0; i < gTextureCacheList.size(); i++)
		{
			textureCache* tc = gTextureCacheList[i];
			tc->mDirty = true;	
		}
				
	}
}



void fileManager::skip(int n)
{
	gPos += n;
}

bool fileManager::getBool()
{
	if(get8() > 0)
		return true;
	else
		return false;
}
int fileManager::get8()
{
	// TODO: signed for android ?? test it
	int c = (unsigned char)gFileBuffer[gPos];
	gPos ++;
	return c;
}
int fileManager::get16(void)
{
   int z = get8();
   return (z << 8) + get8();
}

int fileManager::get32(void)
{
   int z = get16();
   return (z << 16) + get16();
}

int fileManager::get16le(void)
{
   int z = get8();
   return z + (get8() << 8);
}

int fileManager::get32le(void)
{
   int z = get16le();
   return z + (get16le() << 16);
}

void fileManager::getnle(void *outbuf, size_t size)
{
   memcpy(outbuf , gFileBuffer + (size_t)gPos, size);
   gPos += size;
}

float fileManager::getFloat()
{
	float f;
	unsigned char b[4];
	b[3] = get8();
	b[2] = get8();
	b[1] = get8();
	b[0] = get8();
	memcpy(&f, &b, sizeof(f));
	return f;
	
}
	
float fileManager::getFloatle()
{
	float f;
	unsigned char b[4];
	b[0] = get8();
	b[1] = get8();
	b[2] = get8();
	b[3] = get8();
	memcpy(&f, &b, sizeof(f));
	return f;
	
}

bool fileManager::isEof()
{
   if(gPos >= gLength )
   return true;
   else   
   return false;
}

void fileManager::setFile(unsigned char *fileBuffer)
{
	gFileBuffer = fileBuffer;
	gPos = 0;
}

#ifdef IS_ANDROID
void fileManager::createZipPackage(const char *buffer)
{

	int error;
    gPkgZip = zip_open( buffer, 0, &error );
    strcpy( packageName, buffer );
    if( gPkgZip == NULL )
    {
       LOGE("Failed to open apk: %i", error );
    }
    else
    {
   		LOGE("apk name: %s", buffer );
   		
   		int n =  gPkgZip->cdir->nentry;
    	//for (int i=0; i<n; i++)
	    	//LOGE("%s", gPkgZip->cdir->entry[i].filename );
    }
}
#endif

void fileManager::close()
{
#ifdef IS_ANDROID
	if (gPkgZip != NULL)
	{
		zip_close(gPkgZip);
		gPkgZip = NULL;
	}
#endif
}

bool fileManager::fileExists(const char* fname)
{
#ifdef IS_ANDROID
   if( gPkgZip != NULL )
   {
      int result = zip_name_locate( gPkgZip, fname, 0);
      return result != -1;
   }
#endif

#ifndef IS_ANDROID
#if defined (IS_IOS) 
   std::string fileName = gRootPath + "/" + getFileNamelocal(fname);
#endif


#if defined(IS_PC)
   std::string fileName = fname;
#endif

   if (FILE *file = fopen(fileName.c_str(), "r"))
   {
       fclose(file);
       return true;
   }
#endif

   return false;

}


unsigned char* fileManager::GetFileBuffer( const char* fname, int* fileLength )
{
#ifdef IS_ANDROID
   zip_file *zfile = zip_fopen( gPkgZip, fname, 0 );
   uint32_t offset = 0;
   uint32_t length = 0;

   if( zfile != NULL )
   {
      offset = zfile->fpos;
      length = zfile->bytes_left;


	  // bunu ekledim---------------------------
      if (gFileBuffer != NULL)
          free(gFileBuffer);

      gFileBuffer = NULL;
      gPos = 0;
	  // bunu ekledim---------------------------

      //Alloc memory for its uncompressed contents
   	  unsigned char *fileBuffer = (unsigned char *)malloc(length);

      //Read the compressed file
      zip_fread(zfile, fileBuffer, length);
  
	  if(gFileBuffer != NULL)
	  {
		free(gFileBuffer);
		gFileBuffer = NULL;
	  }

      setFile(fileBuffer);
     
      zip_fclose( zfile );
      zfile = NULL;
      (*fileLength) = length;
      return fileBuffer;
     
   } 
   else  
   {
      return NULL;
   }
#endif

#ifndef IS_ANDROID
   if (gFileBuffer != NULL)
       free(gFileBuffer);

   gFileBuffer = NULL;
   gPos = 0; 

#if defined (IS_IOS)
   std::string fileName = gRootPath + "/" + getFileNamelocal(fname);
#endif

#if defined(IS_PC)
   std::string fileName = fname;
#endif
   gLength = filesize(fileName.c_str());

   (*fileLength) = gLength;


   gFileBuffer = (unsigned char *)malloc(gLength);

   if (FILE *file = fopen(fileName.c_str(), "rb"))
   {
       fread(&gFileBuffer[0], sizeof(unsigned char), gLength, file);
       fclose(file);
	   
   }

   return gFileBuffer;
#endif

}


bool fileManager::FileOpen( const char* fname )
{
#ifdef IS_ANDROID
   zip_file *zfile = zip_fopen( gPkgZip, fname, 0 );
   uint32_t offset = 0;
   uint32_t length = 0;

   if( zfile != NULL )
   {
      offset = zfile->fpos;
      length = zfile->bytes_left;
     
  	  
      //Alloc memory for its uncompressed contents
      unsigned char *fileBuffer =(unsigned char *)malloc(length);

      //Read the compressed file
      zip_fread(zfile, fileBuffer, length);
  
 	  gLength = length;
  
	  if(gFileBuffer != NULL)
	  {
		free(gFileBuffer);
		gFileBuffer = NULL;
	  }
      setFile(fileBuffer);
     
      zip_fclose( zfile );
      zfile = NULL;
      return true;
     
   } 
   else  
   {
      return false;
   }
#endif

#ifndef IS_ANDROID
   if (gFileBuffer != NULL)
       free(gFileBuffer);

   gPos = 0;


#if defined (IS_IOS) 
   std::string fileName = gRootPath + "/" + getFileNamelocal(fname);
#endif

#if defined(IS_PC)
   std::string fileName = fname;
#endif

   gLength = filesize(fileName.c_str());

   gFileBuffer = (unsigned char *)malloc(gLength);

   if (FILE *file = fopen(fileName.c_str(), "rb"))
   {
       fread(&gFileBuffer[0], sizeof(unsigned char), gLength, file);
       fclose(file);
       return true;
   }
   else
   {
       return false;
   }
#endif


}
