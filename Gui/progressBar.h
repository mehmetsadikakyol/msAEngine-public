#pragma once


#include "baseComponent.h"
#include "image.h"
#include "../Graphics/camera.h"


class progressBar : public baseComponent
{

public:	

	progressBar(float left, float top, float width, float height, float depth);
	
	virtual void createGPUdatas(bool wrap = false, bool pointsampling = false);
	
	virtual void render(camera* cam, texture* extTexture = NULL);
	
	void setMax(float val);

	void setValue(float val);

	void setFillColor(float r, float g, float b, float a);

	virtual void resize(float left, float top, float width, float height);

	image* mLineImages[4];
	image* mFillImage;

	float mMax;
	float mVal;
};
