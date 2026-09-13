
#include "bloom.h"
#include "shaderDB.h"
#include "../Engine/engine.h"
#include <sstream>



const PHsurface *boundSurface;



//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void phCheckFBO()
{
	char enums[][20] =
	{
		"attachment",         // GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT_EXT........... All framebuffer attachment points are 'framebuffer attachment complete'.
		"missing attachment", // GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT_EXT....There is at least one image attached to the framebuffer.
		"",                   //
		"dimensions",         // GL_FRAMEBUFFER_INCOMPLETE_DIMENSIONS_EXT............All attached images have the same width and height.
		"formats",            // GL_FRAMEBUFFER_INCOMPLETE_FORMATS_EXT...............All images attached to the attachment points COLOR_ATTACHMENT0_EXT through COLOR_ATTACHMENTn_EXT must have the same internal format.
		"draw buffer",        // GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER_EXT...........The value of FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE_EXT must not be NONE for any color attachment point(s) named by DRAW_BUFFERi.
		"read buffer",        // GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER_EXT...........If READ_BUFFER is not NONE, then the value of FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE_EXT must not be NONE for the color attachment point named by READ_BUFFER.
		"unsupported format"  // GL_FRAMEBUFFER_UNSUPPORTED_EXT......................The combination of internal formats of the attached images does not violate an implementation-dependent set of restrictions.
	};

	GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
	if (status == GL_FRAMEBUFFER_COMPLETE)
		return;

	status -= GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT;
	LOGE("incomplete framebuffer object due to %s", enums[status]);	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void phCheckError(const char *call)
{
	char enums[][20] =
	{
		"invalid enumeration", // GL_INVALID_ENUM
		"invalid value",       // GL_INVALID_VALUE
		"invalid operation",   // GL_INVALID_OPERATION
		"stack overflow",      // GL_STACK_OVERFLOW
		"stack underflow",     // GL_STACK_UNDERFLOW
		"out of memory"        // GL_OUT_OF_MEMORY
	};

	GLenum errcode = glGetError();
	if (errcode == GL_NO_ERROR)
		return;

	errcode -= GL_INVALID_ENUM;
	LOGE("OpenGL %s in '%s'", enums[errcode], call);	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void phCreateSurface(PHsurface *surface, GLboolean depth, GLboolean fp, GLboolean linear)
{
#ifdef IS_PC
	GLenum internalFormat = fp ? GL_RGBA16F_ARB : GL_RGBA;
	GLenum type = fp ? GL_HALF_FLOAT_ARB : GL_UNSIGNED_BYTE;
#else
	GLenum internalFormat = GL_RGBA; // TODO : ne yapacaz
	GLenum type = fp ? GL_HALF_FLOAT_OES : GL_UNSIGNED_BYTE;
#endif



	GLenum filter = linear ? GL_LINEAR : GL_NEAREST;
	
	// create a color texture
	glGenTextures(1, &surface->texture);
	glBindTexture(GL_TEXTURE_2D, surface->texture);
	glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, surface->width, surface->height, 0, GL_RGBA, type, 0);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glBindTexture(GL_TEXTURE_2D, 0);
	phCheckError("Creation of the color texture for the FBO");

	// create depth renderbuffer
	if (depth)
	{
		glGenRenderbuffers(1, &surface->depth);
		glBindRenderbuffer(GL_RENDERBUFFER, surface->depth);
#ifdef IS_PC
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, surface->width, surface->height);
#else
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24_OES, surface->width, surface->height);
#endif
		phCheckError("Creation of the depth renderbuffer for the FBO");
	}
	else
	{
		surface->depth = 0;
	}

	// create FBO itself
	glGenFramebuffers(1, &surface->fbo);
	glBindFramebuffer(GL_FRAMEBUFFER, surface->fbo);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, surface->texture, 0);
	if (depth)
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, surface->depth);
	phCheckFBO();
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	phCheckError("Creation of the FBO itself");
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void phBindSurface(const PHsurface *surface)
{
	glBindFramebuffer(GL_FRAMEBUFFER, surface->fbo);
	glViewport(surface->viewport.x, surface->viewport.y, surface->viewport.width, surface->viewport.height);	
	boundSurface = surface;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void phClearSurface()
{
	const PHsurface *surface = boundSurface;
	glClearColor(renderer::getInstance()->mClearColor[0], renderer::getInstance()->mClearColor[1], renderer::getInstance()->mClearColor[2], 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | (surface->depth ? GL_DEPTH_BUFFER_BIT : 0));
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bloom::bloom()
{
	mInited = false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void bloom::initHdrBuffers(int w, int h)
{
	mWidth = w;
	mHeight = h;

	mScreenSurface = new drawableSurface(0.0f, 0.0f, 1.0f, 1.0f, 0.5f);
	
	int p;
	GLsizei width;
	GLsizei height;


	// Compile shaders
	blitProg = shaderDB::createProgram(shaders::passv, shaders::blitf, 2);
	combineProg = shaderDB::createProgram(shaders::passv, shaders::combine5f, 2);
	if (mHeight >= 1536)
	{
		filterProg = shaderDB::createProgram(shaders::passv, shaders::row21f, 2);
		LOGE("Bloom filter size : 21X");
	}
	else if	(mHeight >= 1280)
	{
		filterProg = shaderDB::createProgram(shaders::passv, shaders::row17f, 2);
		LOGE("Bloom filter size : 17X");
	}
	else if	(mHeight >= 800/*900*/)
	{
		filterProg = shaderDB::createProgram(shaders::passv, shaders::row13f, 2);
		LOGE("Bloom filter size : 13X");
	}
	else if	(mHeight >= 480)
	{
		filterProg = shaderDB::createProgram(shaders::passv, shaders::row9f, 2);
		LOGE("Bloom filter size : 9X");
	}
	else //if	(mHeight < 480)
	{
		filterProg = shaderDB::createProgram(shaders::passv, shaders::row5f, 2);
		LOGE("Bloom filter size : 5X");
	}
	hiPassProg = shaderDB::createProgram(shaders::passv, shaders::hipassf, 2); 

	// Create 3D Scene Surface
	width = w;
	height = h;
	scene.width = width;
	scene.height = height;
	scene.clearColor[0] = 0;
	scene.clearColor[1] = 0;
	scene.clearColor[2] = 0;
	scene.clearColor[3] = 0;
	scene.viewport.x = 0;
	scene.viewport.y = 0;
	scene.viewport.width = width;
	scene.viewport.height = height;
	phCreateSurface(&scene, GL_TRUE, GL_FALSE, GL_TRUE);

	width = width >> 1;
	height = height >> 1;

	// Create Pass Surfaces
	for (p = 0; p < FILTER_COUNT; p++)
	{
		pass0[p].width = width;
		pass0[p].height = height;
		pass0[p].viewport.x = 0;
		pass0[p].viewport.y = 0;
		pass0[p].viewport.width = width;
		pass0[p].viewport.height = height;
		phCreateSurface(pass0 + p, GL_FALSE, GL_FALSE, GL_TRUE);
		width = width >> 1;
		height = height >> 1;
	}
	width = w;
	height = h;
	width = width >> 1;
	height = height >> 1;

	for (p = 0; p < FILTER_COUNT; p++)
	{
		pass1[p].width = width;
		pass1[p].height = height;
		pass1[p].viewport.x = 0;
		pass1[p].viewport.y = 0;
		pass1[p].viewport.width = width;
		pass1[p].viewport.height = height;		
		phCreateSurface(pass1 + p, GL_FALSE, GL_FALSE, GL_TRUE);
		width = width >> 1;
		height = height >> 1;
	}
	mInited = true;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void bloom::blur(PHsurface *sources, PHsurface *dests, int count, Direction dir)
{
	GLint loc;
	int p;


	// Set up the filter.
	glUseProgram(filterProg->mProgramId);
	loc = glGetUniformLocation(filterProg->mProgramId, "source");
	glUniform1i(loc, 0);	
	loc = glGetUniformLocation(filterProg->mProgramId, "offsetx");
	glUniform1f(loc, 0);
	loc = glGetUniformLocation(filterProg->mProgramId, "offsety");
	glUniform1f(loc, 0);
	if (dir == HORIZONTAL)
		loc = glGetUniformLocation(filterProg->mProgramId, "offsetx");

	// Perform the blurring.
	for (p = 0; p < count; p++)
	{
		float offset = 1.0f / sources[p].width;
		if (dir == VERTICAL)
			offset = 1.0f / sources[p].height;

		glUniform1f(loc, offset);
		phBindSurface(dests + p);
	
		GLint loc = glGetUniformLocation(filterProg->mProgramId, "sTexture");
		glActiveTexture(GL_TEXTURE0);
		glUniform1i(loc, 0);
		glBindTexture(GL_TEXTURE_2D, sources[p].texture);
		//glEnable(GL_TEXTURE_2D);

		drawQuad(filterProg);
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void bloom::drawQuad(program* pr)
{
	glEnableVertexAttribArray(pr->maPositionHandle);
	glVertexAttribPointer(pr->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mScreenSurface->mVertices);

	glEnableVertexAttribArray(pr->maTextureHandle);
	glVertexAttribPointer(pr->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mScreenSurface->mVertices[3]));


	glDrawArrays(GL_TRIANGLES, 0, 6);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void bloom::drawQuad(program* pr, GLuint texture)
{
	glUseProgram(pr->mProgramId);
	GLint loc = glGetUniformLocation(pr->mProgramId, "sTexture");
	glActiveTexture(GL_TEXTURE0);
	glUniform1i(loc, 0);
	glBindTexture(GL_TEXTURE_2D, texture);
	//glEnable(GL_TEXTURE_2D);

	glEnableVertexAttribArray(pr->maPositionHandle);
	glVertexAttribPointer(pr->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mScreenSurface->mVertices);

	glEnableVertexAttribArray(pr->maTextureHandle);
	glVertexAttribPointer(pr->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mScreenSurface->mVertices[3]));


	glDrawArrays(GL_TRIANGLES, 0, 6);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void bloom::testDrawTexture(GLuint texture)
{
	glBindFramebuffer(GL_FRAMEBUFFER, mDefaultFBO);
	glViewport(0, 0, mWidth, mHeight);	
	drawQuad(blitProg, texture);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void bloom::beginRender()
{
	if (!mInited)
	{
		return;
	}
	glGetIntegerv(GL_FRAMEBUFFER_BINDING, &mDefaultFBO);

	GLint mDefaultasdFBO = mDefaultFBO;

	phBindSurface(&scene);
	phClearSurface();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void bloom::endRender()
{

	if (!mInited)
	{
		return;
	}
	//testDrawTexture(scene.texture);
	//return;

	int p;
	GLint loc;

	// Hi-pass filter into pass0[0]
	phBindSurface(pass0);
	drawQuad(hiPassProg, scene.texture);
		


	// Perform the horizontal blurring pass.
	blur(pass0, pass1, 1, HORIZONTAL);

	// Perform the vertical blurring pass.
	blur(pass1, pass0, 1, VERTICAL);


	//testDrawTexture(pass0[0].texture);
//	return;

	// Downsample the scene into the source surfaces.
	for (p = 1; p < FILTER_COUNT; p++)
	{

		phBindSurface(pass0 + p);
		drawQuad(blitProg, pass0[0].texture);       
	}

	// Perform the horizontal blurring pass.
	blur(pass0 + 1, pass1 + 1, 1, HORIZONTAL);

	// Perform the vertical blurring pass.
	blur(pass1 + 1, pass0 + 1, 1, VERTICAL);



		
	glBindFramebuffer(GL_FRAMEBUFFER, mDefaultFBO);
	glViewport(0, 0, mWidth, mHeight);	
	


	glUseProgram(combineProg->mProgramId);

	loc = glGetUniformLocation(combineProg->mProgramId, "sScene");


	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 1);


	glActiveTexture(GL_TEXTURE0 );
	glUniform1i(loc, 0);
	glBindTexture(GL_TEXTURE_2D, scene.texture);
	if (renderer::getInstance()->mDofFactor > 0.5)
	{
		glGenerateMipmap(GL_TEXTURE_2D);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	}
	else
	{
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);		
	}


	loc = glGetUniformLocation(combineProg->mProgramId, "uDofFactor");	
	glUniform1f(loc, renderer::getInstance()->mDofFactor);

	loc = glGetUniformLocation(combineProg->mProgramId, "uDofCenter");	
	glUniform2f(loc, 0.5f, 0.3f);
	
	

	for (p = 0; p < FILTER_COUNT; p++)
	{
		char name[] = "sTexture#";
		sprintf(name, "sTexture%d", p+1);
		loc = glGetUniformLocation(combineProg->mProgramId, name);

		glActiveTexture(GL_TEXTURE0 + p + 1);
		glUniform1i(loc, p + 1);
		glBindTexture(GL_TEXTURE_2D, pass0[p].texture);		
	}

	

	drawQuad(combineProg);

	glUseProgram(0);
	for (p = 0; p < FILTER_COUNT; p++)
	{
		glActiveTexture(GL_TEXTURE0 + p);
		//glDisable(GL_TEXTURE_2D);
	}
	glActiveTexture(GL_TEXTURE0 + FILTER_COUNT);
	//glDisable(GL_TEXTURE_2D);
	glActiveTexture(GL_TEXTURE0);


	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 1000);

}
