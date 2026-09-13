#include "shaderDB.h"
#include "renderer.h"
#include "../Util/fileManager.h"
#include <stdlib.h>





program* gLastUsedProgram;

std::vector<program*> mProgramList;

float gScreenFactor = 1.0;
float gBloomThreshold = 0.8;
bool gApplyBloomThreshold = true;


std::vector<GLint> mScreenFactorUniformList;



void shaderDB::clearProgramUsage()
{
	gLastUsedProgram = NULL;

	for (int i = 0; i < mProgramList.size(); i++)
	{
		mProgramList[i]->mLastUsedDiffuseTextureID = 0;
	}
}

program* shaderDB::getLastUsedProgram()
{
	return gLastUsedProgram;
}

void shaderDB::setLastUsedProgram(program* prg)
{
	gLastUsedProgram = prg;
}

GLuint shaderDB::loadShader(int shaderType, const char* source) 
{       
	GLuint shader = glCreateShader(shaderType);
	if (shader) {
		glShaderSource(shader, 1, &source, NULL);
		glCompileShader(shader);
		GLint compiled = 0;
		glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
		if (!compiled) {
			GLint infoLen = 0;
			glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLen);
			if (infoLen) {
				char* buf = (char*) malloc(infoLen);
				if (buf) {
					glGetShaderInfoLog(shader, infoLen, NULL, buf);
					//LOGE("Could not compile shader %d:\n%s\n",
					//        shaderType, buf);
					free(buf);
				}
				glDeleteShader(shader);
				shader = 0;
			}
		}
	}
	return shader;
}   

program* shaderDB::getProgramById(GLuint programId)
{
	// return cached program if avaible
	for (int i = 0; i < mProgramList.size(); i++)
	{
		if (programId == mProgramList[i]->mProgramId)
		{
			return  mProgramList[i];
		}
	}
	return NULL;
}
std::vector< std::pair<const char*, std::string> > gMiniCache;
std::string shaderDB::getPostEffectedSource(const char* source)
{

	for (int i = 0; i < gMiniCache.size(); i++)
		if (source == gMiniCache[i].first)
			return gMiniCache[i].second;

	int firstsourcelen = strlen(source);
	int secondsourcelen = strlen(shaders::mFragmentShaderPostEffects);
	std::string retsource(source);


	retsource[firstsourcelen - 2] = retsource[firstsourcelen - 1];

	retsource += shaders::mFragmentShaderPostEffects;


	gMiniCache.push_back(std::pair<const char*, std::string>(source, retsource));

	return retsource;
}

std::vector< std::pair<const char*, std::string> > gMiniCache2;
std::string shaderDB::getPostEffectedSource2(const char* source)
{
    
    for (int i = 0; i < gMiniCache2.size(); i++)
        if (source == gMiniCache2[i].first)
            return gMiniCache2[i].second;
    
    int firstsourcelen = strlen(source);
    int secondsourcelen = strlen(shaders::mFragmentShaderPostEffects2);
    std::string retsource(source);
    
    
    retsource[firstsourcelen - 2] = retsource[firstsourcelen - 1];
    
    retsource += shaders::mFragmentShaderPostEffects2;
    
    
    gMiniCache2.push_back(std::pair<const char*, std::string>(source, retsource));
    
    return retsource;
}

