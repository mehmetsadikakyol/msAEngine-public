#include "fileReaderWriter.h"

#include <string.h>
#include <stdio.h>
#include <sstream>
#include <sys/stat.h>

#include "fileManager.h"
#include "glUtil.h"
#include <string>


FILE* gfile = NULL;

void deleteFile(std::string fileName)
{
    remove(fileName.c_str());
}

bool beginSave(std::string fileName, int headerChunk)
{
    gfile = NULL;
    gfile = fopen(fileName.c_str(),"wb");

	if (gfile != NULL)
	{
        fwrite(&headerChunk, sizeof(int), 1, gfile);
        return true;
    }
    return false;
}

void endSave()
{
    fclose(gfile);
}

bool beginLoad(std::string fileName, int headerChunk)
{
    gfile = NULL;

    gfile = fopen(fileName.c_str(),"rb");

	if (gfile != NULL)
	{
		int header = 0;
		fread(&header, sizeof(int), 1, gfile);
		if (header == headerChunk)
			return true;
		else
		{
			LOGE("begin load failed chunks : %i, %i", headerChunk,header );
		}
    }
	else
	{
		LOGE("file not found : %s",fileName.c_str() );
	}
    return false;
}

void endLoad()
{
    fclose(gfile);
}

void saveChar(unsigned char val)
{
	fwrite(&val, sizeof(unsigned char), 1, gfile);
}

void saveInt(int val)
{
    fwrite(&val, sizeof(int), 1, gfile);
}

void saveIvec3(ivec3 val)
{
    fwrite(&val.x, sizeof(int), 1, gfile);
	fwrite(&val.y, sizeof(int), 1, gfile);
	fwrite(&val.z, sizeof(int), 1, gfile);
}

void saveIvec2(ivec2 val)
{
    fwrite(&val.x, sizeof(int), 1, gfile);
	fwrite(&val.y, sizeof(int), 1, gfile);	
}

void saveFloat(float val)
{
	fwrite(&val, sizeof(float), 1, gfile);
}

void saveString(std::string val)
{
    int size = val.length();
    fwrite(&size, sizeof(int), 1, gfile);


    for(int i = 0; i < size; i++)
    {
        char c = val[i];
        fwrite(&c, sizeof(char), 1, gfile);
    }

}

void saveWideString(std::wstring val)
{
    int size = val.length();
    fwrite(&size, sizeof(int), 1, gfile);


    for(int i = 0; i < size; i++)
    {
        wchar_t c = val[i];		
        fwrite(&c, sizeof(wchar_t), 1, gfile);
    }

}

int loadInt()
{
    int val = 0;
    fread(&val, sizeof(int), 1, gfile);
    return val;
}

ivec3 loadIvec3()
{
    ivec3 val(0,0,0);
    fread(&val.x, sizeof(int), 1, gfile);
	fread(&val.y, sizeof(int), 1, gfile);
	fread(&val.z, sizeof(int), 1, gfile);
    return val;
}

ivec2 loadIvec2()
{
    ivec2 val(0,0);
    fread(&val.x, sizeof(int), 1, gfile);
	fread(&val.y, sizeof(int), 1, gfile);	
    return val;
}

unsigned char* loadBuffer(int size)
{
	unsigned char* data = new unsigned char[size];
	fread(data, sizeof(unsigned char), size, gfile);	
	return data;
}

void saveBuffer(unsigned char* data, int size)
{
	fwrite(data, sizeof(unsigned char), size, gfile);	
}



unsigned char loadChar()
{
	unsigned char val = 0;
	fread(&val, sizeof(unsigned char), 1, gfile);
	return val;
}


float loadFloat()
{
    float val = 0.0f;
    fread(&val, sizeof(float), 1, gfile);
    return val;
}

std::string loadString()
{
    int size = 0;
    fread(&size, sizeof(int), 1, gfile);
    std::string val;

    for(int i = 0; i < size; i++)
    {
        char c;
        fread(&c, sizeof(char), 1, gfile);
        val += c;
    }


    return val;
}

std::wstring loadWideString()
{
    int size = 0;
    fread(&size, sizeof(int), 1, gfile);
    std::wstring val;

    for(int i = 0; i < size; i++)
    {
        wchar_t c;		
        fread(&c, sizeof(wchar_t), 1, gfile);
        val += c;
    }


    return val;
}

/*void createDir(std::string dirName)
{
	mkdir(dirName.c_str(), 0770);
}*/

std::string getFileName(const char* fileName)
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

	for (int i = lastSlashIndex; i < strlength - 4; i ++)
	{
		char c = fileName[i];
		name += c;
	}


	return name;
}

