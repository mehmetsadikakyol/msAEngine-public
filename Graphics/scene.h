#pragma once

#include "model.h"
#include "camera.h"
#include "skybox.h"


class scene 
{
	
private:
	
	camera* mCamera;
	std::vector<model*> mModelList;
	int mFrameNumber;
	int mMeshCount;
	int mTriangleCount;
	
public:

	bool mSurfaceCreated;

	vec3 mLightDirection;

	vec3 mLightColor;

	float mAmbient;

	scene(); 
	
	void clear();

	void addModel(model* m);
	
	model* getModel(int index);
	 
	int getFrameNumber();
	
	int getNumberOfModels();
	
	camera* getCamera();
 
 	void update(float deltaTime);
 	
 	int getMeshCount();
 	
 	int getTriangleCount();

#ifndef DISABLE_SKYBOX
 	skybox* mSkyBox;
#endif
 	bool mSkyBoxEnabled;

};
