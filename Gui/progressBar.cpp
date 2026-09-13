
#include "progressBar.h"
#include "guiManager.h"
#include "../Util/glUtil.h"
#include "../Util/mathUtil.h"
#include "../Graphics/shaderDB.h"
#include "../Graphics/renderer.h"

	

        
progressBar::progressBar(float left, float top, float width, float height, float depth)
:baseComponent(left, top, width, height, depth)
{		
	mComponentType = ProgressBar;

	float pixelHeight = 1.0f / 240.0f;
	float pixelWidth = (pixelHeight * renderer::getInstance()->mHeight) / renderer::getInstance()->mWidth; // TODO check width is settled
	mVal = 50;
	mMax = 100;

	mLineImages[0] = new image(left, top, width, pixelHeight, depth);
	mLineImages[1] = new image(left, top, pixelWidth, height, depth);
	mLineImages[2] = new image(left, top + height - pixelHeight, width, pixelHeight, depth);
	mLineImages[3] = new image(left + width - pixelWidth, top, pixelWidth, height, depth);



	for (int i = 0; i < 4; i++)
	{
		mLineImages[i]->setTextureName(0, "assets/textures/white.jpg");
		mLineImages[i]->mColored = true;
		mLineImages[i]->mColor[0] = 1.0f;
		mLineImages[i]->mColor[1] = 1.0f;
		mLineImages[i]->mColor[2] = 1.0f;
		mLineImages[i]->mColor[3] = 1.0f;
		mLineImages[i]->mVisible = false;
		guiManager::getInstance()->addComponent(mLineImages[i]);
	}

	mFillImage = new image(left + pixelWidth * 0.5, top + pixelHeight * 0.5, (width * (mVal / mMax)) - pixelWidth , height - pixelHeight, depth + 0.0001);
	mFillImage->setTextureName(0, "assets/textures/transparent.png");
	mFillImage->mColored = true;
	mFillImage->mColor[0] = 0.0f;
	mFillImage->mColor[1] = 0.5f;
	mFillImage->mColor[2] = 1.0f;
	mFillImage->mColor[3] = 1.0f;
	mFillImage->mVisible = false;
	guiManager::getInstance()->addComponent(mFillImage);
}
	

void progressBar::setFillColor(float r, float g, float b, float a)
{
	mFillImage->mColor[0] = r;
	mFillImage->mColor[1] = g;
	mFillImage->mColor[2] = b;
	mFillImage->mColor[3] = a;
}

void progressBar::setMax(float val)
{
	mMax = val;
}

void progressBar::setValue(float val)
{
	if (val > mMax)
		return;

	if (mathUtil::abs(mVal - val) > 0.01)
	{
		mVal = val;

		float pixelHeight = 1.0f / 240.0f;
		float pixelWidth = (pixelHeight * renderer::getInstance()->mHeight) / renderer::getInstance()->mWidth; // TODO check width is settled

		float w = (mWidth * (mVal / mMax)) - pixelWidth;

		if (w < 0.0)
			w = 0.0;

		mFillImage->resize(mLeft + pixelWidth * 0.5, mTop + pixelHeight * 0.5, w , mHeight - pixelHeight);
	}
}

void progressBar::createGPUdatas(bool wrap, bool pointsampling)
{

}
	
void progressBar::render(camera* cam, texture* extTexture)
{
	for (int i = 0; i < 4; i++)
	{
		mLineImages[i]->render(cam);
	}
	mFillImage->render(cam);

}

void progressBar::resize(float left, float top, float width, float height)
{
	mLeft = left;
	mTop = top;
	mWidth = width;
	mHeight = height;


	float pixelHeight = 1.0f / 240.0f;
	float pixelWidth = (pixelHeight * renderer::getInstance()->mHeight) / renderer::getInstance()->mWidth; // TODO check width is settled
	mLineImages[0]->resize(left, top, width, pixelHeight);
	mLineImages[1]->resize(left, top, pixelWidth, height);
	mLineImages[2]->resize(left, top + height - pixelHeight, width, pixelHeight);
	mLineImages[3]->resize(left + width - pixelWidth, top, pixelWidth, height);

}
