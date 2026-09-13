#pragma once

#include "../Util/definitions.h"
#include <vector>
#include <string>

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

class texture
{

	
private:


 
public:


	std::string mTextureName;


	
	GLuint mTextureID;

	   
	texture();
	
	virtual ~texture();
	 

	std::string getTextureName();
	
	void setTextureName(std::string textureName);


	
	GLuint getTextureID();

	
	void setTextureID(GLuint textureID);

	void release();
	
	bool mDirty;
	
};



