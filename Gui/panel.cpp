
#include "panel.h"
#include "guiManager.h"
#include "../Util/glUtil.h"
#include "../Util/mathUtil.h"
#include "../Graphics/shaderDB.h"
#include "../Graphics/renderer.h"

	

        
panel::panel(float left, float top, float width, float height, float depth, bool enableonpause)
:baseComponent(left, top, width, height, depth)
{		
	mComponentType = Panel;

	float pixelHeight = 1.0f / 360.0f;
	float pixelWidth = (pixelHeight * renderer::getInstance()->mHeight) / renderer::getInstance()->mWidth; // TODO check width is settled
	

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
		mLineImages[i]->mEnabledOnPause = enableonpause;
		guiManager::getInstance()->addComponent(mLineImages[i]);
	}

	mFillImage = new image(left + pixelWidth * 0.5, top + pixelHeight * 0.5, width  - pixelWidth , height - pixelHeight, depth + 0.0001);
	mFillImage->setTextureName(0, "assets/textures/white.jpg");
	mFillImage->mColored = true;
	mFillImage->mColor[0] = 0.1f;
	mFillImage->mColor[1] = 0.1f;
	mFillImage->mColor[2] = 0.1f;
	mFillImage->mColor[3] = 0.8f;
	mFillImage->mVisible = false;
	mFillImage->mEnabledOnPause = enableonpause;
	guiManager::getInstance()->addComponent(mFillImage);
}
	

void panel::setFillColor(float r, float g, float b, float a)
{
	mFillImage->mColor[0] = r;
	mFillImage->mColor[1] = g;
	mFillImage->mColor[2] = b;
	mFillImage->mColor[3] = a;
}



void panel::createGPUdatas(bool wrap, bool pointsampling)
{

}
	
void panel::render(camera* cam, texture* extTexture)
{
	for (int i = 0; i < 4; i++)
	{
		mLineImages[i]->render(cam);
	}
	mFillImage->render(cam);

}

void panel::resize(float left, float top, float width, float height)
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
