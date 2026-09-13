#pragma once

#include "../Util/definitions.h"

#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif

#ifdef IS_PC
#define GL_GLEXT_PROTOTYPES 1
#include <windows.h>

#include <gl/glew.h>
#include <gl/gl.h>
#include <gl/GLU.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

  
#include <vector>
#include <string>
 
#include "../Util/box.h"
#include "../Util/sphere.h"
#include "../Util/matrix.h" 

#include "animationSet.h"

 class transformable 
 {
 
 private:
 
 	transformable* mParent;
 	float mAnimationTime;
 	int mAnimationState;
	int mActiveAnimationId;
	bool mCustomUpdateEnable;
	int mId;
	std::vector<animationSet*> mAnimationList;

	
 
 public:
 


 	bool mCullDisabled;
  	
	
 enum {
			NonePhysicalMesh = 0, 
			TrianglePhysicalMesh = 1,
			BoxPhysicalMesh = 2,
			SpherePhysicalMesh = 3
		};
	
 enum {
			STOP = 0, 
			PLAY = 1,
			PAUSE = 2
		};
	
	transformable();
	
	virtual ~transformable();
	
	std::string mName;
	//virtualMethod mCustomUpdate;
	bool mVisible;
	bool mCastShadow;
	bool mReceiveShadow;

	matrix mTransform; 	
	box mBoundingBox;
	sphere mBoundingSphere;	
	
	
	float mAnimationSpeed;
	 

	matrix getGlobalTransform();
	 
	matrix getTransform();

	void setTransform(matrix transform);

	void addAnimation(animationSet* a);
	 
	animationSet* getAnimation(int index);
	 
	int getNumberOfAnimations();
	
	int getId();
	
	void setId(int id);
	
	transformable* getParent();

	void setParent(transformable* parent);
	
	float getAnimationTime();

	void setAnimationTime(float animationTime);

	int getAnimationState();

	void setAnimationState(int animationState);

	int getActiveAnimationId();

	void setActiveAnimationId(int animationId);

	void advanceAnimation(float deltaTime);
	
	bool getCustomUpdateEnable();

	void setCustomUpdateEnable(bool customUpdateEnable);

	sphere getBoundingSphere();
	
	box getBoundingBox();
	
	//void setCustomUpdateEvent(Object object, String methodName);
	

	 
};
