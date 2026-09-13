#pragma once

#include "mesh.h"
#include <string>




class skybox 
{
	
public:

	skybox();
	
	void createGPUdatas();
	
	void render(camera* cam);

	program* mProgramObject;


	GLuint mTextureID;

	GLuint mProgram;

	GLint mTextureLocation;
	
	GLuint muMVPMatrixHandle;

	GLint mLightColorUniform;

	bool mSkyBoxInited;
};

