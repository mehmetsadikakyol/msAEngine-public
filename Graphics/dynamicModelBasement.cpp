#include "dynamicModelBasement.h"
#include "../Util/glUtil.h"
#include "../Util/fileManager.h"
#include "shaderDB.h"




//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
dynamicModelBasement::dynamicModelBasement()
{
	mTwoSided = true;
	mVisible = true;
	mDisableDepth = false;

	mBlendType = BlendType_INVERSE_ALPHA;
	mColor.set(1,1,1,1);

	mVertices = new GLfloat[30];
	mVertices[0] = 0.5;
	mVertices[2] = 0.0;
	mVertices[1] = 0.0f;
	mVertices[3] = 1.0;
	mVertices[4] = 0.0;

		
	mVertices[5] = 1.5f;
	mVertices[7] = 0.0;
	mVertices[6] = 0.0f;
	mVertices[8] = 0.0;
	mVertices[9] = 0.0;

		
	mVertices[10] = 2.5f;
	mVertices[12] = 0.0;
	mVertices[11] = 0.0f;
	mVertices[13] = 0.0;
	mVertices[14] = 1.0;

		
	mVertices[15] = 2.5f;
	mVertices[17] = 0.0;
	mVertices[16] = 0.0f;
	mVertices[18] = 0.0;
	mVertices[19] = 1.0;

		
	mVertices[20] = 3.5f;
	mVertices[22] = 0.0;
	mVertices[21] = 0.0f;
	mVertices[23] = 1.0;
	mVertices[24] = 1.0;

		
	mVertices[25] = 0.5;
	mVertices[27] = 0.0;
	mVertices[26] = 0.0f;
	mVertices[28] = 1.0;
	mVertices[29] = 0.0;



}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
dynamicModelBasement::~dynamicModelBasement()
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void dynamicModelBasement::setEffectColor(vec4 col)
{
	mColor = col;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void dynamicModelBasement::setBlendType(BlendType bt)
{
	mBlendType = bt;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void dynamicModelBasement::setFragmentShaderSource(const char *source)
{
	mFragmentEffect = source;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void dynamicModelBasement::createGPUdatas(bool wrap)
{


	if (mFragmentEffect.length() == 0)
	{
		mProgram = shaderDB::createProgram(shaders::mVertexShaderDynamicVertex, shaders::mFragmentShaderColoredSurface, 2)->mProgramId;
	}
	else
	{
		mProgram = shaderDB::createProgram(shaders::mVertexShaderDynamicVertex, mFragmentEffect.c_str(), 2)->mProgramId;		
	}
	

	if (mProgram == 0)
	{
		return;
	}

	muMVPMatrixHandle = glGetUniformLocation(mProgram, "uMVPMatrix");
	muPointsHandle = glGetUniformLocation(mProgram, "uPoints[0]");
	uColor = glGetUniformLocation(mProgram, "uColor");

	mProgramObject = shaderDB::getProgramById(mProgram);


	mTextures[0] = fileManager::loadTexture(getTextureName(0).c_str());
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void dynamicModelBasement::setPoint(int index, vec3 point)
{
	mPoints[index * 4 + 0] = point.x;
	mPoints[index * 4 + 1] = point.y;
	mPoints[index * 4 + 2] = point.z;
	mPoints[index * 4 + 3] = 1.0;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void dynamicModelBasement::render( camera* cam)
{


	if(mProgramObject == NULL)
	{
		LOGE("not valid program");
		return;
	}


	matrix mMVPMatrix = cam->getViewMatrix();
    mMVPMatrix = cam->getProjectionMatrix() * mMVPMatrix;

    shaderDB::setLastUsedProgram(mProgramObject);

	glUseProgram(mProgram);
	glUtil::checkGlError("glUseProgram");

	if (mTwoSided)
		glDisable( GL_CULL_FACE );

	glEnable(GL_BLEND);
	if (mBlendType == BlendType_INVERSE_ALPHA)
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	else if(mBlendType == BlendType_ONE)
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mTextures[0]->getTextureID());


    glUniformMatrix4fv(muMVPMatrixHandle, 1, GL_FALSE, mMVPMatrix.m);
    glUtil::checkGlError("glUniformMatrix4fv");

	if (uColor >= 0)
	{
		glUniform4f(uColor, mColor.x, mColor.y, mColor.z, mColor.w);
	}

    glUniform4fv(muPointsHandle, 4, mPoints);

	glUniform1f(mProgramObject->mScreenFactorUniform, shaderDB::getScreenFactor());


	glEnableVertexAttribArray(mProgramObject->maPositionHandle);
	glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mVertices);

	glEnableVertexAttribArray(mProgramObject->maTextureHandle);
	glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mVertices[3]));


	glDrawArrays(GL_TRIANGLES, 0, 6);
	glUtil::checkGlError("glDrawArrays");

	glDisable(GL_BLEND);

	glEnable( GL_CULL_FACE );



}
	

