#include "guiManager.h"
#include "../Util/glUtil.h"
#include "button.h"
#include "label.h"
#include "tapButton.h"
#include "progressBar.h"
#include "panel.h"



guiManager * gGuiManager = NULL;

guiManager::guiManager(renderer* rndr)
{
	mRenderer = rndr;
	mSurfaceCreated = false;

	gGuiManager = this;
	mPaused = false;
}



guiManager* guiManager::getInstance()
{
	return gGuiManager;
}

int guiManager::addComponent(baseComponent* component)
{
	if (mSurfaceCreated)
	{
		if (component->mComponentType == baseComponent::Button)
		{
			button* b = dynamic_cast<button*>(component);
			if(b != NULL)
			{
				b->createGPUdatas();
			}
		}
		else if (component->mComponentType == baseComponent::TapButton)
		{
			tapButton* b = dynamic_cast<tapButton*>(component);
			if(b != NULL)
			{
				b->createGPUdatas();
			}
		}
		else
		{
			component->createGPUdatas();
		}
	}
	mComponentList.push_back(component);
	
	return mComponentList.size() - 1;
}
	
void guiManager::removeComponent(baseComponent* component)
{
	component->mVisible = false;
	for (int i = 0; i < getNumberOfComponents();i ++)
	{
		if (mComponentList[i] == component)
		{
			mComponentList.erase(mComponentList.begin() + i, mComponentList.begin() + i + 1);
			break;
		}
	}
}


int guiManager::getNumberOfComponents()
{
	return mComponentList.size();

}

void guiManager::clearShaders()
{
	for (int i = 0; i < getNumberOfComponents();i ++)
	{
		mComponentList[i]->mProgram = 0;
	}
}

void guiManager::clear()
{
	mComponentList.clear();
}
	
baseComponent* guiManager::getComponent(int index)
{
	return mComponentList[index];
}
	
void guiManager::onSurfaceChanged(int w, int h)
{
	mWidth = w;
	mHeight = h;

}

void guiManager::onSurfaceCreated()
{
	for (int i = 0; i < getNumberOfComponents();i ++)
	{
		if (getComponent(i)->mComponentType == baseComponent::Button)
		{
			button* b = dynamic_cast<button*>(getComponent(i));
			if(b != NULL)
			{
				b->createGPUdatas();
			}
		}
		else if (getComponent(i)->mComponentType == baseComponent::TapButton)
		{
			tapButton* b = dynamic_cast<tapButton*>(getComponent(i));
			if(b != NULL)
			{
				b->createGPUdatas();
			}
		}
		else
		{
			getComponent(i)->createGPUdatas();
		}
	}

	calculateTextBounds();

	mSurfaceCreated = true;
}

void guiManager::calculateTextBounds()
{


	for (int i = 0; i < getNumberOfComponents();i ++)
	{

		if (getComponent(i)->mComponentType == baseComponent::Label)
		{
			label* l = dynamic_cast<label*>(getComponent(i));
			if(l != NULL)
			{
				l->calculateBounds();
				l->mWidth /= mWidth;
				l->mHeight /= mHeight;
			}
		}

	}
}

