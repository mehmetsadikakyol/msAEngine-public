#include "baseComponent.h"
#include "../Util/glUtil.h"
#include "../Util/fileManager.h"


#include "../Graphics/renderer.h"

float getAbsoluteWidth(float height, float aspect)
{
	int mHeight = renderer::getInstance()->mHeight;
	int mWidth = renderer::getInstance()->mWidth;

	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	return width;
}

float getAbsoluteHeight(float width, float aspect)
{
	int mHeight = renderer::getInstance()->mHeight;
	int mWidth = renderer::getInstance()->mWidth;

	float height = ((width * (float)mWidth) * aspect) / (float)mHeight;

	return height;
}

baseComponent::baseComponent(float left, float top, float width, float height, float depth)
{
	mVerticalTextOffset = 0.0f;
	depth *= 0.01f;

	mBlendType = 0;

	mLeft = left;
	mTop = top;
	mWidth = width;
	mHeight = height;
	mDepth = depth;
	mEnabled = true;
	mVisible = true;
		
	mDown = false;
	mPressed = false;
	mUp = false;
	mDownOverrided = false;
		
	mDisableDepth = false;
	mEnabledOnPause = false;
	mStateChanged = false;
		
	mTouchDown = NULL;
	mClick = NULL;
	mTouchMove = NULL;
	mTouchUp = NULL;
	mTouchOn = NULL;
	mFont = NULL;

		
	mDisabledTextureName = "";

	mPid = -1;

	mTextColor[0] = mTextColor[1] = mTextColor[2] = mTextColor[3] = 1.0;


	mVertices = new GLfloat[30];
	mVertices[0] = left + mWidth;
	mVertices[1] = top;
	mVertices[2] = depth;
	mVertices[3] = 1.0;
	mVertices[4] = 0.0;
		
	mVertices[5] = left ;
	mVertices[6] = top;
	mVertices[7] = depth;
	mVertices[8] = 0.0;
	mVertices[9] = 0.0;
		
	mVertices[10] = left;
	mVertices[11] = top+ mHeight;
	mVertices[12] = depth;
	mVertices[13] = 0.0;
	mVertices[14] = 1.0;
		
	mVertices[15] = left ;
	mVertices[16] = top+ mHeight;
	mVertices[17] = depth;
	mVertices[18] = 0.0;
	mVertices[19] = 1.0;
		
	mVertices[20] = left + mWidth;
	mVertices[21] = top+ mHeight;
	mVertices[22] = depth;
	mVertices[23] = 1.0;
	mVertices[24] = 1.0;
		
	mVertices[25] = left + mWidth;
	mVertices[26] = top;
	mVertices[27] = depth;
	mVertices[28] = 1.0;
	mVertices[29] = 0.0;
}

baseComponent::~baseComponent()
{

}

baseComponent::baseComponent()
{
	mBlendType = 0;
	mVerticalTextOffset = 0.0f;
	mEnabled = true;
	mVisible = true;

	mDown = false;
	mPressed = false;
	mUp = false;
	mDownOverrided = false;

	mDisableDepth = false;
	mEnabledOnPause = false;

	mTouchDown = NULL;
	mClick = NULL;
	mTouchMove = NULL;
	mTouchUp = NULL;
	mTouchOn = NULL;
	mFont = NULL;

	mDisabledTextureName = "";
	mStateChanged = false;

	mPid = -1;

	mTextColor[0] = mTextColor[1] = mTextColor[2] = mTextColor[3] = 1.0;
}

void baseComponent::setTextColor(float red, float green, float blue, float alpha)
{
	mTextColor[0] = red;
	mTextColor[1] = green;
	mTextColor[2] = blue;
	mTextColor[3] = alpha;

	mDownTextColor[0] = red;
	mDownTextColor[1] = green;
	mDownTextColor[2] = blue;
	mDownTextColor[3] = alpha;

}

void baseComponent::setDownTextColor(float red, float green, float blue, float alpha)
{
	mDownTextColor[0] = red;
	mDownTextColor[1] = green;
	mDownTextColor[2] = blue;
	mDownTextColor[3] = alpha;
}

void baseComponent::setDisabledTextColor(float red, float green, float blue, float alpha)
{
	mDisabledTextColor[0] = red;
	mDisabledTextColor[1] = green;
	mDisabledTextColor[2] = blue;
	mDisabledTextColor[3] = alpha;
}



void baseComponent::resize(float left, float top, float width, float height, float depth)
{
	if (depth > 0.0f)
		mDepth = depth;

	mLeft = left;
	mTop = top;
	mWidth = width;
	mHeight = height;
		
	mVertices[0] = left + mWidth;
	mVertices[1] = top;
	mVertices[2] = mDepth;
	mVertices[3] = 1.0;
	mVertices[4] = 0.0;
		
	mVertices[5] = left ;
	mVertices[6] = top;
	mVertices[7] = mDepth;
	mVertices[8] = 0.0;
	mVertices[9] = 0.0;
		
	mVertices[10] = left;
	mVertices[11] = top+ mHeight;
	mVertices[12] = mDepth;
	mVertices[13] = 0.0;
	mVertices[14] = 1.0;
		
	mVertices[15] = left ;
	mVertices[16] = top+ mHeight;
	mVertices[17] = mDepth;
	mVertices[18] = 0.0;
	mVertices[19] = 1.0;
		
	mVertices[20] = left + mWidth;
	mVertices[21] = top+ mHeight;
	mVertices[22] = mDepth;
	mVertices[23] = 1.0;
	mVertices[24] = 1.0;
	
	mVertices[25] = left + mWidth;
	mVertices[26] = top;
	mVertices[27] = mDepth;
	mVertices[28] = 1.0;
	mVertices[29] = 0.0;
			
		
}


std::string baseComponent::getDisabledTextureName() 
{
	return mDisabledTextureName;
}

void baseComponent::setDisabledTextureName(std::string disabledTextureName) 
{
	mDisabledTextureName = disabledTextureName;
}



GLuint baseComponent::getDisabledTextureID() 
{
	return mDisabledTextureID;
}

void baseComponent::setDisabledTextureID(GLuint disabledTextureID) 
{
	mDisabledTextureID = disabledTextureID;
}
	
void baseComponent::createGPUdatas(bool wrap, bool pointsampling )
{
	surface::createGPUdatas(wrap);
	
	if(mDisabledTextureName.compare("") != 0)
	{
		mDisabledTextureID = fileManager::loadTexture(getDisabledTextureName().c_str())->getTextureID();
	}
	
}

void baseComponent::render( camera* cam, texture* extTexture)
{
		
}
	

