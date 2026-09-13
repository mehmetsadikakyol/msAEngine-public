#pragma once

#include <vector>
#include "baseComponent.h"
#include "../Util/touchManager.h"
#include "../Graphics/renderer.h"




class guiManager 
{
	
private:

	std::vector<baseComponent*> mComponentList;
	
	int mWidth, mHeight;

public:

	guiManager(renderer* rndr);
	
	static guiManager* getInstance();

	int addComponent(baseComponent* component);
	
	void removeComponent(baseComponent* component);

	int getNumberOfComponents();
	
	baseComponent* getComponent(int index);
	
	void update(float deltaTime);
	
	bool onTouchDown(touchManager* tm);
	
	void onTouchUp(touchManager* tm);
	
	bool onTouchMove(touchManager* tm);
	
	void onSurfaceChanged(int w, int h);
	
	void render();

	void onSurfaceCreated();

	void calculateTextBounds();

	bool isOnComponent(int x, int y, baseComponent* comp, float *u, float*v);
	
	void clear();

	void clearShaders();

	renderer* mRenderer;

	bool mSurfaceCreated;

	bool mPaused;


};

