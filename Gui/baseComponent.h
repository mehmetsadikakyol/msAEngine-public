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
#include "../Graphics/font.h"


float getAbsoluteWidth(float height, float aspect);

float getAbsoluteHeight(float width, float aspect);



typedef void (*virtualMethod)(float, float,float, float) ;



class baseComponent : public surface
{
private:

	

public :

 enum {
			NoTypeComponent		= 0, 
			Form				= 1,
			Button				= 2,
			Image				= 3,
			Label				= 4,
			TapButton			= 5,
			ProgressBar			= 6,
			Panel				= 7,
			StepProgressBar		= 8,
			VerticalScrollBar	= 9,
		};
		
	int mComponentType;
	
	float			mTop;
	float			mLeft;
	float			mWidth;
	float			mHeight;
	float			mDepth;

	float mVerticalTextOffset;
	
	bool			mDisableDepth;

	bool			mEnabled;
	bool			mVisible;
	bool			mPressed;
	bool			mUp;
	bool			mDown;

	bool mStateChanged;

	virtualMethod			mTouchDown;
	virtualMethod			mTouchUp;
	virtualMethod			mClick;
	virtualMethod			mTouchMove;
	virtualMethod			mTouchOn;
	
	font* mFont;

	int mPid;
	
	std::string mDisabledTextureName;
	
	baseComponent();
	
	baseComponent(float left, float top, float width, float height, float depth);
	
	virtual ~baseComponent(); 
	
	virtual void resize(float left, float top, float width, float height, float depth = -1.0f);
	
	std::string getDisabledTextureName();

	void setDisabledTextureName(std::string disabledTextureName); 


	virtual void createGPUdatas(bool wrap = false, bool pointsampling = false);
	
	virtual void render(camera* cam, texture* extTexture = NULL);
	
	void setTextColor(float red, float green, float blue, float alpha);

	void setDownTextColor(float red, float green, float blue, float alpha);

	void setDisabledTextColor(float red, float green, float blue, float alpha);


	GLuint mDisabledTextureID;
	
	GLuint getDisabledTextureID(); 

	void setDisabledTextureID(GLuint disabledTextureID);
	
	
	float mTextColor[4];
	
	float mDownTextColor[4];

	float mDisabledTextColor[4];

	bool mDownOverrided;

	bool mEnabledOnPause;
	

};
