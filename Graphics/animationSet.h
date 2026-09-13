#pragma once

#include <vector>
#include <string>
#include "../Util/matrix.h"

class animationSet
{
private:

	int mNumberOfFrames;
	int mNumberOfTransforms;
	float* mTransforms;
	float* mActiveTransforms;
	
	
	

public:
	
	float* mPositions;
	float* mQuats;

	bool mLoopAnimation;

	bool mSkinned;
	std::string mName;
	
	animationSet();
	
	int getNumberOfFrames();
	
	void setNumberOfFrames(int numberOfFrames);
	
	int getNumberOfTransforms();
	
	void setNumberOfTransforms(int numberOfTransforms);
	
	float* getTransforms() ;

	void setTransforms(float* transforms);
	
	void computeActiveTransforms(float frameNum);
	
	void computeActiveTransforms(animationSet* nextAnim, float ratio);
	
	float* getActiveTransforms();
	
	void calculateQuats();

};
