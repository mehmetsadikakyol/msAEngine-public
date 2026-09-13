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


class billboard : public surface
{
	

public :


	
	billboard(float width, float height);
	
	virtual ~billboard();

	virtual void createGPUdatas(bool wrap = false);
	
	virtual void update(float dt);

	virtual void render(camera* cam, texture* extTexture = NULL);	

	void setScale(float sx, float sy);

	void setPos(vec3 pos);

	void setAngle(float angle);

	void addTexture(std::string fname);

	void setActiveTextureIndex(int index);

	void setBlendType(BlendType bt);

	void setLife(float l);

	void setFragmentShaderSource(const char *source);

	void setColor(vec3 col);

	texture* getTextureFromList(int index);
	

	bool			mDisableDepthWrite;
	bool			mVisible;
	
	float			mWidth;
	float			mHeight;


	
	int mActiveTextureIndex;

	std::vector<std::string> mTextureNameList;


	GLint uPos;
	GLint uRot;
	GLint uLife;
	GLint uScale;
	GLint uColor;
	GLint uIVRMatrix;

	std::vector<texture*> mTextureList;


protected:
	vec3 mPos;
	vec3 mColor;

	float mAngle;

	float mScaleX;
	float mScaleY;

	float mLife;

	BlendType mBlendType;

	std::string mFragmentEffect;

};
