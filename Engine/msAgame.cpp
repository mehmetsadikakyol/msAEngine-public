#include "engine.h"
#include "msAgame.h"
#include "../Graphics/shaderDB.h"



msAgame::msAgame()
{
	mInited = false;
	mPaused = false;
	mPhyPaused = false;
	mTutorialPaused = false;

	mInitImage = NULL;


	mInitImageRenderCountWhileLoading = 0;

	reqNickNameEditVisibility = 0;
	reqLikeFace = 0;
	reqWatchVideo = 0;
	reqBanner = 0;
	reqInterstitial = 0;
	reqRateUs = 0;
	reqMoreapps = 0;
	reqShare = 0;
	reqInterstitial2 = 0;
    reqRestorePurchases = 0;
    reqSaveLoad = 0;
	reqSave = 0;
	reqLoad = 0;


	reqInAppPurchase1 = 0;
    mBuyProcessActive = 0;

	mLikeOperation = 0;
}

void msAgame::renderInitImage(bool applyBloomThreshold, int index)
{
	if (applyBloomThreshold)
	shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);
	mInitImageBack->render(NULL);
	if (index == 0)
		mInitImage->render(NULL);
	else
		mInitImage2->render(NULL);

	if (applyBloomThreshold)
	shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
}
	 

void msAgame::processInputs()
{
	

	for (int i = 0; i < 4; i++)
	{
		if (engine::getInstance()->mTouchManager->mTouchPid[i] >= 0)
		{
			
			engine::getInstance()->mTouchManager->mTotalDeltaX[i] += engine::getInstance()->mTouchManager->mDeltaXPerFrame[i];
			engine::getInstance()->mTouchManager->mTotalDeltaY[i] += engine::getInstance()->mTouchManager->mDeltaYPerFrame[i];
			engine::getInstance()->mTouchManager->mDeltaXPerFrame[i] = 0.0f;
			engine::getInstance()->mTouchManager->mDeltaYPerFrame[i] = 0.0f;
			engine::getInstance()->mTouchManager->mTotalTime[i] += engine::getInstance()->mRenderer->mDeltaTime;

			engine::getInstance()->mTouchManager->mSpeedX[i] = (engine::getInstance()->mTouchManager->mTotalDeltaX[i] / engine::getInstance()->mTouchManager->mTotalTime[i]) / engine::getInstance()->mRenderer->mWidth;
			engine::getInstance()->mTouchManager->mSpeedY[i] = (engine::getInstance()->mTouchManager->mTotalDeltaY[i] / engine::getInstance()->mTouchManager->mTotalTime[i]) / engine::getInstance()->mRenderer->mHeight;

		}
	}

	for (int i = 0; i < mCommandList.size(); i++)
	{
		InputCommand command =  mCommandList[i];
		int action = command.mCommandId;
		int pid = command.mPid;
		float x = command.mParam1;
		float y = command.mParam2;
		float z = command.mParam3;

		if (action != ACTION_SENSOR)
        {
			engine::getInstance()->mTouchManager->update(action, pid, x, y);
        }
		else
		{
			if (!mPaused && !mPhyPaused && !mTutorialPaused)
			{
				engine::getInstance()->mTouchManager->updateSensor(x, y, z, true);
			}
			if (mTutorialPaused)
				engine::getInstance()->mTouchManager->updateSensor(x, y, z, false);
		}


		bool handled;
		bool handledMove;
		switch(action)
		{
			case ACTION_DOWN:

				handled = engine::getInstance()->mGuiManager->onTouchDown(engine::getInstance()->mTouchManager);
				//if (engine::getInstance()->mGame != NULL && !handled)
				{
					engine::getInstance()->mGame->onTouchDown(engine::getInstance()->mTouchManager);
				}

				break;

			case ACTION_MOVE:

		        handledMove = engine::getInstance()->mGuiManager->onTouchMove(engine::getInstance()->mTouchManager);
		        //if (engine::getInstance()->mGame != NULL && !handledMove)
		        {
					engine::getInstance()->mGame->onTouchMove(engine::getInstance()->mTouchManager);
				}

				break;

			case ACTION_UP:

				engine::getInstance()->mGuiManager->onTouchUp(engine::getInstance()->mTouchManager);
				if (engine::getInstance()->mGame != NULL)
				{
					engine::getInstance()->mGame->onTouchUp(engine::getInstance()->mTouchManager);
				}
				break;


			case ACTION_SENSOR:
				if (engine::getInstance()->mGame != NULL)
				{
					//engine::getInstance()->mGame->onSensorChanged(engine::getInstance()->mTouchManager);
				}
				break;
		};
	}

	mCommandList.clear();
}
