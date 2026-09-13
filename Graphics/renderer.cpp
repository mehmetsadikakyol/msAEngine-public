
#include "renderer.h"
#include "font.h"
#include "shaderDB.h"
#include "../Engine/engine.h"
#include <sstream>
#include <vector>


#if defined(IS_ANDROID) | defined(IS_IOS)
#include <sys/time.h>

#endif

#if defined(IS_PC)
#include <time.h>

LARGE_INTEGER _startTime;
LARGE_INTEGER _stopTime;

double _frequency;
double _totalTime = 0.0f;

bool freqInited = false;
#endif

static long getTime(void)
{
#if defined(IS_ANDROID) | defined(IS_IOS)
	struct timeval time;
	gettimeofday(&time, NULL);
	return  (time.tv_sec * 1000000) + (time.tv_usec );
#endif
	return 16000000;

}

renderer * gRenderer = NULL;

renderer* renderer::getInstance()
{
	return gRenderer;
}


renderer::renderer()
{
	mQuality = 1;
	mDensity = 1.0f;
	mScene = new scene();	
#ifndef DISABLE_SHADOWMAP
	mShadowMap = new shadowMap(mScene);
#endif
#ifndef DISABLE_POST_RENDER
	mBloomRenderer = new bloom();
#endif
	mFont = new font();

	mRenderStats = false;
	mRenderShadows = true;
	mBloomEnabled = false;
	mSlowMotion = false;
	mSuperSlowMotion = false;
	mDofFactor = 0.0f;

	mDeltaTime = 0.0f;

	mFrameCounter = mFrameCount = 0;
	mTime = mPreviousTime = 0;

	mClearColor[0] = 0.0f;
	mClearColor[1] = 0.0f;
	mClearColor[2] = 0.0f;



	gRenderer = this;


}

void renderer::renderStats()
{
	std::vector<std::string> lines;
	std::vector<float> linesoffsets;



	{
		std::stringstream ss;
		ss << "Fps:";
		ss << mFrameCount;
		lines.push_back(ss.str());
		linesoffsets.push_back(0.0f);

	}

	{
		std::stringstream ss;
		ss << "mesh:";
		ss << getRenderedMeshCount();
		ss << "/";
		ss << mScene->getMeshCount();
		lines.push_back(ss.str());
		linesoffsets.push_back(0.0f);
	}

	{
		std::stringstream ss;
		ss << "tri:";
		ss << getRenderedTriangleCount();
		ss << "/";
		ss << mScene->getTriangleCount();
		lines.push_back(ss.str());
		linesoffsets.push_back(0.0f);
	}

	mFont->render(lines,linesoffsets,10,0,1,0,0,1);
}

void renderer::onSurfaceChanged(int w, int h)
{
	mWidth = w;
	mHeight = h;
	mRatio = (float) w / h;  


	glUtil::printGLString("Version", GL_VERSION);
	glUtil::printGLString("Vendor", GL_VENDOR);
	glUtil::printGLString("Renderer", GL_RENDERER);
	glUtil::printGLString("Extensions", GL_EXTENSIONS);


	glViewport(0, 0, mWidth, mHeight);
	glUtil::checkGlError("glViewport");


	mScene->getCamera()->mAspect = mRatio;
	mScene->getCamera()->updateProjectionMatrix();

}

void renderer::clearShaders()
{
	for (int i = 0; i < mScene->getNumberOfModels(); i++)
	{
		for (int j = 0; j < mScene->getModel(i)->getNumberOfMeshes(); j++)
		{
			mScene->getModel(i)->getMesh(j)->mProgram = 0;
		}
	}
}



