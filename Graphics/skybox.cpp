#include "skybox.h"
#include "../Util/fileManager.h"
#include "renderer.h"
#include "shaderDB.h"



GLfloat mVertices[] = {
		  -1.0f,  1.0f, -1.0f,
		  -1.0f, -1.0f, -1.0f,
		   1.0f, -1.0f, -1.0f,
		   1.0f, -1.0f, -1.0f,
		   1.0f,  1.0f, -1.0f,
		  -1.0f,  1.0f, -1.0f,

		  -1.0f, -1.0f,  1.0f,
		  -1.0f, -1.0f, -1.0f,
		  -1.0f,  1.0f, -1.0f,
		  -1.0f,  1.0f, -1.0f,
		  -1.0f,  1.0f,  1.0f,
		  -1.0f, -1.0f,  1.0f,

		   1.0f, -1.0f, -1.0f,
		   1.0f, -1.0f,  1.0f,
		   1.0f,  1.0f,  1.0f,
		   1.0f,  1.0f,  1.0f,
		   1.0f,  1.0f, -1.0f,
		   1.0f, -1.0f, -1.0f,

		  -1.0f, -1.0f,  1.0f,
		  -1.0f,  1.0f,  1.0f,
		   1.0f,  1.0f,  1.0f,
		   1.0f,  1.0f,  1.0f,
		   1.0f, -1.0f,  1.0f,
		   -1.0f, -1.0f,  1.0f,

		  -1.0f,  1.0f, -1.0f,
		   1.0f,  1.0f, -1.0f,
		   1.0f,  1.0f,  1.0f,
		   1.0f,  1.0f,  1.0f,
		  -1.0f,  1.0f,  1.0f,
		  -1.0f,  1.0f, -1.0f,

		  -1.0f, -1.0f, -1.0f,
		  -1.0f, -1.0f,  1.0f,
		   1.0f, -1.0f, -1.0f,
		   1.0f, -1.0f, -1.0f,
		  -1.0f, -1.0f,  1.0f,
		   1.0f, -1.0f,  1.0f
};


//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
skybox::skybox()
{

	mSkyBoxInited = false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void skybox::createGPUdatas()
{

	/*mTextureID = fileManager::loadCubeTexture("assets/skybox/skybox_left.jpg",
			"assets/skybox/skybox_right.jpg",
			"assets/skybox/skybox_front.jpg",
			"assets/skybox/skybox_back.jpg",
			"assets/skybox/skybox_top.jpg",
			"assets/skybox/skybox_bottom.jpg");*/

	mTextureID = fileManager::loadCubeTexture("assets/textures/wall.jpg",
			"assets/textures/wall.jpg",
			"assets/textures/wall.jpg",
			"assets/textures/wall.jpg",
			"assets/textures/wall.jpg",
			"assets/textures/wall.jpg");


	mProgram = shaderDB::createProgram(shaders::mVertexShaderSkyBox, shaders::mFragmentShaderSkyBox, 1)->mProgramId;

	mProgramObject = shaderDB::getProgramById(mProgram);

	mLightColorUniform = glGetUniformLocation(mProgram, "uLightColor");

	muMVPMatrixHandle = glGetUniformLocation(mProgram, "uMVPMatrix");     
	glUtil::checkGlError("glGetUniformLocation uMVPMatrix");      
	
	mTextureLocation = glGetUniformLocation(mProgram, "sTexture");

	mSkyBoxInited = true;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void skybox::render(camera* cam)
{
    vec3 look = cam->mLook;
    vec3 pos = cam->mPosition;

    look = look - pos;
    pos.set(0.0f, 0.0f, 0.0f);
    vec3 up(0.0f, 1.0f, 0.0f);

    matrix m;
    m.lookAt(pos, look, up);

    vec3 lightColor = renderer::getInstance()->mScene->mLightColor;
	
	matrix mMVPMatrix = cam->getProjectionMatrix() *  m;

	glUseProgram(mProgram);
	
	glDisable( GL_CULL_FACE );
	glDisable( GL_DEPTH_TEST );
	
	glActiveTexture(GL_TEXTURE0);
	glUniform1i(mTextureLocation, 0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, mTextureID);
	
	glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 12, &(mVertices[0]));
    glUtil::checkGlError("glVertexAttribPointer");
    glEnableVertexAttribArray(mProgramObject->maPositionHandle);
    glUtil::checkGlError("glEnableVertexAttribArray");
	
    glUniform3f(mLightColorUniform, lightColor.x, lightColor.y, lightColor.z);

    glUniformMatrix4fv(muMVPMatrixHandle, 1, GL_FALSE, mMVPMatrix.m);
    glUtil::checkGlError("glUniformMatrix4fv");
	
	glDrawArrays(GL_TRIANGLES, 0, 36);
	
	glEnable( GL_DEPTH_TEST );	

}









