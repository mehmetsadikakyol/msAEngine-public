#include "averageCalculater.h"


averageCalculater::averageCalculater()
{
	mAverageValue = 0.0f;
	mValueLimit = 1;
}

void averageCalculater::setValueLimit(int limit)
{
	mValueLimit = limit;
	mValues.clear();
	mAverageValue = 0.0f;
}

void averageCalculater::addValue(float val)
{

	//mAverageValue = (mAverageValue * (float)mValues.size() + val) / (float)((float)mValues.size() + 1);

	mValues.push_back(val);

	if (mValues.size() > mValueLimit)
	{
		mValues.erase(mValues.begin(), mValues.begin() + 1);
	}

	mAverageValue = 0.0f;
	for(int i = 0;i < mValues.size(); i++)
	{
		mAverageValue += mValues[i];
	}
		
	mAverageValue /= (float)mValues.size();
}

float averageCalculater::getAverageValue()
{
	return mAverageValue;
}





averageCalculaterVec3::averageCalculaterVec3()
{
	mAverageValue.set(0.0f,0.0f,0.0f);
	mValueLimit = 1;
}

void averageCalculaterVec3::setValueLimit(int limit)
{
	mValueLimit = limit;
	mValues.clear();
	mAverageValue.set(0.0f,0.0f,0.0f);
}

void averageCalculaterVec3::addValue(vec3 val)
{

	mValues.push_back(val);

	if (mValues.size() > mValueLimit)
	{
		mValues.erase(mValues.begin(), mValues.begin() + 1);
	}

	mAverageValue.set(0.0f,0.0f,0.0f);
	for(int i = 0;i < mValues.size(); i++)
	{
		mAverageValue = mAverageValue + mValues[i];
	}
		
	mAverageValue = mAverageValue / (float)mValues.size();
}

vec3 averageCalculaterVec3::getAverageValue()
{
	return mAverageValue;
}
