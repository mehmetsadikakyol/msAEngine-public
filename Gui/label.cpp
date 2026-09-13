
#include "label.h"
#include "../Util/glUtil.h"	 
#include "../Graphics/shaderDB.h"	

	

        
label::label(float left, float top, std::string text)
{		
	mComponentType = Label;
	mText = text;

	mLeft = left;
	mTop = top;

}

label::label(float left, float top, std::vector<std::string> texts)
{		
	mComponentType = Label;
	mMultipleText = texts;

	mLeft = left;
	mTop = top;

}
	
void label::createGPUdatas(bool wrap, bool pointsampling)
{

}
	
void label::render(camera* cam, texture* extTexture)
{

}



void label::calculateBounds()
{
	if (mFont != NULL)
	{
		float w, h;
		mFont->getTextSize(mText, &w, &h);
		mWidth = w;
		mHeight = h;
	}
}
