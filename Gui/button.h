#pragma once


#include "baseComponent.h"
#include "../Graphics/camera.h"


class button : public baseComponent
{

public :
	
	std::string mDownTextureName;

	std::string mIconTextureName;

	std::string mText;

	GLuint mDownTextureID;

	GLuint mIconTextureID;

	GLfloat* mIconVertices;


	button(float left, float top, float width, float height, float depth, std::string text);
	
	void render(camera* cam, texture* extTexture = NULL);
	
	void createGPUdatas(bool wrap = false, bool pointsampling = false);
	
	void setDownTextureName(std::string name);

	void setIconTextureName(std::string name, float scale, float heightoffset);
	
	std::string getDownTextureName();

	std::string getIconTextureName();

	void refreshIconVertices();

	void setDownUV(float u1, float v1,float u2, float v2);
	
	vec4 mDownUv;

	bool mDownUvSettled;

	float mIconScale;

	float mIconHeightOffset;
};

