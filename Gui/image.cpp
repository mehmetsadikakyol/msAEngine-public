
#include "image.h"
#include "../Util/glUtil.h"	 
#include "../Graphics/shaderDB.h"	
	

        
image::image(float left, float top, float width, float height, float depth)
:baseComponent(left, top, width, height, depth)
{		
	mComponentType = Image;
}
	
void image::createGPUdatas(bool wrap , bool pointsampling)
{
	baseComponent::createGPUdatas(wrap);	 
}
	
void image::render(camera* cam, texture* extTexture)
{

	if(mProgramObject == NULL)
	{
		LOGE("not valid program");
		return;
	}
	glUseProgram(mProgram);     
	glUtil::checkGlError("glUseProgram");
	
		
	if(mDisableDepth)
		glDisable( GL_DEPTH_TEST );
			
		
	glActiveTexture(GL_TEXTURE0); 
	if (extTexture != NULL)
		glBindTexture(GL_TEXTURE_2D, extTexture->getTextureID());
	else
		glBindTexture(GL_TEXTURE_2D, getTexture(0)->getTextureID());

	if (mEnabledOnPause)
		glUniform1f(mProgramObject->mScreenFactorUniform, 1.0f);
	else
		glUniform1f(mProgramObject->mScreenFactorUniform, shaderDB::getScreenFactor());

	if (mColored)
	{
		glUniform4f(uColor, mColor[0], mColor[1], mColor[2], mColor[3]);
	}
		
	if (mBlendType == -1)
	{
		glDisable( GL_BLEND );
	}
	if (mBlendType == 0)
	{
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	}
	if (mBlendType == 1)
	{
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
	}
	
		
	//glBindAttribLocation(mProgram, mProgramObject->maPositionHandle, "aPosition");
	glEnableVertexAttribArray(mProgramObject->maPositionHandle);
	glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mVertices);

	//glBindAttribLocation(mProgram, mProgramObject->maTextureHandle, "aTextureCoord");
	glEnableVertexAttribArray(mProgramObject->maTextureHandle);
	glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mVertices[3]));
	
			
	glDrawArrays(GL_TRIANGLES, 0, 6);   
	glUtil::checkGlError("glDrawArrays");
		
	glEnable(GL_DEPTH_TEST);

	if (mEnabledOnPause)
		glUniform1f(mProgramObject->mScreenFactorUniform, shaderDB::getScreenFactor());

	if (mBlendType == -1)
	{
		glEnable( GL_BLEND );
	}

	//glBlendFunc(GL_SRC_ALPHA, GL_ONE);
}
