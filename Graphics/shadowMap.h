#pragma once

#include "mesh.h"
#include "../Util/matrix.h"
#include "scene.h"
#include "drawableSurface.h"
#include <string>





class shadowMap
{
	
public:

	shadowMap(scene* scn);
	
	void createGPUdatas();
	
	void startRender();

	void endRender();

	void calculateFrustum();

	void drawToTexture();

	program* mProgramObject;

	program* mProgramObjectSkinned;

	int mShadowMapSize;
	float mShadowDistance;

	float mLightNear;
	float mLightFar;

	matrix mLightView;
	matrix mLightProj;

	scene* mScene;

	drawableSurface* mLineImages[4];


	GLuint mShadowMapTextureID;
	GLuint mFBO;
	GLuint theNameRenderBuffer;
	GLuint mRenderBuffer;

	GLuint mProgram;
	GLuint mProgramSkinned;
	GLuint muMVPMatrixHandle;
	GLuint muMVPMatrixHandleSkinned;
	GLuint maQuatsHandle;
	GLuint maPosesHandle;
    
    GLint mDefaultFBO;

	bool mDrawnToTexture;

};

