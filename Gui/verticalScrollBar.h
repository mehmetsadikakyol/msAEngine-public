#pragma once


#include "baseComponent.h"
#include "image.h"
#include "button.h"
#include "../Graphics/camera.h"


class verticalScrollBar : public baseComponent
{

public:	

	verticalScrollBar(float width, baseComponent *parent);
	
	virtual void createGPUdatas(bool wrap = false, bool pointsampling = false);
	
	virtual void render(camera* cam, texture* extTexture = NULL);
	
	float mCurrentValue;
	

	image* mScrollImage;
	image* mPositionImage;
	button* mUpButton;
	button* mDownButton;

	float mPositionImageOffset;
	float mMinTop;
	float mMaxTop;
};
