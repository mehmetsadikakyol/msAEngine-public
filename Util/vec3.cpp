#include "vec3.h"
#include <string>


ivec3::ivec3()
{
	x = y = z = 0;
}

ivec3::ivec3(int a, int b, int c)
{
	x = a;
	y = b;
	z = c;
}

void ivec3::set(int a, int b, int c)
{
	x = a;
	y = b;
	z = c;
}


vec3::vec3()
{
	x = 0.0f;
	y = 0.0f;
	z = 0.0f;
}

vec3::vec3(float a, float b, float c)
{
	x = a;
	y = b;
	z = c;
}

void vec3::set(float a, float b, float c)
{
	x = a;
	y = b;
	z = c;
}

void vec3::reverse()
{
	x = -x;
	y = -y;
	z = -z;
}

/** Binary vector add. */
const vec3 vec3::operator + (const vec3& rhs) const
{
	return vec3(x + rhs.x, y + rhs.y, z + rhs.z);
}

/** Binary vector subtract. */
const vec3 vec3::operator - (const vec3& rhs) const
{
	return vec3(x - rhs.x, y - rhs.y, z - rhs.z);
}

/** Dot product. */
float vec3::operator * (const vec3& rhs) const
{
	return x*rhs.x+ y*rhs.y+ z*rhs.z;
}

/** Cross product. */
const vec3 vec3::operator ^ (const vec3& rhs) const
{
	return vec3(
		y*rhs.z - z*rhs.y,
		z*rhs.x - x*rhs.z ,
		x*rhs.y - y*rhs.x);
}

/** Multiply by scalar. */
const vec3 vec3::operator * (float rhs) const
{
	return vec3(x*rhs, y*rhs, z*rhs);
}


/** Divide by scalar. */
const vec3 vec3::operator / (float rhs) const
{
	return vec3(x/rhs, y/rhs, z/rhs);
}



/** Length of the vector = sqrt( vec . vec ) */
float vec3::length() const
{
	return sqrtf( x*x + y*y + z*z );
}


/** Normalize the vector so that it has length unity.
* Returns the previous length of the vector.
*/
float vec3::normalize()
{
	float norm = vec3::length();
	if (norm>0.0)
	{
		float inv = 1.0f/norm;
		x *= inv;
		y *= inv;
		z *= inv;
	}                
	return( norm );
}

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
size_t vec3::getSerializedSize()
{
	return (sizeof(float) * 3);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void vec3::serialize(unsigned char *data, size_t* cursor)
{
	memcpy(&data[(*cursor)], &x, sizeof(float));
	(*cursor) += sizeof(float);
	memcpy(&data[(*cursor)], &y, sizeof(float));
	(*cursor) += sizeof(float);
	memcpy(&data[(*cursor)], &z, sizeof(float));
	(*cursor) += sizeof(float);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void vec3::deserialize(unsigned char *data, size_t* cursor)
{
	memcpy(&x, &data[(*cursor)], sizeof(float));
	(*cursor) += sizeof(float);
	memcpy(&y, &data[(*cursor)], sizeof(float));
	(*cursor) += sizeof(float);
	memcpy(&z, &data[(*cursor)], sizeof(float));
	(*cursor) += sizeof(float);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
size_t ivec3::getSerializedSize()
{
	return (sizeof(int) * 3);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void ivec3::serialize(unsigned char *data, size_t* cursor)
{
	memcpy(&data[(*cursor)], &x, sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&data[(*cursor)], &y, sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&data[(*cursor)], &z, sizeof(int));
	(*cursor) += sizeof(int);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void ivec3::deserialize(unsigned char *data, size_t* cursor)
{
	memcpy(&x, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&y, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
	memcpy(&z, &data[(*cursor)], sizeof(int));
	(*cursor) += sizeof(int);
}