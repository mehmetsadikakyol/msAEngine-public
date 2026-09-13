#pragma once

#include "vec2.h"
#include "ext/MapSearchNode.h"


class AStarHelper
{
	
public:

	static std::vector<ivec2> calculateRoad(ivec2 start, ivec2 end, GetMapMethod mapMethod, int mapLen, bool *success);
};
 