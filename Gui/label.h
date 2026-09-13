#pragma once


#include "baseComponent.h"
#include "../Graphics/camera.h"


class label : public baseComponent
{

public:	

	label(float left, float top, std::string text);

	label(float left, float top, std::vector<std::string> texts); 

	
	virtual void createGPUdatas(bool wrap = false, bool pointsampling = false);
	
	virtual void render(camera* cam, texture* extTexture = NULL);

	void calculateBounds();


	std::string mText;

	std::vector<std::string> mMultipleText;
	std::vector<float> mLineOffsets;

};
