#pragma once


#include "baseComponent.h"
#include "../Graphics/camera.h"


class image : public baseComponent
{

public:	

	image(float left, float top, float width, float height, float depth);
	
	virtual void createGPUdatas(bool wrap = false, bool pointsampling = false);
	
	virtual void render(camera* cam, texture* extTexture = NULL);
	

};
