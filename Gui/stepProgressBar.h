#pragma once


#include "baseComponent.h"
#include "image.h"
#include "../Graphics/camera.h"


class stepProgressBar : public baseComponent
{

public:	

	stepProgressBar(float left, float top, float width, float height, float depth);
	
	virtual void createGPUdatas(bool wrap = false, bool pointsampling = false);
	
	virtual void render(camera* cam, texture* extTexture = NULL);
	
	void setMax(float val);

	void setValue(float val);

	void setBonusValue(float val);


	void setFillColor(int index,float r, float g, float b, float a);

	image* mImage;
	image* mUpperImage;

	int mMax;
	int mVal;
	int mBonusVal;
};
