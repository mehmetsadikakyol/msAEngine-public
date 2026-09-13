#include "glUtil.h"



void glUtil::printGLString(const char *name, GLenum s) 
{
#ifdef DISABLE_LOGS
	return;
#endif

#ifdef IS_ANDROID
    const char *v = (const char *) glGetString(s);
    LOGI("GL %s = %s\n", name, v);
    
#endif

}


void glUtil::checkGlError(const char* op)
{
#ifdef DISABLE_LOGS
	return;
#endif

#ifdef IS_ANDROID
    for (GLint error = glGetError(); error; error
         = glGetError())
    {
      //  LOGI("after %s() glError (0x%x)\n", op, error);
    }

#endif

#ifdef IS_PC
	for (GLint error = glGetError(); error; error
		= glGetError())
	{
		  LOGE("after %s() glError (0x%x)\n", op, error);
	}

#endif
}


#if defined (IS_PC)
void LOGE(const char* fmt, ...)
{
#ifdef DISABLE_LOGS
	return;
#endif


//#ifdef _DEBUG
	va_list va;
	va_start(va, fmt);

#ifdef _MSC_VER
	static char buf[256];
	vsprintf(buf, fmt, va);
	OutputDebugStringA(buf);
	OutputDebugStringA("\n");
#else
	vprintf(fmt, va);
#endif
	va_end(va);
//#endif
}
#endif
