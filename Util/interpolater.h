#pragma once

#include <vector>
#include "vec2.h"

class interpolater{

public:
	interpolater();

	void addPoint(float key, float val);

	float getValue(float key);

protected:

	std::vector< std::pair<float, float> > mValues;

};


class interpolaterVec2{

public:
	interpolaterVec2();

	void addPoint(float key, vec2 val);

	vec2 getValue(float key);

protected:

	std::vector< std::pair<float, vec2> > mValues;

};
