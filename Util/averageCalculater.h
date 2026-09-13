#pragma once

#include <vector>
#include "vec3.h"


class averageCalculater{

public:
	averageCalculater();

	void setValueLimit(int limit);

	void addValue(float val);

	float getAverageValue();

protected:

	std::vector<float> mValues;

	float mAverageValue;

	int mValueLimit;

};


class averageCalculaterVec3{

public:
	averageCalculaterVec3();

	void setValueLimit(int limit);

	void addValue(vec3 val);

	vec3 getAverageValue();

protected:

	std::vector<vec3> mValues;

	vec3 mAverageValue;

	int mValueLimit;

};