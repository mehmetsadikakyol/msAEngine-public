#pragma once

#include "../Util/vec3.h"
#include "../Util/box.h"
#include "../Util/sphere.h"
#include "../Util/plane.h"
#include "../Util/mathUtil.h"

#include "camera.h"

class camera;

class frustumCuller 
{


	
public:
	
		enum {
			TOP = 0,
			BOTTOM,
			LEFT,
			RIGHT,
			NEARP,
			FARP
		};
		
		enum {
			OUTSIDE = 0, 
			INTERSECT, 
			INSIDE};
			
	plane mPlanes[6];
			
	vec3 ntl;
	vec3 ntr;
	vec3 nbl;
	vec3 nbr;
	vec3 ftl;
	vec3 ftr;
	vec3 fbl;
	vec3 fbr;
	
	float mNearD, mFarD, mRatio, mAngle, mTang;
	float nw;
	float nh;
	float fw;
	float fh;
	
	camera* mCamera;
		
	frustumCuller();
	
	void setCamInternals(float angle, float ratio, float nearD, float farD);
	
	void update() ;
	
	int pointInFrustum(vec3 p) ;
	
	int sphereInFrustum(vec3 p, float radius);
	
	int boxInFrustum(box b);
	
	void setCamera(camera* cam);
	
	//boolean isInView(mesh m);

};


