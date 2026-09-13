#pragma once
 

#include <math.h>

#include <vector>

class ivec3{

public:
	ivec3();

	ivec3(int a, int b, int c);

	void set(int a, int b, int c);

	int x, y, z;

	static size_t getSerializedSize();

	void serialize(unsigned char *data, size_t* cursor);

	void deserialize(unsigned char *data, size_t* cursor);
};


class vec3{

public:
	vec3();
	
	vec3(const vec3 & src) { x = src.x; y = src.y; z = src.z;}
		
	vec3(float a, float b, float c);
	
	void set(float a, float b, float c);

	void reverse();
	
	float x, y, z;
	
	/** Binary vector add. */
	const vec3 operator + (const vec3& rhs) const;
	
	/** Binary vector subtract. */
	const vec3 operator - (const vec3& rhs) const;
	
	/** Dot product. */
	float operator * (const vec3& rhs) const;
	
	/** Cross product. */
	const vec3 operator ^ (const vec3& rhs) const;
	
	/** Multiply by scalar. */
	const vec3 operator * (float rhs) const;
	
	/** Divide by scalar. */
	const vec3 operator / (float rhs) const;
	
	/** Length of the vector = sqrt( vec . vec ) */
	float length() const;


	/** Normalize the vector so that it has length unity.
	* Returns the previous length of the vector.
	*/
	float normalize();

	static size_t getSerializedSize();

	void serialize(unsigned char *data, size_t* cursor);

	void deserialize(unsigned char *data, size_t* cursor);
};
