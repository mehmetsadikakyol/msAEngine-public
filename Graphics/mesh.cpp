#include "mesh.h"
#include "shaderDB.h"
#include "renderer.h"
#include "../Util/fileManager.h"
#include <sstream>

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
mesh::mesh()
{
	setParent(NULL);
	mPhysicalDefinition = NonePhysicalMesh;
	mTextureCount = 1;
	mSkinned = false;
	mProgramActivated = false;
	mStatic = false;

	for (int i = 0; i < MAX_TEXTURE_COUNT; i++)
	{
		mTextureOverrided[i] = false;
	}

	mReferenceId=-1;
	mReferenceMesh = NULL;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
mesh::~mesh()
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::recalculateNormals()
{
	for (int i = 0; i < getNumberOfVertices(); i+=3)
	{
		vec3 p1(mVertices[i * 8 + 0],mVertices[i * 8 + 1],mVertices[i * 8 + 2]);
		vec3 p2(mVertices[(i +1) * 8 + 0],mVertices[(i +1) * 8 + 1],mVertices[(i +1) * 8 + 2]);
		vec3 p3(mVertices[(i +2) * 8 + 0],mVertices[(i +2) * 8 + 1],mVertices[(i +3) * 8 + 2]);

		vec3 normal = mathUtil::calculateNormal(p1, p2, p3);

		
		mVertices[i * 8 + 3] = mVertices[(i +1) * 8 + 3] = mVertices[(i +2) * 8 + 3] = normal.x;
		mVertices[i * 8 + 4] = mVertices[(i +1) * 8 + 4] = mVertices[(i +2) * 8 + 4] = normal.y;
		mVertices[i * 8 + 5] = mVertices[(i +1) * 8 + 5] = mVertices[(i +2) * 8 + 5] = normal.z;

	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::setReferenceId(int id)
{
	mReferenceId = id;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::setReferenceMesh(mesh* m)
{
	mReferenceMesh = m;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
mesh* mesh::getReferenceMesh()
{
	return mReferenceMesh;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int mesh::getReferenceId()
{
	return mReferenceId;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::releaseTextures()
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}

	if (mTextures[0] != NULL)
		mTextures[0]->release();
	if (mTextures[1] != NULL)
		mTextures[1]->release();
	if (mTextures[2] != NULL)
		mTextures[2]->release();
	if (mTextures[3] != NULL)
		mTextures[3]->release();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::restoreTextures()
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}

	for (int i = 0; i < MAX_TEXTURE_COUNT; i++)
	{
		if (mTextureCount >= i + 1 && !mTextureOverrided[i])
		{
			mTextures[i] = fileManager::loadTexture(getTextureName(i).c_str(), mTextureWraps[i], mPointSamplings[i]);
		}
	}
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::releaseVertexBuffers()
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}
	glDeleteBuffers(1, &mVertexBufferObject);
	if (mIndexed)
	{
		glDeleteBuffers(1, &mIndexBufferObject);
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::releaseVertices()
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}
	delete [] mVertices;
	if (mIndexed)
	{
		delete [] mIndices;
	}

	if (mSkinned)
	{
		delete [] mBoneIndices;
		delete [] mBoneWeights;
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::setStaticFlag(bool val)
{
	mStatic = val;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool mesh::getStaticFlag()
{
	return mStatic;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::activateProgram()
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}
	//if (shaderDB::getLastUsedProgram() != mProgramObject)
	{

		glUseProgram(getProgram());
		glUtil::checkGlError("glUseProgram");

		shaderDB::setLastUsedProgram(mProgramObject);
		mProgramChanged = true;
	}
	/*else
	{
		mProgramChanged = false;
	}*/

	mProgramActivated = true;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::deactivateTexture(int channel, bool cubeMap)
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}

	if (cubeMap)
	{
		if (channel == 0)
		{
			glActiveTexture(GL_TEXTURE0);
			glUniform1i(mTextureLocation[0], 0);
			glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
		}
		else if (channel == 1)
		{
			glActiveTexture(GL_TEXTURE1);
			glUniform1i(mTextureLocation[1], 1);
			glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
		}
		else if (channel == 2)
		{
			glActiveTexture(GL_TEXTURE2);
			glUniform1i(mTextureLocation[2], 2);
			glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
		}
		else if (channel == 3)
		{
			glActiveTexture(GL_TEXTURE3);
			glUniform1i(mTextureLocation[3], 3);
			glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
		}
		else if (channel == 4)
		{
			glActiveTexture(GL_TEXTURE4);
			glUniform1i(mTextureLocation[4], 4);
			glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
		}
		else if (channel == 5)
		{
			glActiveTexture(GL_TEXTURE5);
			glUniform1i(mTextureLocation[5], 5);
			glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
		}
		else if (channel == 6)
		{
			glActiveTexture(GL_TEXTURE6);
			glUniform1i(mTextureLocation[6], 6);
			glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
		}
		else if (channel == 7)
		{
			glActiveTexture(GL_TEXTURE7);
			glUniform1i(mTextureLocation[7], 7);
			glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
		}
		glUtil::checkGlError("glBindTexture");
	}
	else
	{
		if (channel == 0)
		{
			glActiveTexture(GL_TEXTURE0);
			glUniform1i(mTextureLocation[0], 0);
			glBindTexture(GL_TEXTURE_2D, 0);
		}
		else if (channel == 1)
		{
			glActiveTexture(GL_TEXTURE1);
			glUniform1i(mTextureLocation[1], 1);
			glBindTexture(GL_TEXTURE_2D, 0);
		}
		else if (channel == 2)
		{
			glActiveTexture(GL_TEXTURE2);
			glUniform1i(mTextureLocation[2], 2);
			glBindTexture(GL_TEXTURE_2D, 0);
		}
		else if (channel == 3)
		{
			glActiveTexture(GL_TEXTURE3);
			glUniform1i(mTextureLocation[3], 3);
			glBindTexture(GL_TEXTURE_2D, 0);
		}
		else if (channel == 4)
		{
			glActiveTexture(GL_TEXTURE4);
			glUniform1i(mTextureLocation[4], 4);
			glBindTexture(GL_TEXTURE_2D, 0);
		}
		else if (channel == 5)
		{
			glActiveTexture(GL_TEXTURE5);
			glUniform1i(mTextureLocation[5], 5);
			glBindTexture(GL_TEXTURE_2D, 0);
		}
		else if (channel == 6)
		{
			glActiveTexture(GL_TEXTURE6);
			glUniform1i(mTextureLocation[6], 6);
			glBindTexture(GL_TEXTURE_2D, 0);
		}
		else if (channel == 7)
		{
			glActiveTexture(GL_TEXTURE7);
			glUniform1i(mTextureLocation[7], 7);
			glBindTexture(GL_TEXTURE_2D, 0);
		}
		glUtil::checkGlError("glBindTexture");
		
	}

}

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::activateTexture(int channel, GLuint textureId, bool cubeMap)
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}
	if (cubeMap)
	{
		if (channel == 0)
		{
			glActiveTexture(GL_TEXTURE0);
			glUniform1i(mTextureLocation[0], 0);
			glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);
		}
		else if (channel == 1)
		{
			glActiveTexture(GL_TEXTURE1);
			glUniform1i(mTextureLocation[1], 1);
			glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);
		}
		else if (channel == 2)
		{
			glActiveTexture(GL_TEXTURE2);
			glUniform1i(mTextureLocation[2], 2);
			glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);
		}
		else if (channel == 3)
		{
			glActiveTexture(GL_TEXTURE3);
			glUniform1i(mTextureLocation[3], 3);
			glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);
		}
		else if (channel == 4)
		{
			glActiveTexture(GL_TEXTURE4);
			glUniform1i(mTextureLocation[4], 4);
			glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);
		}
		else if (channel == 5)
		{
			glActiveTexture(GL_TEXTURE5);
			glUniform1i(mTextureLocation[5], 5);
			glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);
		}
		else if (channel == 6)
		{
			glActiveTexture(GL_TEXTURE6);
			glUniform1i(mTextureLocation[6], 6);
			glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);
		}
		else if (channel == 7)
		{
			glActiveTexture(GL_TEXTURE7);
			glUniform1i(mTextureLocation[7], 7);
			glBindTexture(GL_TEXTURE_CUBE_MAP, textureId);
		}
		glUtil::checkGlError("glBindTexture");
	}
	else
	{
		if (channel == 0)
		{

			glActiveTexture(GL_TEXTURE0);
			glUniform1i(mTextureLocation[0], 0);
			glBindTexture(GL_TEXTURE_2D, textureId);

			mProgramObject->mLastUsedDiffuseTextureID = textureId;

		}
		else if (channel == 1)
		{
			glActiveTexture(GL_TEXTURE1);
			glUniform1i(mTextureLocation[1], 1);
			glBindTexture(GL_TEXTURE_2D, textureId);
		}
		else if (channel == 2)
		{
			glActiveTexture(GL_TEXTURE2);
			glUniform1i(mTextureLocation[2], 2);
			glBindTexture(GL_TEXTURE_2D, textureId);
		}
		else if (channel == 3)
		{
			glActiveTexture(GL_TEXTURE3);
			glUniform1i(mTextureLocation[3], 3);
			glBindTexture(GL_TEXTURE_2D, textureId);
		}
		else if (channel == 4)
		{
			glActiveTexture(GL_TEXTURE4);
			glUniform1i(mTextureLocation[4], 4);
			glBindTexture(GL_TEXTURE_2D, textureId);
		}
		else if (channel == 5)
		{
			glActiveTexture(GL_TEXTURE5);
			glUniform1i(mTextureLocation[5], 5);
			glBindTexture(GL_TEXTURE_2D, textureId);
		}
		else if (channel == 6)
		{
			glActiveTexture(GL_TEXTURE6);
			glUniform1i(mTextureLocation[6], 6);
			glBindTexture(GL_TEXTURE_2D, textureId);
		}
		else if (channel == 7)
		{
			glActiveTexture(GL_TEXTURE7);
			glUniform1i(mTextureLocation[7], 7);
			glBindTexture(GL_TEXTURE_2D, textureId);
		}
		glUtil::checkGlError("glBindTexture");
	}

}

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::createGPUdatas()
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}

	glGenBuffers(1, &mVertexBufferObject);
	glBindBuffer(GL_ARRAY_BUFFER, mVertexBufferObject);
	if (mSkinned)
	{
		glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * getNumberOfVertices() * 16, mSkinnedVertices, GL_STATIC_DRAW);			
	}
	else if (mUseTangentSpace)
	{
		glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * getNumberOfVertices() * 14, mTangentVertices, GL_STATIC_DRAW);			
	}
	else
	{
		glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * getNumberOfVertices() * 8, mVertices, GL_STATIC_DRAW);		
	}
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	if (mIndexed)
	{
		glGenBuffers(1, &mIndexBufferObject);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mIndexBufferObject);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(GLushort) * getNumberOfFaces() * 3, mIndices, GL_STATIC_DRAW);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	}




	if (mProgram == 0)
	{
		if (mVertexSource.length() > 1 && mFragmentSource.length() > 1)
		{
			mProgram = shaderDB::createProgram(mVertexSource.c_str(), mFragmentSource.c_str(), mAttributeCount)->mProgramId;
		}
		else
		{
			if (mSkinned)
				mProgram = shaderDB::createProgram(shaders::mVertexShaderSkinned, shaders::mFragmentShader, 5)->mProgramId;
			else if (!mLightingEnable)
				mProgram = shaderDB::createProgram(shaders::mVertexShader, shaders::mFragmentShaderNoLight, 3)->mProgramId;
			else
			{
				if (mReceiveShadow && renderer::getInstance()->mRenderShadows)
				{
					mTextureCount = 2;
					mProgram = shaderDB::createProgram(shaders::mVertexShaderReceiveShadow, shaders::mFragmentShaderReceiveShadow, 3)->mProgramId;
				}
				else
					mProgram = shaderDB::createProgram(shaders::mVertexShader, shaders::mFragmentShader, 3)->mProgramId;
			}
		}
	}

	if (mProgram == 0)
	{
		return;
	}

	setProgramObject(shaderDB::getProgramById(mProgram));


	
	
	for (int i = 0; i < MAX_TEXTURE_COUNT; i++)
	{
		if (mTextureCount >= i + 1 && !mTextureOverrided[i])
		{
			mTextures[i] = fileManager::loadTexture(getTextureName(i).c_str(), mTextureWraps[i], mPointSamplings[i]);
		}
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::setProgramObject(program* pr) 
{
	mProgramObject = pr;
	mProgram = mProgramObject->mProgramId;

	if (mSkinned)
	{
		//muBoneMatrixHandle = glGetUniformLocation(mProgram, "uBMatrix[0]");

		maQuatsHandle = glGetUniformLocation(mProgram, "uQuats[0]");
		maPosesHandle = glGetUniformLocation(mProgram, "uPoses[0]");
	}


	muMVPMatrixHandle = glGetUniformLocation(mProgram, "uMVPMatrix");
	glUtil::checkGlError("glGetUniformLocation uMVPMatrix");

	muMMatrixHandle = glGetUniformLocation(mProgram, "uMMatrix");
	glUtil::checkGlError("glGetUniformLocation uMMatrix");

	mLightDirUniform  = glGetUniformLocation(mProgram, "uLightDir");

	mAmbientUniform  = glGetUniformLocation(mProgram, "uAmbient");

	mLightColorUniform = glGetUniformLocation(mProgram, "uLightColor");

	if (mReceiveShadow)
	{
		muLVPMatrix = glGetUniformLocation(mProgram, "uLVPMatrix");
	}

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
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::update(float deltaTime)
{


	if (mSkinned && getAnimationState() == PLAY && getParent() != NULL && getParent()->getAnimation(getActiveAnimationId()) != NULL)
	{
		advanceAnimation(deltaTime);

		if(getAnimationTime() < 0.0)
		{
			//LOGE("BAD ANIM TIME MESH : %f", getAnimationTime());
			setAnimationTime(0.0f);
		}

		getParent()->getAnimation(getActiveAnimationId())->computeActiveTransforms(getAnimationTime());

	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::renderShadow(camera* cam, vec3 lightDir)
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}

#ifndef DISABLE_SHADOWMAP
	mMVPMatrix = renderer::getInstance()->mShadowMap->mLightView * getGlobalTransform() ;
	mMVPMatrix = renderer::getInstance()->mShadowMap->mLightProj * mMVPMatrix;


	glDisable( GL_DEPTH_TEST );


	if (mSkinned)
	{
		glUseProgram(renderer::getInstance()->mShadowMap->mProgramObjectSkinned->mProgramId);

		glBindBuffer(GL_ARRAY_BUFFER, mVertexBufferObject);

		glVertexAttribPointer(renderer::getInstance()->mShadowMap->mProgramObjectSkinned->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 64, (void*)0);
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(renderer::getInstance()->mShadowMap->mProgramObjectSkinned->maPositionHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");

		glVertexAttribPointer(renderer::getInstance()->mShadowMap->mProgramObjectSkinned->maBoneIndicesHandle, 4, GL_FLOAT, GL_FALSE, 64, (void*)32);
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(renderer::getInstance()->mShadowMap->mProgramObjectSkinned->maBoneIndicesHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");

		glVertexAttribPointer(renderer::getInstance()->mShadowMap->mProgramObjectSkinned->maBoneWeightsHandle, 4, GL_FLOAT, GL_FALSE, 64, (void*)48);
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(renderer::getInstance()->mShadowMap->mProgramObjectSkinned->maBoneWeightsHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");

		if (getParent() != NULL)
		{			

			glUniformMatrix3fv(renderer::getInstance()->mShadowMap->maQuatsHandle,
				getParent()->getAnimation(getActiveAnimationId())->getNumberOfTransforms(),
				false,
				getParent()->getAnimation(getActiveAnimationId())->mQuats);

			glUniform3fv(renderer::getInstance()->mShadowMap->maPosesHandle,
				getParent()->getAnimation(getActiveAnimationId())->getNumberOfTransforms(),
				getParent()->getAnimation(getActiveAnimationId())->mPositions);

		}

		glUniformMatrix4fv(renderer::getInstance()->mShadowMap->muMVPMatrixHandleSkinned, 1, GL_FALSE, mMVPMatrix.m);
		glUtil::checkGlError("glUniformMatrix4fv");
	}
	else
	{
		glUseProgram(renderer::getInstance()->mShadowMap->mProgramObject->mProgramId);

		glBindBuffer(GL_ARRAY_BUFFER, mVertexBufferObject);
		if (mUseTangentSpace)
			glVertexAttribPointer(renderer::getInstance()->mShadowMap->mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 56, (void*)0);
		else
			glVertexAttribPointer(renderer::getInstance()->mShadowMap->mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 32, (void*)0);
		glEnableVertexAttribArray(renderer::getInstance()->mShadowMap->mProgramObject->maPositionHandle);

		glUniformMatrix4fv(renderer::getInstance()->mShadowMap->muMVPMatrixHandle, 1, GL_FALSE, mMVPMatrix.m);
		glUtil::checkGlError("glUniformMatrix4fv");
	}




	if (!mIndexed)
	{
		glDrawArrays(GL_TRIANGLES, 0, getNumberOfVertices());
	}
	else
	{
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mIndexBufferObject);
		glDrawElements(GL_TRIANGLES, getNumberOfFaces() * 3, GL_UNSIGNED_SHORT, (void*)0);
	}
	glUtil::checkGlError("glDrawArrays");

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	if (mIndexed)
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	glEnable( GL_DEPTH_TEST );

#endif
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::setupRender(camera* cam, vec3 lightDir, float ambient, vec3 lightColor)
{


	if(mProgramObject == NULL)
	{
		//LOGE("not valid program");
		return;
	}
	if (getNumberOfVertices() <= 0)
		return;


	bool manageShadows = false;
	if (!mProgramActivated)
	{
		activateProgram();
	}
	if (mReceiveShadow && renderer::getInstance()->mRenderShadows)
	{
		manageShadows = true;
	}


	if (mTwoSided)
	{
		glDisable( GL_CULL_FACE );
	}
	else
	{
		glEnable( GL_CULL_FACE );
	}

	if (mTransparent)
	{
		glEnable(GL_BLEND);

		if (mBlendType == 0)
		{
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		}
		if (mBlendType == 1)
		{
			glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		}
	}
	else
	{
		glDisable( GL_BLEND );
	}

	if(mDisableDepth)
		glDisable( GL_DEPTH_TEST );



	if (mLightDirUniform >= 0)
	{
		glUniform3f(mLightDirUniform, lightDir.x, lightDir.y, lightDir.z);
		glUtil::checkGlError("glUniform3f");
	}

	if (mLightColorUniform >= 0)
	{
		glUniform3f(mLightColorUniform, lightColor.x, lightColor.y, lightColor.z);
		glUtil::checkGlError("glUniform3f");
	}
	
	if (mAmbientUniform >= 0)
	{
		glUniform1f(mAmbientUniform, ambient);
		glUtil::checkGlError("glUniform1f");
	}

	if (!mTextureOverrided[0])
	{
		//if (mProgramObject->mLastUsedDiffuseTextureID != mTextures[0]->getTextureID() || mProgramChanged)
		{
			glActiveTexture(GL_TEXTURE0);
			glUniform1i(mTextureLocation[0], 0);
			glUtil::checkGlError("glUniform1i");
			glBindTexture(GL_TEXTURE_2D, mTextures[0]->getTextureID());
			glUtil::checkGlError("glBindTexture");
			mProgramObject->mLastUsedDiffuseTextureID = mTextures[0]->getTextureID();
		}

	}
	if (manageShadows)
	{
#ifndef DISABLE_SHADOWMAP
		matrix m = renderer::getInstance()->mShadowMap->mLightProj * renderer::getInstance()->mShadowMap->mLightView;
		glUniformMatrix4fv(muLVPMatrix, 1, GL_FALSE, m.m);
		if (mTextureOverrided[1])
		{
			glActiveTexture(GL_TEXTURE1);
			glUniform1i(mTextureLocation[1], 1);
			glBindTexture(GL_TEXTURE_2D, renderer::getInstance()->mShadowMap->mShadowMapTextureID);
			glUtil::checkGlError("glBindTexture");
		}
		else if (mTextureCount >= 2)
		{
			glActiveTexture(GL_TEXTURE1);
			glUniform1i(mTextureLocation[1], 1);
			glUtil::checkGlError("glUniform1i");
			glBindTexture(GL_TEXTURE_2D, mTextures[1]->getTextureID());
			glUtil::checkGlError("glBindTexture");		
		}
#endif
		for (int i = 2; i < MAX_TEXTURE_COUNT; i++)
		{
			if (mTextureCount >= i + 1 && !mTextureOverrided[i])
			{
				glActiveTexture(GL_TEXTURE0 + i);
				glUniform1i(mTextureLocation[i], i);
				glUtil::checkGlError("glUniform1i");
				glBindTexture(GL_TEXTURE_2D, mTextures[i]->getTextureID());
				glUtil::checkGlError("glBindTexture");
			}
		}


	}
	else
	{
		for (int i = 1; i < MAX_TEXTURE_COUNT; i++)
		{
			if (mTextureCount >= i + 1 && !mTextureOverrided[i])
			{
				glActiveTexture(GL_TEXTURE0 + i);
				glUniform1i(mTextureLocation[i], i);
				glUtil::checkGlError("glUniform1i");
				glBindTexture(GL_TEXTURE_2D, mTextures[i]->getTextureID());
				glUtil::checkGlError("glBindTexture");
			}
		}
	}


	glBindBuffer(GL_ARRAY_BUFFER, mVertexBufferObject);
	glUtil::checkGlError("GL_ARRAY_BUFFER");




	if (mSkinned)
	{
		glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 64, (void*)0);
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maPositionHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");

		glVertexAttribPointer(mProgramObject->maNormalHandle, 3, GL_FLOAT, GL_FALSE, 64, (void*)12 );
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maNormalHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");
		
		glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 64, (void*)24 );
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maTextureHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");

		glVertexAttribPointer(mProgramObject->maBoneIndicesHandle, 4, GL_FLOAT, GL_FALSE, 64, (void*)32);
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maBoneIndicesHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");

		glVertexAttribPointer(mProgramObject->maBoneWeightsHandle, 4, GL_FLOAT, GL_FALSE, 64, (void*)48);
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maBoneWeightsHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");

		if (getParent() != NULL)
		{
			getParent()->getAnimation(getActiveAnimationId())->calculateQuats();

			glUniformMatrix3fv(maQuatsHandle,
				getParent()->getAnimation(getActiveAnimationId())->getNumberOfTransforms(),
				false,
				getParent()->getAnimation(getActiveAnimationId())->mQuats);

			glUniform3fv(maPosesHandle,
				getParent()->getAnimation(getActiveAnimationId())->getNumberOfTransforms(),
				getParent()->getAnimation(getActiveAnimationId())->mPositions);

		}
	}
	else if (mUseTangentSpace)
	{
		glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 56, (void*)0);
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maPositionHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");

		glVertexAttribPointer(mProgramObject->maNormalHandle, 3, GL_FLOAT, GL_FALSE, 56, (void*)12 );
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maNormalHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");
		
		glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 56, (void*)24 );
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maTextureHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");

		glVertexAttribPointer(mProgramObject->maTangentHandle, 3, GL_FLOAT, GL_FALSE, 56, (void*)32);
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maTangentHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");

		glVertexAttribPointer(mProgramObject->maBiNormalHandle, 3, GL_FLOAT, GL_FALSE, 56, (void*)44);
		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maBiNormalHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");
	}
	else
	{
			glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 32, (void*)0);
			glUtil::checkGlError("glVertexAttribPointer");
			glEnableVertexAttribArray(mProgramObject->maPositionHandle);
			glUtil::checkGlError("glEnableVertexAttribArray");

			if (mProgramObject->maNormalHandle >= 0 && mProgramObject->maNormalHandle <= 10)
			{
				glVertexAttribPointer(mProgramObject->maNormalHandle, 3, GL_FLOAT, GL_FALSE, 32, (void*)12 );
				glUtil::checkGlError("glVertexAttribPointer");
				glEnableVertexAttribArray(mProgramObject->maNormalHandle);
				glUtil::checkGlError("glEnableVertexAttribArray");
			}


			glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 32, (void*)24 );
			glUtil::checkGlError("glVertexAttribPointer");
			glEnableVertexAttribArray(mProgramObject->maTextureHandle);
			glUtil::checkGlError("glEnableVertexAttribArray");
	}

	if (mIndexed)
	{
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mIndexBufferObject);
		glUtil::checkGlError("GL_ELEMENT_ARRAY_BUFFER");
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::renderInstanced(camera* cam, vec3 lightDir, float ambient, vec3 lightColor, std::vector<matrix> mats)
{


	setupRender(cam, lightDir, ambient, lightColor);

	for (int i = 0; i < mats.size(); i++)
	{


		glUniformMatrix4fv(muMMatrixHandle, 1, false, mats[i].m);
		glUtil::checkGlError("glUniformMatrix4fv");
		mMVPMatrix = cam->getViewMatrix() * mats[i] ;
		mMVPMatrix = cam->getProjectionMatrix() * mMVPMatrix;
		glUniformMatrix4fv(muMVPMatrixHandle, 1, GL_FALSE, mMVPMatrix.m);
		glUtil::checkGlError("glUniformMatrix4fv");


		if (!mIndexed)
		{
			glDrawArrays(GL_TRIANGLES, 0, getNumberOfVertices());
			glUtil::checkGlError("glDrawArrays");
		}
		else
		{
			glDrawElements(GL_TRIANGLES, getNumberOfFaces() * 3, GL_UNSIGNED_SHORT, (void*)0);
			glUtil::checkGlError("glDrawElements");
		}


	}

	clearRenderState();



}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::render(camera* cam, vec3 lightDir, float ambient, vec3 lightColor)
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}

	setupRender(cam, lightDir, ambient, lightColor);

	glUniformMatrix4fv(muMMatrixHandle, 1, GL_FALSE, getGlobalTransform().m);
	glUtil::checkGlError("glUniformMatrix4fv");
	mMVPMatrix = cam->getViewMatrix() * getGlobalTransform() ;
	mMVPMatrix = cam->getProjectionMatrix() * mMVPMatrix;
	glUniformMatrix4fv(muMVPMatrixHandle, 1, GL_FALSE, mMVPMatrix.m);
	glUtil::checkGlError("glUniformMatrix4fv");

	if (!mIndexed)
	{
		glDrawArrays(GL_TRIANGLES, 0, getNumberOfVertices());
		glUtil::checkGlError("glDrawArrays");
	}
	else
	{
		glDrawElements(GL_TRIANGLES, getNumberOfFaces() * 3, GL_UNSIGNED_SHORT, (void*)0);
		glUtil::checkGlError("glDrawElements");
	}
	

	clearRenderState();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::clearRenderState()
{
	glEnable( GL_DEPTH_TEST );

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	if (mIndexed)
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	if (/*manageShadows*/mReceiveShadow && renderer::getInstance()->mRenderShadows)
	{
		glActiveTexture(GL_TEXTURE1);
		glUniform1i(mTextureLocation[1], 1);
		glBindTexture(GL_TEXTURE_2D, 0);
	}

	if (mTextureCount >= 2 && !mTextureOverrided[1])
	{
		glActiveTexture(GL_TEXTURE1);
		glUniform1i(mTextureLocation[1], 1);
		glBindTexture(GL_TEXTURE_2D,0);
	}

	if (mTextureCount >= 3 && !mTextureOverrided[2])
	{
		glActiveTexture(GL_TEXTURE2);
		glUniform1i(mTextureLocation[2], 2);
		glBindTexture(GL_TEXTURE_2D,0);
	}


	mProgramActivated = false;

	//shaderDB::setLastUsedProgram(NULL);
	//mProgramObject->mLastUsedDiffuseTextureID = -1;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int mesh::getPhysicalDefinition()
{
	return mPhysicalDefinition;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::setPhysicalDefinition(int physicalDefinition)
{
	mPhysicalDefinition = physicalDefinition;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
vec3 mesh::getPositionOfVertex(int vertIndex)
{
	vec3 out;
	out.set(0,0,0);
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return out;
	}


	if (!mSkinned)
		return out;

	animationSet* anSet = getParent()->getAnimation(getActiveAnimationId());

	GLfloat* vertices = mVertices;
	GLfloat* boneWeights = getBoneWeights();
	GLfloat* boneIndices = getBoneIndices();
	GLfloat* activeTransforms = anSet->getActiveTransforms();

	int i = vertIndex;
	{
		vec3 p1;


		p1.x = vertices[(i + 0) * 8 + 0];
		p1.y = vertices[(i + 0) * 8 + 1];
		p1.z = vertices[(i + 0) * 8 + 2];


		vec4 boneIndex1;
		vec4 boneWeight1;

		boneIndex1.x = boneIndices[(i + 0) * 4 + 0];
		boneIndex1.y = boneIndices[(i + 0) * 4 + 1];
		boneIndex1.z = boneIndices[(i + 0) * 4 + 2];
		boneIndex1.w = boneIndices[(i + 0) * 4 + 3];


		boneWeight1.x = boneWeights[(i + 0) * 4 + 0];
		boneWeight1.y = boneWeights[(i + 0) * 4 + 1];
		boneWeight1.z = boneWeights[(i + 0) * 4 + 2];
		boneWeight1.w = boneWeights[(i + 0) * 4 + 3];


		matrix mat1;

		for (int l = 0; l < 16; l++)
		{
			mat1.m[l] = ( (boneWeight1.x * activeTransforms[int(boneIndex1.x + 0.5) * 16 + l]) +
				(boneWeight1.y * activeTransforms[int(boneIndex1.y + 0.5) * 16 + l]) +
				(boneWeight1.z * activeTransforms[int(boneIndex1.z + 0.5) * 16 + l]) +
				(boneWeight1.w * activeTransforms[int(boneIndex1.w + 0.5) * 16 + l]) );

		}

		mat1 = getGlobalTransform() * mat1;

		out = mathUtil::transformVec3(p1, mat1);

	}

	return out;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void mesh::applytransformToVertices()
{
	// has no gpu data owner
	if (mReferenceId != -1 && mReferenceId != getId())
	{
		return;
	}

	matrix mat = getGlobalTransform();

	vec3 mMaxCoordinates;
	mMaxCoordinates.x = mMaxCoordinates.y = mMaxCoordinates.z = -10000000.0f;
	vec3 mMinCoordinates;
	mMinCoordinates.x = mMinCoordinates.y = mMinCoordinates.z = 10000000.0f;


	GLfloat* vertices = mVertices;


	for (int j = 0; j < getNumberOfVertices(); j ++)
	{
		// TODO : rotation
		vec3 vert;
		vec4 normal;


		vert.x = vertices[(j) * 8 + 0];
		vert.y = vertices[(j) * 8 + 1];
		vert.z = vertices[(j) * 8 + 2];

		normal.x = vertices[(j) * 8 + 3];
		normal.y = vertices[(j) * 8 + 4];
		normal.z = vertices[(j) * 8 + 5];

		vert = mathUtil::transformVec3(vert, mat);
		normal.w = 0.0;
		normal = mathUtil::transformVec4(normal, mat);

		mMaxCoordinates.x = vert.x > mMaxCoordinates.x ? vert.x : mMaxCoordinates.x;
		mMinCoordinates.x = vert.x < mMinCoordinates.x ? vert.x : mMinCoordinates.x;
		mMaxCoordinates.y = vert.y > mMaxCoordinates.y ? vert.y : mMaxCoordinates.y;
		mMinCoordinates.y = vert.y < mMinCoordinates.y ? vert.y : mMinCoordinates.y;
		mMaxCoordinates.z = vert.z > mMaxCoordinates.z ? vert.z : mMaxCoordinates.z;
		mMinCoordinates.z = vert.z < mMinCoordinates.z ? vert.z : mMinCoordinates.z;

		vertices[(j) * 8 + 0] = vert.x;
		vertices[(j) * 8 + 1] = vert.y;
		vertices[(j) * 8 + 2] = vert.z;

		vertices[(j) * 8 + 3] = normal.x;
		vertices[(j) * 8 + 4] = normal.y;
		vertices[(j) * 8 + 5] = normal.z;


	}

	mBoundingSphere.mPosition.x = 0.5f * (mMaxCoordinates.x + mMinCoordinates.x);
	mBoundingSphere.mPosition.y = 0.5f * (mMaxCoordinates.y + mMinCoordinates.y);
	mBoundingSphere.mPosition.z = 0.5f * (mMaxCoordinates.z + mMinCoordinates.z);

	mBoundingBox.mPosition.x = 0.5f * (mMaxCoordinates.x + mMinCoordinates.x);
	mBoundingBox.mPosition.y = 0.5f * (mMaxCoordinates.y + mMinCoordinates.y);
	mBoundingBox.mPosition.z = 0.5f * (mMaxCoordinates.z + mMinCoordinates.z);

	mBoundingBox.mWidth = mMaxCoordinates.x - mMinCoordinates.x;
	mBoundingBox.mHeight = mMaxCoordinates.y - mMinCoordinates.y;
	mBoundingBox.mLength = mMaxCoordinates.z - mMinCoordinates.z;

	mTransform.makeIdentity();
}

