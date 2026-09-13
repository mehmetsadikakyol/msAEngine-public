

#include "texture.h"

texture::texture()
{
	setTextureID(0);
	mDirty = true;
}

texture::~texture()
{
}


void texture::release()
{
	if (mTextureID != 0 && !mDirty)
	{
		glDeleteTextures( 1, &mTextureID );
		mTextureID = 0;
		mDirty = true;
	}

}

std::string texture::getTextureName()
{
	return mTextureName;
}

void texture::setTextureName(std::string textureName)
{
	mTextureName = textureName;
}

GLuint texture::getTextureID()
{
	return mTextureID;
}

	
void texture::setTextureID(GLuint textureID)
{
	mTextureID = textureID;
}



