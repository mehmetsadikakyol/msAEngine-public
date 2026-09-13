#include "fileManager.h"
#include <string.h>
#include <vector>
#include "glUtil.h"
#include "definitions.h"





wavBuffer* fileManager::loadWav(const char* fileName)
{
	wavBuffer* wavBuf = NULL;
			
  	if(fileExists(fileName))
	{

         int len;
	     unsigned char* fileBuffer = fileManager::GetFileBuffer(fileName, &len);

	     wavBuf = new wavBuffer();

	     std::string header = "";
	     header += get8();
	     header += get8();
	     header += get8();
	     header += get8();

	     if (strcmp("RIFF", header.c_str()) != 0)
	     {
	    	 //LOGE("INVALID FORMAT");
	    	 return NULL;
	     }

	     int chunkSize = get32le();

	     std::string format = "";
	     format += get8();
	     format += get8();
	     format += get8();
	     format += get8();

	   	 std::string subchunk1ID = "";
	   	 subchunk1ID += get8();
	   	 subchunk1ID += get8();
	   	 subchunk1ID += get8();
	   	 subchunk1ID += get8();

	     int subchunk1Size = get32le();

	     int audioFormat = get16le();

	     int numChannels = get16le();

	     int sampleRate = get32le();

	     int byteRate = get32le();

	     int blockAlign = get16le();

	     int bitsPerSample = get16le();

	     std::string subchunk2ID = "";
	     subchunk2ID += get8();
	     subchunk2ID += get8();
	     subchunk2ID += get8();
	     subchunk2ID += get8();

	     int subchunk2Size = get32le();

		 unsigned char* buffer = (unsigned char *)malloc(subchunk2Size);

	     for (int i = 0; i < subchunk2Size; i++)
	     {
	    	 buffer[i] = get8();
	     }

	     wavBuf->buffer = buffer;
	     wavBuf->bufferSize = subchunk2Size;
	     wavBuf->numChannels = numChannels;
	     wavBuf->sampleRate = sampleRate;
	     wavBuf->bitsPerSample = bitsPerSample;
	     wavBuf->byteRate = byteRate;
	     wavBuf->audioFormat = audioFormat;

		 fileManager::deleteFileBuffer();
		 fileManager::setFile(NULL);
	}

  	return wavBuf;
}