void renderer::onSurfaceCreated()
{


#ifndef DISABLE_SKYBOX
	mScene->mSkyBox->createGPUdatas();
#endif
#ifndef DISABLE_SHADOWMAP
	mShadowMap->createGPUdatas();
#endif
#ifndef DISABLE_POST_RENDER
	//if (mBloomEnabled)
	{
		mBloomRenderer->initHdrBuffers(mWidth * mDensity, mHeight* mDensity);
	}
#endif
	for (int i = 0; i < mScene->getNumberOfModels(); i++)
	{
		mScene->getModel(i)->createGPUdatas();

	}
	mFont->load("assets/fonts/arialbd.ttf", 24);

	mScene->mSurfaceCreated = true;

	LOGE("Renderer Surface Created");

	

	
}

void renderer::newFrame()
{
	clearReport();
	setTiming();
	shaderDB::clearProgramUsage();



	if(mDeltaTime > 0.2)
		mDeltaTime = 0.2;
	//if(mDeltaTime > 0.1)
	//mDeltaTime = 0.1;

	if (mSuperSlowMotion)
		mDeltaTime *= 0.25f;

	else if (mSlowMotion)
		mDeltaTime *= 0.5f;

}

void renderer::renderFrame()
{

	mScene->update(mDeltaTime);


	glEnable( GL_DEPTH_TEST );

	glViewport(0, 0, mWidth * mDensity, mHeight * mDensity);

	glClearColor(mClearColor[0]*  shaderDB::getScreenFactor(), mClearColor[1] *  shaderDB::getScreenFactor(), mClearColor[2]*  shaderDB::getScreenFactor(), 1.0f);
	glClear( GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

	if (mBloomEnabled)
	{
		mBloomRenderer->beginRender();
	}

	if(mScene->mSkyBoxEnabled)
	{
#ifndef DISABLE_SKYBOX
		if (mScene->mSkyBox->mSkyBoxInited)
		{
			shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);
			mScene->mSkyBox->render(mScene->getCamera());
			shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
		}
#endif
	}
}

void renderer::endRender()
{
	if (mBloomEnabled)
	{
		mBloomRenderer->endRender();
	}

}

void renderer::setTiming()
{

	mFrameCounter ++;
#if defined(IS_ANDROID) | defined(IS_IOS)

	long currentTime = getTime();
	mDeltaTime = ((float)(currentTime - mTime)) / 1000000.0f;
	mTime = currentTime;

	if (mTime / 1000000 > mPreviousTime / 1000000)
	{
		mFrameCount = mFrameCounter;
		mFrameCounter = 0;

		mFrameCounts.push_back(mFrameCount);

		if (mFrameCounts.size() > 5)
			mFrameCounts.erase(mFrameCounts.begin(), mFrameCounts.begin() + 1);

		int total = 0;
		for (int i = 0; i < mFrameCounts.size(); i++)
		{
			total += mFrameCounts[i];
		}
		int size = mFrameCounts.size();
		mAverageFrameCount = total / size;
	}

	mPreviousTime = mTime;
#else
	if (!freqInited)
	{
		LARGE_INTEGER proc_freq;
		::QueryPerformanceFrequency(&proc_freq);
		_frequency = (1.0 / double(proc_freq.QuadPart));
		::QueryPerformanceCounter(&_startTime);
		freqInited = true;
	}
	::QueryPerformanceCounter(&_stopTime);

	mDeltaTime = (_stopTime.QuadPart - _startTime.QuadPart) * _frequency;

	_totalTime += mDeltaTime;

	if (_totalTime > 1.0)
	{

		mFrameCount = mFrameCounter;
		mFrameCounter = 0;
		_totalTime = 0.0;

		mFrameCounts.push_back(mFrameCount);

		if (mFrameCounts.size() > 5)
			mFrameCounts.erase(mFrameCounts.begin(), mFrameCounts.begin() + 1);

		int total = 0;
		for (int i = 0; i < mFrameCounts.size(); i++)
		{
			total += mFrameCounts[i];
		}
		int size = mFrameCounts.size();
		mAverageFrameCount = total / size;
	}

	_startTime = _stopTime;
#endif

}

void renderer::resetTiming()
{
	mTime = getTime();
#ifdef IS_PC
	::QueryPerformanceCounter(&_startTime);
#endif
	mDeltaTime = 0.0f;
}
