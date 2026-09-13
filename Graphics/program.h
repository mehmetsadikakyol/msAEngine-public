#pragma once

#include "../Util/definitions.h"

#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif


#ifdef IS_PC
#define GL_GLEXT_PROTOTYPES 1
#include <windows.h>

#include <gl/glew.h>

#include <gl/gl.h>
#include <gl/GLU.h>

#endif

#include <string>


class program 
{
	
public:

	program();
	
	const char* mVertexString;
	const char* mPixelString;
	

	GLuint mProgramId;
	
	GLint mScreenFactorUniform;

	GLuint maPositionHandle;
	GLuint maNormalHandle;
	GLuint maTextureHandle;
	GLuint maBoneIndicesHandle;
	GLuint maBoneWeightsHandle;
	GLuint maTangentHandle;
	GLuint maBiNormalHandle;

	GLuint mLastUsedDiffuseTextureID;

};

