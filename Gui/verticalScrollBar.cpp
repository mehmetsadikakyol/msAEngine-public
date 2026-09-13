
#include "verticalScrollBar.h"
#include "guiManager.h"
#include "../Util/glUtil.h"
#include "../Util/mathUtil.h"
#include "../Graphics/shaderDB.h"
#include "../Graphics/renderer.h"

	

        
verticalScrollBar::verticalScrollBar(float width, baseComponent *parent)
	:baseComponent(parent->mLeft + parent->mWidth - width, parent->mTop, width, parent->mHeight, parent->mDepth * 100.0f - 0.02)
{		
	mComponentType = VerticalScrollBar;

	mCurrentValue = 0.0f;

	
	mScrollImage = new image(parent->mLeft + parent->mWidth - width, parent->mTop, width, parent->mHeight, parent->mDepth * 100.0f - 0.02);
	mScrollImage->setTextureName(0, "assets/gui/images/scrollbar.png");
	mScrollImage->mColored = true;
	mScrollImage->mColor[0] = 1.0f;
	mScrollImage->mColor[1] = 1.0f;
	mScrollImage->mColor[2] = 1.0f;
	mScrollImage->mColor[3] = 1.0f;
	mScrollImage->mVisible = false;	
	guiManager::getInstance()->addComponent(mScrollImage);

	float butHei = width * renderer::getInstance()->mRatio;
	mPositionImageOffset = 0.015;

	mMinTop = parent->mTop + mPositionImageOffset;
	mMaxTop = parent->mTop + parent->mHeight - butHei  - mPositionImageOffset;

	mPositionImage = new image(parent->mLeft + parent->mWidth - width, mMinTop, width, butHei, parent->mDepth * 100.0f - 0.04);
	mPositionImage->setTextureName(0, "assets/gui/images/scrollposition.png");
	mPositionImage->mColored = true;
	mPositionImage->mColor[0] = 1.0f;
	mPositionImage->mColor[1] = 1.0f;
	mPositionImage->mColor[2] = 1.0f;
	mPositionImage->mColor[3] = 1.0f;
	mPositionImage->mVisible = false;
	guiManager::getInstance()->addComponent(mPositionImage);


	
/*	mUpButton = new button(parent->mLeft + parent->mWidth - width, parent->mTop, width, butHei, parent->mDepth * 100.0f - 0.04, "");
	mUpButton->setTextureName(0, "assets/gui/images/scrollup.png");
	mUpButton->mColored = true;
	mUpButton->mColor[0] = 1.0f;
	mUpButton->mColor[1] = 1.0f;
	mUpButton->mColor[2] = 1.0f;
	mUpButton->mColor[3] = 1.0f;
	mUpButton->mVisible = false;
	guiManager::getInstance()->addComponent(mUpButton);

	mDownButton = new button(parent->mLeft + parent->mWidth - width, parent->mTop + parent->mHeight  - butHei, width, butHei, parent->mDepth * 100.0f - 0.04, "");
	mDownButton->setTextureName(0, "assets/gui/images/scrolldown.png");
	mDownButton->mColored = true;
	mDownButton->mColor[0] = 1.0f;
	mDownButton->mColor[1] = 1.0f;
	mDownButton->mColor[2] = 1.0f;
	mDownButton->mColor[3] = 1.0f;
	mDownButton->mVisible = false;
	guiManager::getInstance()->addComponent(mDownButton);*/
}
	


void verticalScrollBar::createGPUdatas(bool wrap, bool pointsampling)
{

}
	
void verticalScrollBar::render(camera* cam, texture* extTexture)
{

	mScrollImage->render(cam);

	mPositionImage->mTop = mMinTop + (mMaxTop - mMinTop) * mCurrentValue;
	mPositionImage->resize(mPositionImage->mLeft , mPositionImage->mTop, mPositionImage->mWidth, mPositionImage->mHeight);
	mPositionImage->render(cam);


}

