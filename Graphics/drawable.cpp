

#include "drawable.h"

drawable::drawable()
{
 	mTwoSided = false;
	mTransparent = false;
	setNumberOfVertices(0);
	setNumberOfFaces(0);
	mLightingEnable = true;
	mDisableDepth = false;
	mUseTangentSpace = false;

	mIndices = NULL;
	mVertices = NULL;
	mProgramObject = NULL;
	mBoneWeights = NULL;
	mBoneIndices = NULL;
	mSkinnedVertices = NULL;

	mRenderTecnique = 1;
	mBlendType = 0;

	for (int i = 0 ; i < MAX_TEXTURE_COUNT; i++)
	{
		mTextures[i] = NULL;
		mTextureNames[i] = "";
		mTextureWraps[i] = true;
		mPointSamplings[i] = false;
	}


	mProgram = 0;

	mAttributeCount = 0;
}

drawable::~drawable()
{
}

void drawable::setProgramSource(std::string vertexSource,std::string fragmentSource, int attrCount)
{
	mVertexSource = vertexSource;
	mFragmentSource = fragmentSource;
	mAttributeCount = attrCount;

}

int drawable::getNumberOfFaces() 
{
	return mNumberOfFaces;
}

	
void drawable::setNumberOfFaces(int numberOfFaces) 
{
	mNumberOfFaces = numberOfFaces;
}

void drawable::activateProgram()
{
	glUseProgram(mProgram);	

}
	
int drawable::getNumberOfVertices() 
{
	return mNumberOfVertices;
}

	
void drawable::setNumberOfVertices(int numberOfVertices)
{
	mNumberOfVertices = numberOfVertices;
}

texture* drawable::getTexture(int index)
{
	return mTextures[index];
}

void drawable::setTexture(int index, texture* t)
{
	mTextures[index] = t;
}

std::string drawable::getTextureName(int index)
{
	return mTextureNames[index];
}

void drawable::setTextureName(int index, std::string textureName, bool wrap, bool pointsampling )
{
	mTextureNames[index] = textureName;
	mTextureWraps[index] = wrap;
	mPointSamplings[index] = pointsampling;
}



GLfloat* drawable::getVertices()
{
	return mVertices;
}


GLuint drawable::getProgram() 
{
	return mProgram;
}

void drawable::setProgramID(GLuint program) 
{
	mProgram = program;
}



GLfloat* drawable::getBoneIndices() 
{
	return mBoneIndices;
}

void drawable::setBoneIndices(GLfloat* boneIndices) 
{
	mBoneIndices = boneIndices;
}

GLfloat* drawable::getBoneWeights()
{
	return mBoneWeights;
}

void drawable::setBoneWeights(GLfloat* boneWeights) 
{
	mBoneWeights = boneWeights;
}



