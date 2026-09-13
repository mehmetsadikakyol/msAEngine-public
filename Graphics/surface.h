#pragma once

#include "drawable.h"
#include "../Util/vec4.h"



class surface : public drawable
{

public:

	surface();
	
	virtual ~surface();
	
	virtual void createGPUdatas(bool wrap = false, bool pointsampling = false);
	
	bool mColored;
	
	float mColor[4];

	void updateUV(float u1, float v1,float u2, float v2);

	void setColor(vec4 c);

	void setDefaultUV(float u1, float v1,float u2, float v2);

	GLint uColor;

	vec4 mDefaultUv;

	bool mDefaultUvSettled;

};




	

	

	

