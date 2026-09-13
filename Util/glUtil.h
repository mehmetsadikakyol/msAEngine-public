#pragma once

#include "definitions.h"

#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <android/log.h>

#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>


#define  LOG_TAG    "msA_Engine"

#ifndef DISABLE_LOGS
#define  LOGI(...)  __android_log_print(ANDROID_LOG_INFO,LOG_TAG,__VA_ARGS__)
#define  LOGE(...)  __android_log_print(ANDROID_LOG_ERROR,LOG_TAG,__VA_ARGS__)
#else
#define  LOGE(...)
#define  LOGI(...)
#endif

#endif

#ifdef IS_PC
#define GL_GLEXT_PROTOTYPES 1
#include <windows.h>

#include <gl/glew.h>


#include <gl/gl.h>
#include <gl/GLU.h>
void LOGE(const char* fmt, ...);
#endif




#ifdef IS_IOS
#define  LOGE(...)
#endif

class glUtil 
{
	
public:
	
	
	static void printGLString(const char *name, GLenum s); 


	static void checkGlError(const char* op);
	
};

 
