#pragma once

#include "../Util/vec3.h"
#include "../Util/sphere.h"
#include "../Util/matrix.h" 
#include "../Util/mathUtil.h" 

#include "frustumCuller.h" 


class frustumCuller;

class camera 
{


public:


	
	vec3 mYawPitchRoll;
	vec3 mPosition;
	vec3 mLook;
	vec3 mUp;
	
	float mFarP;
	float mNearP;
	float mAspect;
	float mFov;
	
	frustumCuller* mFrustumCuller;
	
	camera();
	
	matrix getViewMatrix();

	void setViewMatrix(matrix viewMatrix);
	
	void look(float fromX, float fromY, float fromZ,
			float toX, float toY, float toZ,
			float upX, float upY, float upZ);
			
	matrix getProjectionMatrix();

	void setProjectionMatrix(matrix projectionMatrix);
	
	void update(float deltaTime);
	
	frustumCuller* getFrustumCuller();
	
	void changeProjectionMatrix(float fov, float aspect, float nearP, float farP);
	
	void updateProjectionMatrix();
	
	bool isInView(box b, matrix m);
	
	bool isInView(box b);

	matrix getInverseViewMatrix();

	
	

};
