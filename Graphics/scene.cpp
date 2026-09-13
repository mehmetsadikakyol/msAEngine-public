#include "scene.h"






scene::scene() 
{
	
    mCamera = new camera();
	 
	mFrameNumber = 0;
	 
	mMeshCount = 0;
	 
	mTriangleCount = 0;

	mLightDirection.set(-0.577, -0.577, 0.577);

	mAmbient = 0.4f;

	mSurfaceCreated = false;

#ifndef DISABLE_SKYBOX
	mSkyBox = new skybox;
#endif
	mSkyBoxEnabled = true;

	mLightColor.set(1.0, 1.0, 1.0);
}

void scene::addModel(model* m)
{
	if (mSurfaceCreated)
	{
		m->createGPUdatas();
	}

	bool cachedModel = false;
	for (int i = 0; i < mModelList.size(); i++)
	{
		if (mModelList[i] == m)
		{
			cachedModel = true;
			break;
		}
	}

	if (!cachedModel)
	{
		mModelList.push_back(m);
	}


	 mMeshCount += m->getNumberOfMeshes();
	 for(int i = 0; i < m->getNumberOfMeshes(); i++)
	 {
		 if (m->getMesh(i)->mIndexed)
			 mTriangleCount += m->getMesh(i)->getNumberOfFaces();
		 else
			 mTriangleCount += m->getMesh(i)->getNumberOfVertices() / 3;
	 }
}
 

 
model* scene::getModel(int index)
{
	 return mModelList[index];
}
 
int scene::getNumberOfModels()
{
	return mModelList.size();
}

int scene::getFrameNumber()
{
	 return mFrameNumber;
}


camera* scene::getCamera() 
{
	return mCamera;
}

void scene::clear()
{
	mModelList.clear();
}

void scene::update(float deltaTime) 
{
	
	mFrameNumber ++;
	
	mCamera->update(deltaTime);
	
	for (int i = 0; i < mModelList.size(); i++)
	{
		mModelList[i]->update(deltaTime);
	}
}

int scene::getMeshCount() 
{
	return mMeshCount;
}


int scene::getTriangleCount() 
{
	return mTriangleCount;
}
