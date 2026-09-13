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

#ifdef IS_PC
#define GL_GLEXT_PROTOTYPES 1
#include <windows.h>

#include <gl/glew.h>
#include <gl/gl.h>
#include <gl/GLU.h>

#endif

#include <stdio.h>
#include <stdlib.h>
#include <math.h>


#include "../Util/glUtil.h"
#include "scene.h"
#include "font.h"
#include "shadowMap.h"
#include "bloom.h"




class renderer {
	
public:

	
	int mWidth;
	int mHeight;
	float mRatio;
		
	bool mRenderStats;
	bool mRenderShadows;
	bool mBloomEnabled;
	float mDofFactor; // now only work with bloom
	
	renderer();
	
	static renderer* getInstance();

	void renderStats();

	void onSurfaceChanged(int w, int h) ;
	
	void renderFrame();
	
	void onSurfaceCreated();
	
	void clearShaders();

	void setTiming();
	
	void resetTiming();

	void newFrame();	

	void endRender();
	
	scene* mScene;
#ifndef DISABLE_SHADOWMAP
	shadowMap* mShadowMap;
#endif
	font* mFont;
	
	float mDeltaTime;
	
	int mFrameCounter, mFrameCount;

	int mAverageFrameCount;

	std::vector<int> mFrameCounts;
	
	long mTime, mPreviousTime;

	bool mSlowMotion;
    
    bool mSuperSlowMotion;
	
	float mClearColor[3];
	
	float mDensity;
	
	int mQuality;
    
	bloom* mBloomRenderer;
    
};