void guiManager::render()
{
	for (int i = 0; i < getNumberOfComponents();i ++)
	{
		if (getComponent(i)->mVisible)
		{
			if (getComponent(i)->mComponentType != baseComponent::Label)
			{

				getComponent(i)->render(mRenderer->mScene->getCamera());

				if (getComponent(i)->mComponentType == baseComponent::Button)
				{
					button* b = dynamic_cast<button*>(getComponent(i));
					if(b != NULL)
					{
						if (b->mText.compare("") != 0 && b->mFont != NULL && (b->mEnabled || b->mDisabledTextureName.compare("") != 0))
						{
							
							float w, h;
							b->mFont->getTextSize(b->mText, &w, &h);

							float bw =  (b->mWidth * mWidth);
							float bh =  (b->mHeight * mHeight);

							float x = b->mLeft * mWidth + (bw - w) * 0.5;
							float y = b->mTop * mHeight + (bh - h) * 0.5;


							if (b->mDown || b->mDownOverrided)
								b->mFont->render(b->mText, x, y + b->mVerticalTextOffset * mHeight, b->mDownTextColor[0], b->mDownTextColor[1], b->mDownTextColor[2], b->mDownTextColor[3], b->mEnabledOnPause);
							else if (!b->mEnabled)
								b->mFont->render(b->mText, x, y + b->mVerticalTextOffset * mHeight, b->mDisabledTextColor[0], b->mDisabledTextColor[1], b->mDisabledTextColor[2], b->mDisabledTextColor[3], b->mEnabledOnPause);
							else
								b->mFont->render(b->mText, x, y + b->mVerticalTextOffset * mHeight, b->mTextColor[0], b->mTextColor[1], b->mTextColor[2], b->mTextColor[3], b->mEnabledOnPause);


							
						}
					}
				}

				else if (getComponent(i)->mComponentType == baseComponent::TapButton)
				{
					tapButton* b = dynamic_cast<tapButton*>(getComponent(i));
					if(b != NULL)
					{
						if (b->mText.compare("") != 0 && b->mFont != NULL && (b->mEnabled || b->mDisabledTextureName.compare("") != 0))
						{

							float w, h;
							b->mFont->getTextSize(b->mText, &w, &h);

							float bw =  (b->mWidth * mWidth);
							float bh =  (b->mHeight * mHeight);

							float x = b->mLeft * mWidth + (bw - w) * 0.5;
							float y = b->mTop * mHeight + (bh - h) * 0.5;

							if (b->mDown || b->mDownOverrided || b->mTapped)
								b->mFont->render(b->mText, x, y + b->mVerticalTextOffset * mHeight, b->mDownTextColor[0], b->mDownTextColor[1], b->mDownTextColor[2], b->mDownTextColor[3]);
							else if (!b->mEnabled)
								b->mFont->render(b->mText, x, y + b->mVerticalTextOffset * mHeight, b->mDisabledTextColor[0], b->mDisabledTextColor[1], b->mDisabledTextColor[2], b->mDisabledTextColor[3]);
							else
								b->mFont->render(b->mText, x, y + b->mVerticalTextOffset * mHeight, b->mTextColor[0], b->mTextColor[1], b->mTextColor[2], b->mTextColor[3]);

						}
					}
				}

			}

			else
			{
				label* l = dynamic_cast<label*>(getComponent(i));
				if(l != NULL)
				{
					if ((l->mText.compare("") != 0  || l->mMultipleText.size() != 0)&& l->mFont != NULL)
					{
						float x = l->mLeft * mWidth;
						float y = l->mTop * mHeight;

					
						if (l->mMultipleText.size() != 0)
						{
							if( l->mPressed || l->mDownOverrided)
								l->mFont->render(l->mMultipleText, l->mLineOffsets, x, y, l->mDownTextColor[0], l->mDownTextColor[1], l->mDownTextColor[2], l->mDownTextColor[3], l->mEnabledOnPause);
							else if (!l->mEnabled)
								l->mFont->render(l->mMultipleText, l->mLineOffsets, x, y, l->mDisabledTextColor[0], l->mDisabledTextColor[1], l->mDisabledTextColor[2], l->mDisabledTextColor[3], l->mEnabledOnPause);
							else
								l->mFont->render(l->mMultipleText, l->mLineOffsets, x, y, l->mTextColor[0], l->mTextColor[1], l->mTextColor[2], l->mTextColor[3], l->mEnabledOnPause);

						}
						else
						{
							if( l->mPressed || l->mDownOverrided)
								l->mFont->render(l->mText, x, y, l->mDownTextColor[0], l->mDownTextColor[1], l->mDownTextColor[2], l->mDownTextColor[3], l->mEnabledOnPause);
							else if (!l->mEnabled)
								l->mFont->render(l->mText, x, y, l->mDisabledTextColor[0], l->mDisabledTextColor[1], l->mDisabledTextColor[2], l->mDisabledTextColor[3], l->mEnabledOnPause);
							else
								l->mFont->render(l->mText, x, y, l->mTextColor[0], l->mTextColor[1], l->mTextColor[2], l->mTextColor[3], l->mEnabledOnPause);
						}

					}
				}
			}
		}
		getComponent(i)->mStateChanged = false;
	}
}

void guiManager::update(float deltaTime) 
{
	for (int i = 0; i < mComponentList.size(); i++)
	{
		baseComponent* comp = mComponentList[i];
		if (comp->mVisible && comp->mEnabled && (!mPaused || comp->mEnabledOnPause))
		{
			if (comp->mDown && !comp->mUp)
			{
				if (comp->mTouchOn != NULL)
				{
					comp->mTouchOn(0,0,0,0);
				}
			}
		}
	}


}

bool guiManager::isOnComponent(int x, int y, baseComponent* comp, float *u, float*v)
{

	float l = comp->mLeft;
	float w = comp->mWidth;
	float t = comp->mTop;
	float h = comp->mHeight;

	if (comp->mComponentType == baseComponent::Label)
	{		
		t -= h * 0.5f;
		h *= 2.0f;
	}

	int compx1 = l * mWidth;
	int compx2 = (l + w) * mWidth;
	int compy1 = t * mHeight;
	int compy2 = (t + h) * mHeight;

	(*u) = ((float)x - (float)compx1)  / ((float)compx2 - (float)compx1);
	(*v) = ((float)y - (float)compy1)  / ((float)compy2 - (float)compy1);

	if ( compx1 < x &&
		 compx2 > x &&	
		 compy1 < y &&
		 compy2 > y )
	{

		return true;
	}


	return false;
}

