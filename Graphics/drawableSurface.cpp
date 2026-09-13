#include "drawableSurface.h"
#include "../Util/glUtil.h"
#include "../Util/fileManager.h"
#include "shaderDB.h"
#include "renderer.h"
#include <sstream>


drawableSurface::drawableSurface(float left, float top, float width, float height, float depth)
{

	mTextureCount = 1;

	mAngle = 0.0f;
	mPos.set(left,top);
	mPivot.set(0,0);
	depth *= 0.01f;

	mLeft = left;
	mTop = top;
	mWidth = width;
	mHeight = height;
	mDepth = depth;
	mEnabled = true;
	mVisible = true;

	mVertices = new GLfloat[30];
	mVertices[0] = left + mWidth;
	mVertices[1] = top;
	mVertices[2] = depth;
	mVertices[3] = 1.0;
	mVertices[4] = 0.0;
		
	mVertices[5] = left ;
	mVertices[6] = top;
	mVertices[7] = depth;
	mVertices[8] = 0.0;
	mVertices[9] = 0.0;
		
	mVertices[10] = left;
	mVertices[11] = top+ mHeight;
	mVertices[12] = depth;
	mVertices[13] = 0.0;
	mVertices[14] = 1.0;
		
	mVertices[15] = left ;
	mVertices[16] = top+ mHeight;
	mVertices[17] = depth;
	mVertices[18] = 0.0;
	mVertices[19] = 1.0;
		
	mVertices[20] = left + mWidth;
	mVertices[21] = top+ mHeight;
	mVertices[22] = depth;
	mVertices[23] = 1.0;
	mVertices[24] = 1.0;
		
	mVertices[25] = left + mWidth;
	mVertices[26] = top;
	mVertices[27] = depth;
	mVertices[28] = 1.0;
	mVertices[29] = 0.0;


}

void drawableSurface::applySurfaceTransform(bool applyDepth)
{


	vec2 p[4];
	vec2 t[4];

	float scrnw = renderer::getInstance()->mWidth;
	float scrnh = renderer::getInstance()->mHeight;

	p[0].set(mWidth * scrnw, 0);
	p[1].set(0, 0);
	p[2].set(0, mHeight * scrnh);
	p[3].set(mWidth * scrnw, mHeight * scrnh);

	for (int i = 0; i < 4; i++)
	{
		p[i].x -= (mWidth + mPivot.x * mWidth * 2.0) * 0.5f * scrnw;
		p[i].y -= (mHeight + mPivot.y * mHeight * 2.0) * 0.5f * scrnh;

		t[i].x = p[i].x * cos(mAngle) - p[i].y * sin(mAngle);
		t[i].y = p[i].x * sin(mAngle) + p[i].y * cos(mAngle);

		t[i].x += (mWidth + mPivot.x * mWidth * 2.0) * 0.5f * scrnw;
		t[i].y += (mHeight + mPivot.y * mHeight * 2.0) * 0.5f * scrnh;

		t[i].x /= scrnw;
		t[i].y /= scrnh;

		t[i].x += mPos.x;
		t[i].y += mPos.y;

		mCurrentDynamicPoints[i].x = t[i].x * scrnw;
		mCurrentDynamicPoints[i].y = t[i].y * scrnh;
	}


	mVertices[0] = t[0].x;
	mVertices[1] = t[0].y;

	mVertices[5] = t[1].x;
	mVertices[6] = t[1].y;

	mVertices[10] = t[2].x;
	mVertices[11] = t[2].y;

	mVertices[15] = t[2].x;
	mVertices[16] = t[2].y;

	mVertices[20] = t[3].x;
	mVertices[21] = t[3].y;

	mVertices[25] = t[0].x;
	mVertices[26] = t[0].y;

	if (applyDepth)
	{
		mVertices[2] = mVertices[7]  = mVertices[12]  = mVertices[17]  = mVertices[22]  = mVertices[27] = mDepth;
	}

}




