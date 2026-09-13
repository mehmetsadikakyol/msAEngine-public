#pragma once

#include <string>
#include "vec3.h"
#include "vec2.h"


bool beginSave(std::string fileName, int headerChunk);

void endSave();

bool beginLoad(std::string fileName, int headerChunk);

void endLoad();

void saveChar(unsigned char val);

void saveInt(int val);

void saveFloat(float val);

void saveString(std::string val);

void saveWideString(std::wstring val);

void saveIvec3(ivec3 val);

void saveIvec2(ivec2 val);

unsigned char loadChar();

unsigned char* loadBuffer(int size);

void saveBuffer(unsigned char* data, int size);

int loadInt();

float loadFloat();

std::string loadString();

std::wstring loadWideString();

ivec3 loadIvec3();

ivec2 loadIvec2();

void deleteFile(std::string fileName);

//void createDir(std::string dirName);

std::string getFileName(const char* fileName);