program* shaderDB::createProgram(const char* vertexSource, const char* fragmentSource, int attrCount, bool useGenericUniforms)
{      
	// return cached program if avaible
	for (int i = 0; i < mProgramList.size(); i++)
	{
		/*if (vertexSource == mProgramList[i]->mVertexString &&
		fragmentSource == mProgramList[i]->mPixelString)
		{
		return  mProgramList[i];
		}*/
		if (strcmp(vertexSource, mProgramList[i]->mVertexString) == 0 &&
			strcmp(fragmentSource, mProgramList[i]->mPixelString) == 0)
		{
			return  mProgramList[i];
		}
	}


	int vertexShader = loadShader(GL_VERTEX_SHADER, vertexSource);        
	if (vertexShader == 0) {
		LOGE("Could not load vertex shader:\n%s\n", vertexSource);
		return 0;        
	}        
	int pixelShader = loadShader(GL_FRAGMENT_SHADER, fragmentSource);        
	if (pixelShader == 0) {
		LOGE("Could not load fragment shader:\n%s\n", fragmentSource);
		return 0;        
	}        
	int programId = glCreateProgram();
	program* newProg = new program();
	if (programId != 0) 
	{
		glAttachShader(programId, vertexShader);            
		glUtil::checkGlError("glAttachShader");            
		glAttachShader(programId, pixelShader);            
		glUtil::checkGlError("glAttachShader");


		glLinkProgram(programId);            
		GLint linkStatus = GL_FALSE;            
		glGetProgramiv(programId, GL_LINK_STATUS, &linkStatus);            
		if (linkStatus != GL_TRUE) 
		{       
			GLint bufLength = 0;
			glGetProgramiv(programId, GL_INFO_LOG_LENGTH, &bufLength);
			if (bufLength) 
			{
				char* buf = (char*) malloc(bufLength);
				if (buf) 
				{
					glGetProgramInfoLog(programId, bufLength, NULL, buf);
					//LOGE("Could not link program:\n%s\n", buf);
					free(buf);
				}
			}
			glDeleteProgram(programId);                
			programId = 0;            
		}        
	}   


	newProg->mVertexString = vertexSource;
	newProg->mPixelString = fragmentSource;
	newProg->mProgramId = programId;

	mProgramList.push_back(newProg);

	GLint uni = -1;
	if (useGenericUniforms)
	{
		uni = glGetUniformLocation(programId, "uScreenFactor");
		mScreenFactorUniformList.push_back(uni);
	}
	else
	{
		mScreenFactorUniformList.push_back(uni);
	}

	glUseProgram(programId);
	glUtil::checkGlError("glUseProgram");
	if (useGenericUniforms)
	{
		glUniform1f(uni, shaderDB::getScreenFactor());
	}

	newProg->mScreenFactorUniform = uni;

	{
		//glBindAttribLocation(programId, newProg->maPositionHandle, "aPosition");
		newProg->maPositionHandle = glGetAttribLocation(programId, "aPosition");
		glUtil::checkGlError("glGetAttribLocation aPosition");

		if (attrCount > 1)
		{
			//glBindAttribLocation(programId, newProg->maTextureHandle, "aTextureCoord");
			newProg->maTextureHandle = glGetAttribLocation(programId, "aTextureCoord");
			glUtil::checkGlError("glGetAttribLocation aTextureCoord");
		}
		if (attrCount > 2)
		{
			newProg->maNormalHandle = glGetAttribLocation(programId, "aNormal");
			glUtil::checkGlError("glGetAttribLocation aNormal");
		}
		if (attrCount == 4)
		{
			newProg->maTangentHandle = glGetAttribLocation(programId, "aTangent");
			newProg->maBiNormalHandle = glGetAttribLocation(programId, "aBiNormal");
		}
		if (attrCount == 5)
		{
			newProg->maBoneIndicesHandle = glGetAttribLocation(programId, "aBoneIndices");
			newProg->maBoneWeightsHandle = glGetAttribLocation(programId, "aBoneWeights");
		}
	}


	return newProg;
}  


void shaderDB::clearCash() 
{      
	mProgramList.clear();
	mScreenFactorUniformList.clear();
}

void shaderDB::setScreenFactor(float factor, bool applyBloomThreshold)
{
	float bloomfactor = 1.0f;
	if (renderer::getInstance()->mBloomEnabled && applyBloomThreshold)
	{
		bloomfactor = gBloomThreshold;
	}

	for (int i = 0; i < mProgramList.size(); i++)
	{
		if (mScreenFactorUniformList[i] != -1)
		{
			glUseProgram(mProgramList[i]->mProgramId);
			glUtil::checkGlError("glUseProgram");
			glUniform1f(mScreenFactorUniformList[i], factor * bloomfactor);
		}
	}

	gScreenFactor = factor;
	gApplyBloomThreshold = applyBloomThreshold;
	setLastUsedProgram(NULL);
}

void shaderDB::refreshScreenFactor(program* pr)
{
	if (pr->mScreenFactorUniform != -1)
	{
		float bloomfactor = 1.0f;
		if (renderer::getInstance()->mBloomEnabled && gApplyBloomThreshold)
		{
			bloomfactor = gBloomThreshold;
		}

		glUniform1f(pr->mScreenFactorUniform, gScreenFactor * bloomfactor);

	}

}


float shaderDB::getScreenFactor()
{
	return gScreenFactor;
}