void drawableSurface::resize(float left, float top, float width, float height)
{
	mLeft = left;
	mTop = top;
	mWidth = width;
	mHeight = height;

	mVertices[0] = left + mWidth;
	mVertices[1] = top;
	mVertices[2] = mDepth;
	mVertices[3] = 1.0;
	mVertices[4] = 0.0;

	mVertices[5] = left ;
	mVertices[6] = top;
	mVertices[7] = mDepth;
	mVertices[8] = 0.0;
	mVertices[9] = 0.0;

	mVertices[10] = left;
	mVertices[11] = top+ mHeight;
	mVertices[12] = mDepth;
	mVertices[13] = 0.0;
	mVertices[14] = 1.0;

	mVertices[15] = left ;
	mVertices[16] = top+ mHeight;
	mVertices[17] = mDepth;
	mVertices[18] = 0.0;
	mVertices[19] = 1.0;

	mVertices[20] = left + mWidth;
	mVertices[21] = top+ mHeight;
	mVertices[22] = mDepth;
	mVertices[23] = 1.0;
	mVertices[24] = 1.0;

	mVertices[25] = left + mWidth;
	mVertices[26] = top;
	mVertices[27] = mDepth;
	mVertices[28] = 1.0;
	mVertices[29] = 0.0;


}

drawableSurface::~drawableSurface()
{

}


void drawableSurface::createGPUdatas(bool wrap, bool pointsampling)
{
	surface::createGPUdatas(wrap, pointsampling);


	for (int i = 0; i < MAX_TEXTURE_COUNT; i++)
	{
		std::stringstream ss;
		ss << "sTexture";
		if (i >= 1)
		{
			ss << (int)(i + 1);
		}
		if ((i >= 1 && mTextureCount >= i + 1) || i == 0)
		mTextureLocation[i] = glGetUniformLocation(mProgram, ss.str().c_str());
	}


}

void drawableSurface::render( camera* cam, texture* extTexture, texture* extTexture2, texture* extTexture3, texture* extTexture4)
{
	if(mProgramObject == NULL)
	{
		LOGE("not valid program");
		return;
	}

	glUseProgram(mProgram);
	glUtil::checkGlError("glUseProgram");


	if(mDisableDepth)
		glDisable( GL_DEPTH_TEST );


	glActiveTexture(GL_TEXTURE0);
	glUniform1i(mTextureLocation[0], 0);

	if (extTexture != NULL)
		glBindTexture(GL_TEXTURE_2D, extTexture->getTextureID());
	else
		glBindTexture(GL_TEXTURE_2D, mTextures[0]->getTextureID());

	if (mTextureCount >= 2 && extTexture2 != NULL)
	{
		glActiveTexture(GL_TEXTURE1);
		glUniform1i(mTextureLocation[1], 1);
		glBindTexture(GL_TEXTURE_2D, extTexture2->getTextureID());
	}
	if (mTextureCount >= 3 && extTexture3 != NULL)
	{
		glActiveTexture(GL_TEXTURE2);
		glUniform1i(mTextureLocation[2], 2);
		glBindTexture(GL_TEXTURE_2D, extTexture3->getTextureID());
	}
	if (mTextureCount >= 4 && extTexture4 != NULL)
	{
		glActiveTexture(GL_TEXTURE3);
		glUniform1i(mTextureLocation[3], 3);
		glBindTexture(GL_TEXTURE_2D, extTexture4->getTextureID());
	}


	glUniform1f(mProgramObject->mScreenFactorUniform, 1.0f);

	glEnableVertexAttribArray(mProgramObject->maPositionHandle);
	glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mVertices);

	glEnableVertexAttribArray(mProgramObject->maTextureHandle);
	glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mVertices[3]));


	glDrawArrays(GL_TRIANGLES, 0, 6);
	glUtil::checkGlError("glDrawArrays");

	glEnable(GL_DEPTH_TEST);

	glUniform1f(mProgramObject->mScreenFactorUniform, shaderDB::getScreenFactor());


}
	

