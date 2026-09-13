#include "billboard.h"
#include "../Util/glUtil.h"
#include "../Util/fileManager.h"
#include "shaderDB.h"




//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
billboard::billboard(float width, float height)
{

	mWidth = width;
	mHeight = height;
	mVisible = true;
	mDisableDepthWrite = false;

	mScaleX = 1.0;
	mScaleY = 1.0;

	mAngle = 0.0f;

	mColor.set(1,1,1);

	setPos(vec3(0,0,0));

	mLife = 1.0f;

	mBlendType = BlendType_INVERSE_ALPHA;


	mActiveTextureIndex = -1;


	mVertices = new GLfloat[30];
	mVertices[0] = 0.5f * mWidth;
	mVertices[1] = 0.5f * mHeight;
	mVertices[2] = 0.0f;
	mVertices[3] = 1.0;
	mVertices[4] = 0.0;
		
	mVertices[5] = -0.5f * mWidth;
	mVertices[6] = 0.5f * mHeight;
	mVertices[7] = 0.0f;
	mVertices[8] = 0.0;
	mVertices[9] = 0.0;
		
	mVertices[10] = -0.5f * mWidth;
	mVertices[11] = -0.5f * mHeight;
	mVertices[12] = 0.0f;
	mVertices[13] = 0.0;
	mVertices[14] = 1.0;
		
	mVertices[15] = -0.5f * mWidth;
	mVertices[16] = -0.5f * mHeight;
	mVertices[17] = 0.0f;
	mVertices[18] = 0.0;
	mVertices[19] = 1.0;
		
	mVertices[20] = 0.5f * mWidth;
	mVertices[21] = -0.5f * mHeight;
	mVertices[22] = 0.0f;
	mVertices[23] = 1.0;
	mVertices[24] = 1.0;
		
	mVertices[25] = 0.5f * mWidth;
	mVertices[26] = 0.5f * mHeight;
	mVertices[27] = 0.0f;
	mVertices[28] = 1.0;
	mVertices[29] = 0.0;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
billboard::~billboard()
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::setScale(float sx, float sy)
{
	mScaleX = sx;
	mScaleY = sy;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::setAngle(float angle)
{
	mAngle = angle;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::setLife(float l)
{
	mLife = l;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::setColor(vec3 col)
{
	mColor = col;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::setBlendType(BlendType bt)
{
	mBlendType = bt;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::setFragmentShaderSource(const char *source)
{
	mFragmentEffect = source;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::createGPUdatas(bool wrap)
{

	if (mFragmentEffect.length() == 0)
	{
		mProgram = shaderDB::createProgram(shaders::mVertexShaderBillboard, shaders::mFragmentShaderSurface, 2)->mProgramId;
	}
	else
	{
		mProgram = shaderDB::createProgram(shaders::mVertexShaderBillboard, mFragmentEffect.c_str(), 2)->mProgramId;
	}
	
	
	if (mProgram == 0)
	{
		return;
	}

	uPos  = glGetUniformLocation(mProgram, "uPos");
	uScale = glGetUniformLocation(mProgram, "uScale");
	uRot = glGetUniformLocation(mProgram, "uRot");
	uColor = glGetUniformLocation(mProgram, "uColor");

	//custom uniforms
	uLife = glGetUniformLocation(mProgram, "uLife");

	muMVPMatrixHandle = glGetUniformLocation(mProgram, "uMVPMatrix");

	uIVRMatrix = glGetUniformLocation(mProgram, "uIVRMatrix");
		
	mProgramObject = shaderDB::getProgramById(mProgram);


	mTextureList.clear();

	for (int i = 0; i < mTextureNameList.size(); i++)
		mTextureList.push_back(fileManager::loadTexture(mTextureNameList[i].c_str(), wrap));

	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
texture* billboard::getTextureFromList(int index)
{
	return mTextureList[index];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::addTexture(std::string fname)
{
	mTextureNameList.push_back(fname);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::setActiveTextureIndex(int index)
{
	mActiveTextureIndex = index;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::setPos(vec3 pos)
{
	mPos = pos;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::update(float dt)
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void billboard::render( camera* cam, texture* extTexture)
{
	if(mProgramObject == NULL)
	{
		LOGE("not valid program");
		return;
	}

	if (mActiveTextureIndex < 0 || mActiveTextureIndex >= mTextureList.size())
	{
		LOGE("billboard invalid texture index");
		return;
	}

	matrix mMVPMatrix = cam->getViewMatrix();
    mMVPMatrix = cam->getProjectionMatrix() * mMVPMatrix;

    matrix iview = cam->getInverseViewMatrix();
	
    shaderDB::setLastUsedProgram(mProgramObject);

	glUseProgram(mProgram);
	glUtil::checkGlError("glUseProgram");

	glEnable(GL_BLEND);

	if (mDisableDepthWrite)	
		glDepthMask(false);

	if (mBlendType == BlendType_INVERSE_ALPHA)
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	else if(mBlendType == BlendType_ONE)
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);


	glActiveTexture(GL_TEXTURE0);

	if (extTexture != NULL)
	{
		glBindTexture(GL_TEXTURE_2D, extTexture->getTextureID());
		mProgramObject->mLastUsedDiffuseTextureID = extTexture->getTextureID();
	}
	else
	{
		glBindTexture(GL_TEXTURE_2D, mTextureList[mActiveTextureIndex]->getTextureID());
		mProgramObject->mLastUsedDiffuseTextureID = mTextureList[mActiveTextureIndex]->getTextureID();
	}
	

	glUniform3f(uPos, mPos.x, mPos.y, mPos.z);
	glUniform2f(uScale, mScaleX, mScaleY);
	glUniform1f(uRot, mAngle);
	

	if (uLife >= 0)
	{
		glUniform1f(uLife, mLife);
	}

	if (uColor >= 0)
	{
		glUniform3f(uColor, mColor.x, mColor.y, mColor.z);
	}

	

	
	glUniformMatrix4fv(uIVRMatrix, 1, GL_FALSE, iview.m);



    glUniformMatrix4fv(muMVPMatrixHandle, 1, GL_FALSE, mMVPMatrix.m);
    glUtil::checkGlError("glUniformMatrix4fv");

	glEnableVertexAttribArray(mProgramObject->maPositionHandle);
	glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mVertices);

	glEnableVertexAttribArray(mProgramObject->maTextureHandle);
	glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mVertices[3]));


	glDrawArrays(GL_TRIANGLES, 0, 6);
	glUtil::checkGlError("glDrawArrays");

	glDisable(GL_BLEND);

	if (mDisableDepthWrite)	
		glDepthMask(true);

}
	

