



#include "animationSet.h"
#include "../Util/glUtil.h"

animationSet::animationSet()
{
	mNumberOfTransforms = 0;
	mNumberOfFrames = 0;
	mTransforms = NULL;
	mActiveTransforms = NULL;
	mLoopAnimation = false;
}

int animationSet::getNumberOfFrames() 
{
	return mNumberOfFrames;
}

void animationSet::setNumberOfFrames(int numberOfFrames)
 {
	mNumberOfFrames = numberOfFrames;
}

int animationSet::getNumberOfTransforms() 
{
	return mNumberOfTransforms;
}

void animationSet::setNumberOfTransforms(int numberOfTransforms) 
{
		
	if (mNumberOfTransforms != numberOfTransforms)
	{
		mActiveTransforms = new float[numberOfTransforms * 16];
		matrix idMat;
		idMat.makeIdentity();
		for (int b = 0; b < numberOfTransforms; b++)
		{
			for (int l = 0; l < 16; l++)
			{
				mActiveTransforms[b * 16 + l] = idMat.m[l];
			}
		}
		
		mQuats =  new float[numberOfTransforms * 9];
		mPositions =  new float[numberOfTransforms * 3];
	}
		
	mNumberOfTransforms = numberOfTransforms;
}

float* animationSet::getTransforms()
{
	return mTransforms;
}

void animationSet::setTransforms(float* transforms)
{
	mTransforms = transforms;
}

void animationSet::computeActiveTransforms(float frameNum)
{

	if(frameNum < 0.0)
	{
		//LOGE("BAD ANIM TIME : %f", frameNum);
		frameNum = 0.0;
	}
		
	int first = (int)frameNum;
	float t = (frameNum - (float) first);
	first =  first % mNumberOfFrames;
	int second = (first + 1) % mNumberOfFrames;

		
		
	for (int b = 0; b < mNumberOfTransforms; b++)
	{
		for (int l = 0; l < 16; l++)
		{
			int index = (first * getNumberOfTransforms() + b) * 16 + l;
			int index2 = (second * getNumberOfTransforms() + b) * 16 + l;
				
			 
			mActiveTransforms[b * 16 + l] = (1.0f - t) * mTransforms[index] + (t) * mTransforms[index2];							
		}			
	}
}

void animationSet::computeActiveTransforms(animationSet* nextAnim, float ratio)
{

	float t = ratio;
		
		
	for (int b = 0; b < mNumberOfTransforms; b++)
	{
		for (int l = 0; l < 16; l++)
		{
			int index = ((getNumberOfFrames() - 1) * getNumberOfTransforms() + b) * 16 + l;
			int index2 =  b * 16 + l;
				
			 
			mActiveTransforms[b * 16 + l] = (1.0f - t) * mTransforms[index] + (t) * nextAnim->mTransforms[index2];							
		}			
	}
}

float* animationSet::getActiveTransforms() 
{
	return mActiveTransforms;
}

inline float SIGN(float x) {return (x >= 0.0f) ? +1.0f : -1.0f;}
inline float NORM(float a, float b, float c, float d) {return sqrt(a * a + b * b + c * c + d * d);}
	
void animationSet::calculateQuats()
{
	for (int b = 0; b < mNumberOfTransforms; b++)
	{
		mPositions[b * 3 + 0] = mActiveTransforms[b * 16 + 12];
		mPositions[b * 3 + 1] = mActiveTransforms[b * 16 + 13];
		mPositions[b * 3 + 2] = mActiveTransforms[b * 16 + 14];
		
		mQuats[b * 9 + 0] = mActiveTransforms[b * 16 + 0];
		mQuats[b * 9 + 1] = mActiveTransforms[b * 16 + 1];
		mQuats[b * 9 + 2] = mActiveTransforms[b * 16 + 2];
		mQuats[b * 9 + 3] = mActiveTransforms[b * 16 + 4];
		mQuats[b * 9 + 4] = mActiveTransforms[b * 16 + 5];
		mQuats[b * 9 + 5] = mActiveTransforms[b * 16 + 6];
		mQuats[b * 9 + 6] = mActiveTransforms[b * 16 + 8];
		mQuats[b * 9 + 7] = mActiveTransforms[b * 16 + 9];
		mQuats[b * 9 + 8] = mActiveTransforms[b * 16 + 10];
		
	}

}
