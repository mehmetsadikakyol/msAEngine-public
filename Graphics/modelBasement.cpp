#include "modelBasement.h"
#include "../Util/glUtil.h"
#include "../Util/fileManager.h"
#include "shaderDB.h"




//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
modelBasement::modelBasement(float width, float height, bool inverseV)
{


	mWidth = width;
	mHeight = height;
	mVisible = true;
	mDisableDepth = false;

	mActiveTextureIndex = -1;
	mEffectType = 0;



	mVertices = new GLfloat[30];
	mVertices[0] = 0.5f * mWidth;
	mVertices[2] = 0.5f * mHeight;
	mVertices[1] = 0.0f;
	mVertices[3] = 1.0;
	mVertices[4] = 0.0;
	if (inverseV)
		mVertices[4] = 1.0;
		
	mVertices[5] = -0.5f * mWidth;
	mVertices[7] = 0.5f * mHeight;
	mVertices[6] = 0.0f;
	mVertices[8] = 0.0;
	mVertices[9] = 0.0;
	if (inverseV)
		mVertices[9] = 1.0;

		
	mVertices[10] = -0.5f * mWidth;
	mVertices[12] = -0.5f * mHeight;
	mVertices[11] = 0.0f;
	mVertices[13] = 0.0;
	mVertices[14] = 1.0;
	if (inverseV)
		mVertices[14] = 0.0;

		
	mVertices[15] = -0.5f * mWidth;
	mVertices[17] = -0.5f * mHeight;
	mVertices[16] = 0.0f;
	mVertices[18] = 0.0;
	mVertices[19] = 1.0;
	if (inverseV)
		mVertices[19] = 0.0;

		
	mVertices[20] = 0.5f * mWidth;
	mVertices[22] = -0.5f * mHeight;
	mVertices[21] = 0.0f;
	mVertices[23] = 1.0;
	mVertices[24] = 1.0;
	if (inverseV)
		mVertices[24] = 0.0;

		
	mVertices[25] = 0.5f * mWidth;
	mVertices[27] = 0.5f * mHeight;
	mVertices[26] = 0.0f;
	mVertices[28] = 1.0;
	mVertices[29] = 0.0;
	if (inverseV)
		mVertices[29] = 1.0;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
modelBasement::~modelBasement()
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelBasement::setEffectType(int val)
{
	mEffectType = val;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelBasement::createGPUdatas(bool wrap)
{

	if (mEffectType == 0)
		mProgram = shaderDB::createProgram(shaders::mVertexShaderNoLight, shaders::mFragmentShaderNoLight, 2)->mProgramId;
	else if (mEffectType == 1)
		mProgram = shaderDB::createProgram(shaders::mVertexShaderNoLight, shaders::mFragmentShaderFlame, 2)->mProgramId;

	if (mProgram == 0)
	{
		return;
	}


	muMVPMatrixHandle = glGetUniformLocation(mProgram, "uMVPMatrix");
		
	mProgramObject = shaderDB::getProgramById(mProgram);

	 if (mEffectType == 1)
	 {
		 uTecnique = new uniform();
		 uTecnique->getVariableFromProgram("uTecnique", mProgramObject);
	 }



	mTextureIDList.clear();

	for (int i = 0; i < mTextureNameList.size(); i++)
		mTextureIDList.push_back(fileManager::loadTexture(mTextureNameList[i].c_str(), wrap)->getTextureID());

	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelBasement::addTexture(std::string fname)
{
	mTextureNameList.push_back(fname);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelBasement::setActiveTextureIndex(int index)
{
	mActiveTextureIndex = index;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelBasement::setTransform(matrix trans)
{
	mTransform = trans;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelBasement::render( camera* cam, float tecnique)
{


	if(mProgramObject == NULL)
	{
		LOGE("not valid program");
		return;
	}

	if (mActiveTextureIndex < 0 || mActiveTextureIndex >= mTextureIDList.size())
	{
		LOGE("modelBasement invalid texture index");
		return;
	}


	matrix mMVPMatrix = cam->getViewMatrix() * mTransform;
    mMVPMatrix = cam->getProjectionMatrix() * mMVPMatrix;

    shaderDB::setLastUsedProgram(mProgramObject);


	glUseProgram(mProgram);
	glUtil::checkGlError("glUseProgram");


	glDisable( GL_CULL_FACE );

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mTextureIDList[mActiveTextureIndex]);

	if (mEffectType == 1)
	{
		uTecnique->setValue(tecnique);
	}

    glUniformMatrix4fv(muMVPMatrixHandle, 1, GL_FALSE, mMVPMatrix.m);
    glUtil::checkGlError("glUniformMatrix4fv");

	glEnableVertexAttribArray(mProgramObject->maPositionHandle);
	glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mVertices);

	glEnableVertexAttribArray(mProgramObject->maTextureHandle);
	glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mVertices[3]));


	glDrawArrays(GL_TRIANGLES, 0, 6);
	glUtil::checkGlError("glDrawArrays");

	glDisable(GL_BLEND);
	glEnable( GL_CULL_FACE );

}
	

