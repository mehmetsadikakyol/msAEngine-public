#pragma once


#include "baseComponent.h"
#include "../Graphics/camera.h"


class tapButton : public baseComponent
{

public :
	
	std::string mDownTextureName;

	std::string mIconTextureName;

	std::string mText;


	GLuint mDownTextureID;

	GLuint mIconTextureID;

	GLfloat* mIconVertices;

	tapButton(float left, float top, float width, float height, float depth, std::string text);
	
	void render(camera* cam, texture* extTexture = NULL);
	
	void createGPUdatas(bool wrap = false, bool pointsampling = false);
	
	void setDownTextureName(std::string name);
	
	std::string getDownTextureName();

	void setIconTextureName(std::string name, float scale, float heightoffset);

	bool mTapped;
};

