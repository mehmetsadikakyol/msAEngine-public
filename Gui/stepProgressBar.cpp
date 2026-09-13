
#include "stepProgressBar.h"
#include "guiManager.h"
#include "../Util/glUtil.h"
#include "../Util/mathUtil.h"
#include "../Graphics/shaderDB.h"
#include "../Graphics/renderer.h"

	

        
stepProgressBar::stepProgressBar(float left, float top, float width, float height, float depth)
:baseComponent(left, top, width, height, depth)
{		
	mComponentType = StepProgressBar;

	mVal = 1;
	mMax = 10;
	mBonusVal = 0;

	mImage = new image(left, top, width, height, depth);
	mImage->setTextureName(0, "assets/gui/images/color.png");
	mImage->mColored = true;
	mImage->mColor[0] = 1.0f;
	mImage->mColor[1] = 1.0f;
	mImage->mColor[2] = 1.0f;
	mImage->mColor[3] = 1.0f;
	mImage->mVisible = false;
	guiManager::getInstance()->addComponent(mImage);
	
	mUpperImage = new image(left, top, width, height, depth - 0.02);
	mUpperImage->setTextureName(0, "assets/gui/images/colorframe.png");
	mUpperImage->mColored = true;
	mUpperImage->mColor[0] = 1.0f;
	mUpperImage->mColor[1] = 1.0f;
	mUpperImage->mColor[2] = 1.0f;
	mUpperImage->mColor[3] = 1.0f;
	mUpperImage->mVisible = false;
	guiManager::getInstance()->addComponent(mUpperImage);
}
	

void stepProgressBar::setFillColor(int index, float r, float g, float b, float a)
{

}

void stepProgressBar::setMax(float val)
{
	mMax = val;
}

void stepProgressBar::setValue(float val)
{
	mVal = val;
}

void stepProgressBar::setBonusValue(float val)
{
	mBonusVal = val;
}

void stepProgressBar::createGPUdatas(bool wrap, bool pointsampling)
{

}
	
void stepProgressBar::render(camera* cam, texture* extTexture)
{
	for (int i = 0; i < mMax + mBonusVal; i++)
	{
		
		if (i < mVal)
		{
			mImage->mColor[0] = 0.5f;
			mImage->mColor[1] = 0.8f;
			mImage->mColor[2] = 1.0f;
			mImage->mColor[3] = 1.0f;
		}
		else if (i < mVal + mBonusVal)
		{
			mImage->mColor[0] = 0.5f;
			mImage->mColor[1] = 1.0f;
			mImage->mColor[2] = 0.8f;
			mImage->mColor[3] = 1.0f;
		}
		else
		{
			mImage->mColor[0] = 0.8f;
			mImage->mColor[1] = 0.8f;
			mImage->mColor[2] = 0.8f;
			mImage->mColor[3] = 0.6f;
		}
		
		mImage->mLeft = mLeft + i * 1.1f * mWidth;
		mImage->resize(mImage->mLeft , mImage->mTop, mImage->mWidth, mImage->mHeight);
		mImage->render(cam);

		mUpperImage->mLeft = mLeft + i * 1.1f * mWidth;
		mUpperImage->resize(mUpperImage->mLeft , mUpperImage->mTop, mUpperImage->mWidth, mUpperImage->mHeight);
		mUpperImage->render(cam);
	}
	

}

