#include "shadowMap.h"
#include "renderer.h"
#include "../Util/fileManager.h"
#include "shaderDB.h"
#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif
#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif


//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
shadowMap::shadowMap(scene* scn)
{
	mDrawnToTexture = false;
	mShadowDistance = 30.0f;
#ifdef EXPORT_SHADOW_MAP
		mShadowMapSize = 4096;
#else
		mShadowMapSize = 1024;
#endif
	
	mScene = scn;

	float pixelsize = (1.0f / (float)mShadowMapSize);

	mLineImages[0] = new drawableSurface(0.0f, 0.0f, 1.0f, pixelsize, 0.1f);
	mLineImages[1] = new drawableSurface(0.0f, 0.0f, pixelsize, 1.0f, 0.1f);
	mLineImages[2] = new drawableSurface(0.0f, 1.0f - pixelsize, 1.0f, pixelsize, 0.1f);
	mLineImages[3] = new drawableSurface(1.0f - pixelsize, 0.0, pixelsize, 1.0, 0.1f);

	for (int i = 0; i < 4; i++)
	{
		mLineImages[i]->setTextureName(0,"assets/textures/white.jpg");
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void shadowMap::createGPUdatas()
{


	//Create the shadow map texture
	glGenTextures(1, &mShadowMapTextureID);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mShadowMapTextureID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, mShadowMapSize, mShadowMapSize, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glGenFramebuffers(1, &mFBO);
	glGenRenderbuffers(1, &theNameRenderBuffer);

	glBindRenderbuffer(GL_RENDERBUFFER, theNameRenderBuffer);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, mShadowMapSize, mShadowMapSize);

	glBindFramebuffer(GL_FRAMEBUFFER, mFBO);
	glBindTexture(GL_TEXTURE_2D, mShadowMapTextureID);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER,
	                          GL_DEPTH_ATTACHMENT,
	                          GL_RENDERBUFFER,
	                          theNameRenderBuffer);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mShadowMapTextureID, 0);


	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		LOGE("Error: FrameBufferObject is not complete!");
	}

	mProgramSkinned = shaderDB::createProgram(shaders::mVertexShaderSkinnedCastShadow, shaders::mFragmentShaderCastShadow, 5, false)->mProgramId;

	mProgramObjectSkinned = shaderDB::getProgramById(mProgramSkinned);
	
	muMVPMatrixHandleSkinned = glGetUniformLocation(mProgramSkinned, "uMVPMatrix");
	glUtil::checkGlError("glGetUniformLocation uMVPMatrix");

	maQuatsHandle = glGetUniformLocation(mProgramSkinned, "uQuats[0]");
	maPosesHandle = glGetUniformLocation(mProgramSkinned, "uPoses[0]");
	

	mProgram = shaderDB::createProgram(shaders::mVertexShaderCastShadow, shaders::mFragmentShaderCastShadow, 1, false)->mProgramId;

	mProgramObject = shaderDB::getProgramById(mProgram);

	muMVPMatrixHandle = glGetUniformLocation(mProgram, "uMVPMatrix");
	glUtil::checkGlError("glGetUniformLocation uMVPMatrix");

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
    
	for (int i = 0; i < 4; i++)
	{
		mLineImages[i]->createGPUdatas();
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void shadowMap::endRender()
{

	for (int i = 0; i < 4; i++)
	{
		mLineImages[i]->render(renderer::getInstance()->mScene->getCamera());
	}

#ifdef EXPORT_SHADOW_MAP
	if (!mDrawnToTexture)
		drawToTexture();
#else
		
#endif
	
		

	glBindFramebuffer(GL_FRAMEBUFFER, mDefaultFBO);
   
	glBindTexture(GL_TEXTURE_2D, mShadowMapTextureID);

	//glGenerateMipmap(GL_TEXTURE_2D);

	//glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, shadowMapSize, shadowMapSize);

	glBindTexture(GL_TEXTURE_2D, 0);


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void shadowMap::drawToTexture()
{
	static int wait = 0;
	wait ++;
	if (wait < 60)
	{
		return;
	}
	unsigned char* tbuffer = new unsigned char[mShadowMapSize * mShadowMapSize * 4];
	glReadPixels(0, 0, mShadowMapSize, mShadowMapSize, GL_RGBA, GL_UNSIGNED_BYTE, tbuffer);
	mDrawnToTexture = true;

	FILE* fileOri = fopen("out/sm.bmp", "rb");

	unsigned char* fileBuffer = new unsigned char[mShadowMapSize*mShadowMapSize*3+54];
	fread(fileBuffer + 0, sizeof(unsigned char), 54, fileOri);

	fclose(fileOri);

	unsigned char* newRGBBuffer = new unsigned char[mShadowMapSize*mShadowMapSize*3];
	for (int x1 = 0; x1 < mShadowMapSize; x1++)
	{
		for (int y1 = 0; y1 < mShadowMapSize; y1++)
		{
			newRGBBuffer[((mShadowMapSize - y1 - 1) * mShadowMapSize + x1) * 3 + 0] = tbuffer[(y1 * mShadowMapSize + x1) * 4];
			newRGBBuffer[((mShadowMapSize - y1 - 1) * mShadowMapSize + x1) * 3 + 1] = tbuffer[(y1 * mShadowMapSize + x1) * 4];
			newRGBBuffer[((mShadowMapSize - y1 - 1) * mShadowMapSize + x1) * 3 + 2] = tbuffer[(y1 * mShadowMapSize + x1) * 4];

		}
	}


	memcpy(fileBuffer + 54, newRGBBuffer + 0, mShadowMapSize*mShadowMapSize*3);

	
	FILE* fileNew = fopen("out/maptest.bmp", "wb");

	fwrite(fileBuffer + 0, sizeof(unsigned char), mShadowMapSize*mShadowMapSize*3+54, fileNew);

	fclose(fileNew);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void shadowMap::calculateFrustum()
{


	float mRatio = mScene->getCamera()->mAspect;
	float mAngle = mScene->getCamera()->mFov;
 	float mNearD = 1.0;
 	float mFarD = mShadowDistance;


 	float a = mAngle * 0.5f;
 	a = mathUtil::degreesToRadians(a);
 	float mTang = tan(a) ;
 	float nh = mNearD * mTang;
 	float nw = nh * mRatio;
 	float fh = mFarD  * mTang;
 	float fw = fh * mRatio;


	vec3 nc, fc, X, Y, Z;

	// compute the Z axis of camera
	// this axis points in the opposite direction from
	// the looking direction
	Z = mScene->getCamera()->mPosition - mScene->getCamera()->mLook;
	Z.normalize();

	// X axis of camera with given "up" vector and Z axis
	X = mScene->getCamera()->mUp ^ Z;
	X.normalize();

	// the real "up" vector is the cross product of Z and X
	Y = Z ^ X;


	// compute the centers of the near and far planes
	nc = mScene->getCamera()->mPosition - Z * mNearD;

	fc = mScene->getCamera()->mPosition - Z * mFarD;


	vec3 ntl = nc + Y * nh - X * nw;
	vec3 ntr = nc + Y * nh + X * nw;
	vec3 nbl = nc - Y * nh - X * nw;
	vec3 nbr = nc - Y * nh + X * nw;

	vec3 ftl = fc + Y * fh - X * fw;
	vec3 ftr = fc + Y * fh + X * fw;
	vec3 fbl = fc - Y * fh - X * fw;
	vec3 fbr = fc - Y * fh + X * fw;

	vec3 mCenter = ntl;
	mCenter = mCenter + ntr;
	mCenter = mCenter + nbl;
	mCenter = mCenter + nbr;
	mCenter = mCenter + ftl;
	mCenter = mCenter + ftr;
	mCenter = mCenter + fbl;
	mCenter = mCenter + fbr;

	mCenter = mCenter / 8.0;

	float mLightDistance = 500.0f;
	float zFar = mLightDistance * 2.0f;


	vec3 mLightCameraTarget = mCenter + mScene->mLightDirection * (mLightDistance);
	vec3 mLightCameraSource = mCenter - mScene->mLightDirection * (mLightDistance);
	mLightNear = 0.1;//zNear;
	mLightFar  = zFar;

	mLightView.lookAt(mLightCameraSource, mLightCameraTarget, vec3(0,1,0));

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void shadowMap::startRender()
{
	calculateFrustum();
	
	mLightProj.makeOrtho(20.0f, 20.0f, mLightNear, mLightFar);
	
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &mDefaultFBO);

	glBindFramebuffer(GL_FRAMEBUFFER, mFBO);

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	//First pass - from light's point of view
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);//

	glViewport(0, 0, mShadowMapSize, mShadowMapSize);

}









