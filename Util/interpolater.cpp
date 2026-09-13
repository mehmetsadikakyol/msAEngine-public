#include "interpolater.h"


interpolater::interpolater()
{

}

void interpolater::addPoint(float key, float val)
{
	mValues.push_back(std::pair<float, float>(key, val));
}

float interpolater::getValue(float key)
{
	if (mValues.size() < 2)
	{
		return 0.0f;
	}

	if (key <= mValues[0].first)
	{
		return mValues[0].second;
	}
	
	if (key >= mValues[mValues.size() - 1].first)
	{
		return mValues[mValues.size() - 1].second;
	}
	
	for (int i = 0; i < mValues.size() - 1; i++)
	{
		if (key >= mValues[i].first && key <= mValues[i + 1].first)
		{
			float factor = ((mValues[i + 1].first - key) / (mValues[i + 1].first - mValues[i].first));
			float val = mValues[i + 1].second - (mValues[i + 1].second - mValues[i].second) * factor;
			return val;
		}
		
	}
	

	return 0.0f;

}

interpolaterVec2::interpolaterVec2()
{

}


void interpolaterVec2::addPoint(float key, vec2 val)
{
	mValues.push_back(std::pair<float, vec2>(key, val));
}

vec2 interpolaterVec2::getValue(float key)
{
	if (mValues.size() < 2)
	{
		return vec2(0.0f,0.0f);
	}

	if (key <= mValues[0].first)
	{
		return mValues[0].second;
	}

	if (key >= mValues[mValues.size() - 1].first)
	{
		return mValues[mValues.size() - 1].second;
	}

	for (int i = 0; i < mValues.size() - 1; i++)
	{
		if (key >= mValues[i].first && key <= mValues[i + 1].first)
		{
			float factor = ((mValues[i + 1].first - key) / (mValues[i + 1].first - mValues[i].first));
			vec2 val;			
			val.x = mValues[i + 1].second.x - (mValues[i + 1].second.x - mValues[i].second.x) * factor;
			val.y = mValues[i + 1].second.y - (mValues[i + 1].second.y - mValues[i].second.y) * factor;
			return val;
		}

	}


	return vec2(0.0f,0.0f);

}
