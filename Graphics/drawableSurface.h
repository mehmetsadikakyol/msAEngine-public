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

 
#include "surface.h"
#include "camera.h"
#include "../Util/vec2.h"





class drawableSurface : public surface
{

public :
	
	float			mTop;
	float			mLeft;
	float			mWidth;
	float			mHeight;
	float			mDepth;
	
	bool			mDisableDepth;

	bool			mEnabled;
	bool			mVisible;
	
	int mTextureCount;

	float mAngle;
	
	vec2 mPos;
	vec2 mPivot;

	drawableSurface(float left, float top, float width, float height, float depth);
	
	virtual ~drawableSurface();

	virtual void createGPUdatas(bool wrap = false, bool pointsampling = false);
	
	virtual void render(camera* cam, texture* extTexture = NULL, texture* extTexture2 = NULL, texture* extTexture3 = NULL, texture* extTexture4 = NULL);

	void applySurfaceTransform(bool applyDepth = false);

	virtual void resize(float left, float top, float width, float height);

	vec2 mCurrentDynamicPoints[4]; //rightup, leftup, leftdown, rightdown

};
