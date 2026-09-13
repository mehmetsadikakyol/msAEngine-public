#pragma once

#include <math.h>
#include <vector>
class ivec2{

public:
	ivec2();

	ivec2(int a, int b);

	void set(int a, int b);

	static size_t getSerializedSize();

	void serialize(unsigned char *data, size_t* cursor);

	void deserialize(unsigned char *data, size_t* cursor);

	int x, y;
};


class vec2{

public:
	vec2();
	
	vec2(float a, float b);

	void set(float a, float b);

	float x, y;
};
