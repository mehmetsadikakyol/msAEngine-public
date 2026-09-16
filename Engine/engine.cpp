
#include "engine.h"
#include "../Graphics/shaderDB.h"
#include "../Util/profileRepository.h"
#include "../Graphics/modelLoader.h"



engine* engine::mEngine = NULL;



engine* engine::getInstance()
{
	if (mEngine == NULL)
	{
		mEngine = new engine;
	}
	return mEngine;
}

void engine::deleteInstance()
{
	delete mEngine;
	mEngine = NULL;
}

engine::engine()
{

	mSurfaceCreated = false;
	
	mGame = NULL;
	
	mTouchManager = new touchManager();
	
	mRenderer = new renderer();
	 
	mGuiManager = new guiManager(mRenderer);

	mSoundManager = new soundManager();
#ifndef DISABLE_PHYSICS
	mPhysics = new Physics();
#endif
	mInitStatus = false;
	mInitImageRendered = false;
	mInitImageElapsedTime = 0.0f;
	mPaused = false;

	renderCountOfInitialImage = 0;

}

void engine::pause()
{
	mSoundManager->pauseLoopedSounds();
	if (mPaused)
		return;

	mPaused = true;

	if (mGame != NULL)
	{
		mSoundManager->pauseMediaPlayer();

		mGame->mPauseScreenFactor = shaderDB::getScreenFactor();
		if (mGame->mPauseScreenFactor > 0.6)
			shaderDB::setScreenFactor(0.6);
		
		mGuiManager->mPaused = true;
		mGame->mPaused = true;
		mGame->mGamePaused = true;

	}
}

void engine::resume()
{
	if (!mPaused)
		return;

	LOGE("resume started");

	if (mGame != NULL)
	{
		if (mGame->canResume())
		{

			mSoundManager->resumeLoopedSounds();
            mPaused = false;
            mRenderer->resetTiming();
            mRenderer->setTiming();
            
            shaderDB::setScreenFactor(mGame->mPauseScreenFactor);
            
            mGuiManager->mPaused = false;
            mGame->mPaused = false;
			mGame->mGamePaused = false;

			mGame->resume();
		}
	    else
	    {
	        mGame->resume();
	    }

	}

	LOGE("resume ended");
}

void engine::setGame(msAgame* game)
{
	mGame = game;


}

void engine::step()
{
	if(!mSurfaceCreated)
	{
		if (mInitStatus)
		{
			if (!mInitImageRendered || renderCountOfInitialImage < INITIALLOADINGIMAGERENDERCOUNT || mInitImageElapsedTime < 3.0f)
			{

				mRenderer->newFrame();
				mRenderer->renderFrame();
				mGame->renderInitImage(false);
				mInitImageRendered = true;
				renderCountOfInitialImage ++;
				mInitImageElapsedTime += mRenderer->mDeltaTime;

			}
			else
			{
				mGame->playInitSound();
				engine::restoreGPUdatas();			

			}
		}
		return;
	}
	
	if(mGame != NULL)
	{
		if (!mGame->mInited)
			return;

		mGame->processInputs();

		mRenderer->newFrame();

		float deltaTime = mRenderer->mDeltaTime;

		profileRepository::update(deltaTime);

		mGuiManager->update(deltaTime);

		mGame->onSensorChanged(mTouchManager);

		if (!mPaused && !mGame->mPhyPaused && !mGame->mTutorialPaused)
		{
			mSoundManager->mMediaPlayer->update();
			mGame->processNetwork();
#ifndef DISABLE_PHYSICS 
	#ifndef	SCREEN_SHOT_MODE
			if (mGame->phyCanStep())
			mPhysics->step(deltaTime);
	#endif
#endif
			mGame->postProcessNetwork();
		}

		mGame->prestep();

		//renderer::getInstance()->mRenderShadows = false;
#ifndef DISABLE_SHADOWMAP
		if (mRenderer->mRenderShadows)
		{
			mRenderer->mShadowMap->startRender();
			mGame->renderPreBuffers();
			mRenderer->mShadowMap->endRender();
		}
#endif
		
		mRenderer->renderFrame();

		mGame->step();
		
		mRenderer->endRender();

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
		// restore it if bloom is enabled
		shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
		
		mGuiManager->render();
	
		mGame->poststep();
	
		if (mRenderer->mRenderStats)
			mRenderer->renderStats();


		
	}

	
}

void engine::restoreGPUdatas()
{
	if (!mInitStatus)
	{

		
		{
			mSurfaceCreated = false;

			mGame->setSurfaceDirty();

			shaderDB::clearCash();

			//modelLoader::clearModelCache(); // maybe need for buffers

			fileManager::clearTextureCache();

			mGuiManager->clearShaders();

			mRenderer->clearShaders();

			mInitStatus = true;


			if (mGame->mInitImage == NULL)
			{
				float e = (((float)renderer::getInstance()->mWidth - (float)renderer::getInstance()->mHeight ) / (float)renderer::getInstance()->mWidth);
				
				

				float w = 1.8 / mRenderer->mRatio;
				mGame->mInitImageBack = new image(0.5f - w * 0.5, 0.0f, w, 1.0, 0.6);
				mGame->mInitImageBack->setTextureName(0, "assets/textures/loadingback.jpg");
				mGame->mInitImageBack->mVisible = false;
				mGame->mInitImageBack->mBlendType = -1;

				mGame->mInitImage = new image(e * 0.5f, 0.0f, 1.0 - e, 1.0, 0.5);
				mGame->mInitImage->setTextureName(0, "assets/textures/loading.png");
				mGame->mInitImage->mVisible = false;

				mGame->mInitImage2 = new image(e * 0.5f, 0.0f, 1.0 - e, 0.5, 0.5);
				mGame->mInitImage2->updateUV(0.0, 0.0, 1.0, 0.5);
				mGame->mInitImage2->setTextureName(0, "assets/textures/loading.png");
				mGame->mInitImage2->mVisible = false;

		
			}

			mGame->mInitImage->createGPUdatas();
			mGame->mInitImage->mVisible = true;

			mGame->mInitImage2->createGPUdatas();
			mGame->mInitImage2->mVisible = true;

			mGame->mInitImageBack->createGPUdatas();
			mGame->mInitImageBack->mVisible = true;
		}
		
		

	}
	else 
	{

		
		//if (renderCountOfInitialImage == 5)
		{
			renderCountOfInitialImage = 0;
			mInitImageElapsedTime = 0.0f;
			LOGE("restore gpu started");
			

			mGuiManager->onSurfaceCreated();

			mRenderer->onSurfaceCreated();

			if(mGame != NULL)
				mGame->surfaceCreated();

			mSurfaceCreated = true;

			mInitStatus = false;
			mGame->mInitImage->mVisible = false;
			mInitImageRendered = false;

			mGame->mCommandList.clear();
			LOGE("restore gpu ended");
		}
	}
}
	
