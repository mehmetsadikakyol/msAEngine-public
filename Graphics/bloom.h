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

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "../Util/glUtil.h"
#include "program.h"
#include "drawableSurface.h"

#define FILTER_COUNT 2


struct PHviewport
{
	GLint x;
	GLint y;
	GLsizei width;
	GLsizei height;
};

struct PHsurface
{
	GLsizei width;
	GLsizei height;
	struct PHviewport viewport;
	GLfloat clearColor[4];
	GLuint texture;
	GLuint depth;
	GLuint fbo;
};


class bloom {
	
	typedef enum {HORIZONTAL, VERTICAL} Direction;

public:

	bloom();
	
	void initHdrBuffers(int w, int h);

	void beginRender();

	void endRender();

	void blur(PHsurface *sources, PHsurface *dests, int count, Direction dir);
    
	void drawQuad(program* pr);

	void drawQuad(program* pr, GLuint texture);

	void testDrawTexture(GLuint texture);

	PHsurface scene;
	PHsurface pass0[FILTER_COUNT];
	PHsurface pass1[FILTER_COUNT];



private:
   
    program* blitProg;
	program* combineProg;
	program* filterProg;	
	program* hiPassProg;
	

	bool mInited;

	drawableSurface* mScreenSurface;
	
	GLint mDefaultFBO;
	int mWidth;
	int mHeight;

};


