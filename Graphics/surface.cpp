#include "surface.h"
#include "shaderDB.h"
#include "../Util/fileManager.h"

surface::surface()
{
	mDefaultUvSettled = false;
	mColored = false;
	setNumberOfVertices(6);
}

surface::~surface()
{
} 

void surface::createGPUdatas(bool wrap, bool pointsampling)
{

	if (mProgram == 0)
	{
		if (mColored)
		{
	 		mProgram = shaderDB::createProgram(shaders::mVertexShaderSurface, shaders::mFragmentShaderColoredSurface, 2)->mProgramId;
	 		uColor  = glGetUniformLocation(mProgram, "uColor");
		}
		else
		{
	 		mProgram = shaderDB::createProgram(shaders::mVertexShaderSurface, shaders::mFragmentShaderSurface, 2)->mProgramId;
		} 
	}


	if (mProgram == 0) 
	{    
		return;   
	}   
		
	mProgramObject = shaderDB::getProgramById(mProgram);

	mTextures[0] = fileManager::loadTexture(getTextureName(0).c_str(), wrap, pointsampling);
	
		
 }

 void surface::setColor(vec4 c)
 {
	 mColor[0] = c.x;
	 mColor[1] = c.y;
	 mColor[2] = c.z;
	 mColor[3] = c.w;
 }

 void surface::updateUV(float u1, float v1,float u2, float v2)
 {

	 mVertices[3] = u2;
	 mVertices[4] = v1;

	 mVertices[8] = u1;
	 mVertices[9] = v1;

	 mVertices[13] = u1;
	 mVertices[14] = v2;

	 mVertices[18] = u1;
	 mVertices[19] = v2;

	 mVertices[23] = u2;
	 mVertices[24] = v2;

	 mVertices[28] = u2;
	 mVertices[29] = v1;


 }

 void surface::setDefaultUV(float u1, float v1,float u2, float v2)
 {
	 mDefaultUv.x = u1;
	 mDefaultUv.y = v1;
	 mDefaultUv.z = u2;
	 mDefaultUv.w = v2;

	 mDefaultUvSettled = true;
 }