#pragma once

#include "../Util/definitions.h"

#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif

 
#include "../Graphics/surface.h"
#include "../Graphics/camera.h"



class particle
{
	

public :
	
	particle();
	
	virtual ~particle();

	virtual void update(float dt, bool speedReducementEnabled);

	void setPos(vec3 pos);
	vec3 getPos();
	void setSpeed(vec3 speed);

	void setScale(float scale);
	float getScale();
	void setScaleSpeed(float scalespeed);

	void setAngle(float angle);
	float getAngle();
	void setAngleSpeed(float anglespeed);

	void setLifeTime(float time);
	float getLifeTime();
	float getRemaningTime();


protected:

	vec3 mPos;
	vec3 mSpeed;
	float mScale;
	float mScaleSpeed;
	float mAngle;
	float mAngleSpeed;

	float mLifeTime;
	float mRemainingTime;
	

};
