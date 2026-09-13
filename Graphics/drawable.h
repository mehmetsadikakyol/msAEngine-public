#pragma once

#include "transformable.h"
#include "program.h"
#include "../Util/texture.h"



#define MAX_TEXTURE_COUNT 8

enum BlendType
{
	BlendType_INVERSE_ALPHA = 0,
	BlendType_ONE = 1,
};

class drawable
{

	
protected:

	texture* mTextures[MAX_TEXTURE_COUNT];
	std::string mTextureNames[MAX_TEXTURE_COUNT];
	bool mTextureWraps[MAX_TEXTURE_COUNT];
	bool mPointSamplings[MAX_TEXTURE_COUNT];

	GLfloat* mBoneIndices;
	GLfloat* mBoneWeights;

	std::string mFragmentSource;
	std::string mVertexSource;
	int mAttributeCount;

private:

	 
	int mNumberOfFaces;
	int mNumberOfVertices;

	
 
public:

	program* mProgramObject;

	int mRenderTecnique;
	
	bool mUseTangentSpace;
	bool mSkinned;
	bool mIndexed; 
	bool mTwoSided;
	bool mTransparent;
	bool mLightingEnable;     
	bool mDisableDepth;
	
	int mBlendType;

	virtual void activateProgram();

	void setProgramSource(std::string vertexSource,  std::string fragmentSource, int attrCount);
	
	GLfloat* getVertices();

	GLfloat* mVertices;
    GLushort* mIndices;
	GLfloat* mSkinnedVertices;
	GLfloat* mTangentVertices;
	GLfloat* mTangents;

	GLuint mProgram;  
	
	GLint mTextureLocation[MAX_TEXTURE_COUNT];

	GLuint muMVPMatrixHandle; 
	GLuint muMMatrixHandle; 
	GLuint muLVPMatrix;
	
	GLuint muBoneMatrixHandle;
	GLuint maQuatsHandle; 
	GLuint maPosesHandle;
    


	   
	drawable(); 
	
	virtual ~drawable();
	 
	int getNumberOfFaces();

	texture* getTexture(int index);
	
	void setTexture(int index, texture* t);

	void setNumberOfFaces(int numberOfFaces);

	
	int getNumberOfVertices();

	
	void setNumberOfVertices(int numberOfVertices);
	
	std::string getTextureName(int index);
	
	void setTextureName(int index, std::string textureName, bool wrap = true, bool pointsampling = false);


	GLuint getProgram();

	
	void setProgramID(GLuint program);

	
	GLfloat* getBoneIndices();
	

	void setBoneIndices(GLfloat* boneIndices);
	

	GLfloat* getBoneWeights();
	

	void setBoneWeights(GLfloat* boneWeights);


};



