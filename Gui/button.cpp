#include "button.h"
#include "../Util/glUtil.h"
#include "../Util/fileManager.h"
#include "../Graphics/shaderDB.h"
#include "../Graphics/renderer.h"



	
button::button(float left, float top, float width, float height, float depth, std::string text)
:baseComponent(left, top, width, height, depth)
{		
	mDownTextureName = "";

	mIconTextureName = "";
	
	mText = text;

	mComponentType = Button;

	mDownUvSettled = false;

	mColored = false;

}

void button::createGPUdatas(bool wrap, bool pointsampling )
{
		
	baseComponent::createGPUdatas();	 
			
	if(mDownTextureName.compare("") != 0)
	{
		mDownTextureID = fileManager::loadTexture(mDownTextureName.c_str())->getTextureID();;
	}	
			
	if(mIconTextureName.compare("") != 0)
	{
		mIconTextureID = fileManager::loadTexture(mIconTextureName.c_str())->getTextureID();;
	}	
	
}

void button::setDownUV(float u1, float v1,float u2, float v2)
{
	mDownUv.x = u1;
	mDownUv.y = v1;
	mDownUv.z = u2;
	mDownUv.w = v2;

	mDownUvSettled = true;
}


void button::render(camera* cam, texture* extTexture)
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
			

	if (mStateChanged)
	{
		if (mDown)
		{
			if (mDownUvSettled)
			{
				updateUV(mDownUv.x, mDownUv.y, mDownUv.z, mDownUv.w);
			}
		}
		else
		{
			if (mDefaultUvSettled)
			{
				updateUV(mDefaultUv.x, mDefaultUv.y, mDefaultUv.z, mDefaultUv.w);
			}
		}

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
		
	if(!mEnabled)
		glBindTexture(GL_TEXTURE_2D, mDisabledTextureID); 
	else if (mDown || mDownOverrided)
		glBindTexture(GL_TEXTURE_2D, mDownTextureID);
	else
		glBindTexture(GL_TEXTURE_2D,  getTexture(0)->getTextureID());

	if (mEnabledOnPause)
		glUniform1f(mProgramObject->mScreenFactorUniform, 1.0f);

		
	if (mColored)
	{
		glUniform4f(uColor, mColor[0], mColor[1], mColor[2], mColor[3]);
	}
		
		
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
	
	if (mEnabledOnPause)
		glUniform1f(mProgramObject->mScreenFactorUniform, shaderDB::getScreenFactor());

	if (mBlendType == -1)
	{
		glDisable( GL_BLEND );
	}

}

void button::setDownTextureName(std::string name)
{
	mDownTextureName = name;
}
	
std::string button::getDownTextureName()
{
	return mDownTextureName;
}

void button::refreshIconVertices()
{
	float depthoff = -0.001f;

	float centery = (mTop + mTop + mHeight) / 2.0f;
	float centerx = (mLeft + mLeft + mWidth) / 2.0f;

	float rwidth = mHeight / renderer::getInstance()->mRatio;

	float height = mHeight * mIconScale;
	float top = centery - height * 0.5f + mIconHeightOffset;

	float width = rwidth * mIconScale;
	float left = centerx - width * 0.5f;
	
	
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
void button::setIconTextureName(std::string name, float scale, float heightoffset)
{
	mIconTextureName = name;

	mIconVertices = new GLfloat[30];

	mIconScale = scale;

	mIconHeightOffset = heightoffset;

	refreshIconVertices();
}

std::string button::getIconTextureName()
{
	return mIconTextureName;
}