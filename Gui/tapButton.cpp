#include "tapButton.h"
#include "../Util/glUtil.h"
#include "../Util/fileManager.h"
#include "../Graphics/shaderDB.h"	
#include "../Graphics/renderer.h"


	
tapButton::tapButton(float left, float top, float width, float height, float depth, std::string text)
:baseComponent(left, top, width, height, depth)
{		
	mDownTextureName = "";
	
	mText = text;

	mComponentType = TapButton;

	mTapped = false;

}

void tapButton::createGPUdatas(bool wrap, bool pointsampling)
{
		
	baseComponent::createGPUdatas();	 
			
	if(mDownTextureName.compare("") != 0)
	{
		mDownTextureID = fileManager::loadTexture(mDownTextureName.c_str())->getTextureID();
	}	

	if(mIconTextureName.compare("") != 0)
	{
		mIconTextureID = fileManager::loadTexture(mIconTextureName.c_str())->getTextureID();;
	}	
	
			
}

void tapButton::setIconTextureName(std::string name, float scale, float heightoffset)
{
	mIconTextureName = name;

	float depthoff = -0.001f;

	float centery = (mTop + mTop + mHeight) / 2.0f;
	float centerx = (mLeft + mLeft + mWidth) / 2.0f;

	float rwidth = mHeight / renderer::getInstance()->mRatio;

	float height = mHeight * scale;
	float top = centery - height * 0.5f + heightoffset;

	float width = rwidth * scale;
	float left = centerx - width * 0.5f;
	
	mIconVertices = new GLfloat[30];
	mIconVertices[0] = left + width;
	mIconVertices[1] = top;
	mIconVertices[2] = mDepth + depthoff;
	mIconVertices[3] = 1.0;
	mIconVertices[4] = 0.0;
		
	mIconVertices[5] = left;
	mIconVertices[6] = top;
	mIconVertices[7] = mDepth + depthoff;
	mIconVertices[8] = 0.0;
	mIconVertices[9] = 0.0;
		
	mIconVertices[10] = left;
	mIconVertices[11] = top+ height;
	mIconVertices[12] = mDepth + depthoff;
	mIconVertices[13] = 0.0;
	mIconVertices[14] = 1.0;
		
	mIconVertices[15] = left ;
	mIconVertices[16] = top+ height;
	mIconVertices[17] = mDepth + depthoff;
	mIconVertices[18] = 0.0;
	mIconVertices[19] = 1.0;
		
	mIconVertices[20] = left + width;
	mIconVertices[21] = top+ height;
	mIconVertices[22] = mDepth + depthoff;
	mIconVertices[23] = 1.0;
	mIconVertices[24] = 1.0;
		
	mIconVertices[25] = left + width;
	mIconVertices[26] = top;
	mIconVertices[27] = mDepth + depthoff;
	mIconVertices[28] = 1.0;
	mIconVertices[29] = 0.0;
}

void tapButton::render(camera* cam, texture* extTexture)
{

	if(mProgramObject == NULL)
	{
		LOGE("not valid program");
		return;
	}
	if(!mEnabled && mDisabledTextureName.compare("") == 0)
	{
		return;
	}

	glUseProgram(mProgram);     
	glUtil::checkGlError("glUseProgram"); 
		
	glActiveTexture(GL_TEXTURE0); 
		
	if(mDisableDepth)
		glDisable( GL_DEPTH_TEST );
			
		
	if(!mEnabled)
		glBindTexture(GL_TEXTURE_2D, mDisabledTextureID); 
	else if (mDown || mDownOverrided || mTapped)
		glBindTexture(GL_TEXTURE_2D, mDownTextureID);
	else
		glBindTexture(GL_TEXTURE_2D,  getTexture(0)->getTextureID());
		
		
	glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mVertices);
   	glUtil::checkGlError("glVertexAttribPointer");
    glEnableVertexAttribArray(mProgramObject->maPositionHandle);
    glUtil::checkGlError("glEnableVertexAttribArray");
    
		 
	glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mVertices[3]));
   	glUtil::checkGlError("glVertexAttribPointer");
    glEnableVertexAttribArray(mProgramObject->maTextureHandle);
    glUtil::checkGlError("glEnableVertexAttribArray");
	
			
	glDrawArrays(GL_TRIANGLES, 0, 6);   
	glUtil::checkGlError("glDrawArrays");

	if (mIconTextureName.compare("") != 0)
	{
			
		glBindTexture(GL_TEXTURE_2D, mIconTextureID); 
	
		
		//glUniform1f(mProgramObject->mScreenFactorUniform, 1.0f);

		
		
		glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mIconVertices);
   		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maPositionHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");
    
		 
		glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mIconVertices[3]));
   		glUtil::checkGlError("glVertexAttribPointer");
		glEnableVertexAttribArray(mProgramObject->maTextureHandle);
		glUtil::checkGlError("glEnableVertexAttribArray");
	
			
		glDrawArrays(GL_TRIANGLES, 0, 6);   
		glUtil::checkGlError("glDrawArrays");
	}

	glEnable(GL_DEPTH_TEST);
	
}

void tapButton::setDownTextureName(std::string name)
{
	mDownTextureName = name;
}
	
std::string tapButton::getDownTextureName()
{
	return mDownTextureName;
}
