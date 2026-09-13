#include "vec2.h"
#include <string>

vec2::vec2()
{
	x = 0.0f;
	y = 0.0f;
}

vec2::vec2(float a, float b)
{
	x = a;
	y = b;
}

void vec2::set(float a, float b)
{
	x = a;
	y = b;
}


ivec2::ivec2()
{
	x = 0;
	y = 0;
}

ivec2::ivec2(int a, int b)
{
	x = a;
	y = b;
}

void ivec2::set(int a, int b)
{
	x = a;
	y = b;
}

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
size_t ivec2::getSerializedSize()
{
	return (sizeof(int) * 2);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void ivec2::serialize(unsigned char *data, size_t* cursor)
{
	memcpy(&data[(*cursor)], &x, sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&data[(*cursor)], &y, sizeof(int));
	(*cursor) += sizeof(int);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void ivec2::deserialize(unsigned char *data, size_t* cursor)
{
	memcpy(&x, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&y, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);

}