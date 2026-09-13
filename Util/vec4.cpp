#include "vec4.h"


vec4::vec4()
{
	x = 0.0f;
	y = 0.0f;
	z = 0.0f;
	w = 0.0f;
}

vec4::vec4(float a, float b, float c, float d)
{
	x = a;
	y = b;
	z = c;
	w = d;
}

void vec4::set(float a, float b, float c, float d)
{
	x = a;
	y = b;
	z = c;
	w = d;
}