bool guiManager::onTouchDown(touchManager* tm)
{
	bool ret = false;
    /*if (engine::getInstance()->mGame->mGamePaused)
    {
        return;
    }*/
	for (int i = 0; i < mComponentList.size(); i++)
	{
		baseComponent* comp = mComponentList[i];
		if (comp->mVisible && comp->mEnabled && (!mPaused || comp->mEnabledOnPause))
		{
			float u,v;
			if (isOnComponent(tm->mTouchPointX, tm->mTouchPointY, comp, &u, &v))
			{
				// already being dragged by a different finger (e.g. a palm/second-finger graze landing on
				// the same component mid-drag) - ignore this touch-down instead of hijacking mPid away from
				// the finger that's actually driving the drag, which was snapping the shot power bar to its
				// floor value when a stray contact landed low on the bar while dragging to the top
				if (comp->mPressed && comp->mPid != tm->mPid)
					continue;

				ret = true;
				if (comp->mComponentType == baseComponent::TapButton)
				{
					tapButton* b = dynamic_cast<tapButton*>(comp);
					if(b != NULL)
					{
						if (!b->mTapped)
						{
							b->mTapped = true;
							if (comp->mTouchDown != NULL)
							{
								comp->mTouchDown(tm->mTouchPointX, tm->mTouchPointY, u, v);

							}
						}
					}
				}
				else if (comp->mTouchDown != NULL)
				{
					comp->mTouchDown(tm->mTouchPointX, tm->mTouchPointY, u, v);
				}
				comp->mPressed = true;
				comp->mDown = true;
				comp->mUp = false;
				comp->mPid = tm->mPid;
				comp->mStateChanged = true;

				for (int j = 0; j < 4; j ++)
				{
					if (tm->mPid == tm->mTouchPid[j])
					{						
						tm->mTouchOnComponent[j] = true;
					}
				}
			}
		}
	}
	return ret;
}

void guiManager::onTouchUp(touchManager* tm)
{
    /*if (engine::getInstance()->mGame->mGamePaused)
    {
        return;
    }*/
	for (int i = 0; i < mComponentList.size(); i++)
	{
		baseComponent* comp = mComponentList[i];
			
		if (comp->mVisible && comp->mEnabled && (!mPaused || comp->mEnabledOnPause))
		{
			if (comp->mPressed && comp->mPid == tm->mPid)
			{
				float u,v;
				if (isOnComponent(tm->mLeavePointX, tm->mLeavePointY, comp, &u, &v))
				{
					comp->mUp = true;
							
					if (comp->mClick != NULL)
					{
						comp->mClick(tm->mLeavePointX, tm->mLeavePointY, u, v);
					}

					if (comp->mTouchUp != NULL)
					{
						comp->mTouchUp(tm->mLeavePointX, tm->mLeavePointY, u, v);
					}
						
				}
				comp->mDown = false;
				comp->mPressed = false;
				comp->mPid = -1;
				comp->mStateChanged = true;

				if (comp->mTouchUp != NULL)
				{
					comp->mTouchUp(tm->mLeavePointX, tm->mLeavePointY, u, v);
				}
					
			}
		}
			
	}
}

bool guiManager::onTouchMove(touchManager* tm)
{
    /*if (engine::getInstance()->mGame->mGamePaused)
    {
        return;
    }*/
	bool ret = false;

	for (int i = 0; i < mComponentList.size(); i++)
	{
		baseComponent* comp = mComponentList[i];
			
		if (comp->mVisible && comp->mEnabled && (!mPaused || comp->mEnabledOnPause))
		{
			if (comp->mPressed && comp->mPid == tm->mPid)
			{
				ret = true;
				for (int j = 0; j < 4; j ++)
				{
					if (tm->mPid == tm->mTouchPid[j])
					{
						float u,v;
						if (isOnComponent(tm->mMovePointX[j], tm->mMovePointY[j], comp, &u, &v))
						{
							comp->mDown = true;

							if (comp->mTouchMove != NULL)
							{
								comp->mTouchMove(tm->mDeltaX[j], tm->mDeltaY[j], u, v);
								//comp->mTouchMove(tm->mMovePointX[j], tm->mMovePointX[j], u, v);
							}
							
						}
						else
						{
							comp->mDown = false;

							if (comp->mTouchMove != NULL)
							{
								comp->mTouchMove(tm->mDeltaX[j], tm->mDeltaY[j], u, v);
								//comp->mTouchMove(tm->mMovePointX[j], tm->mMovePointX[j], u, v);
							}
						}
					}
				}
			}
		}
			
	}

	return ret;
}
