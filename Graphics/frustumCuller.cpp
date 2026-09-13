
#include "frustumCuller.h"
#include "../Util/glUtil.h"


#include "../Util/definitions.h"

#ifndef IS_ANROID
#include <stddef.h>
#endif


frustumCuller::frustumCuller()
{
	mCamera = NULL;
}

void frustumCuller::setCamInternals(float angle, float ratio, float nearD, float farD) 
{
	mRatio = ratio;
	mAngle = angle;
 	mNearD = nearD;
 	mFarD = farD;

	 	
 	//float a = angle;
 	float a = angle * 0.5f;
 	a = mathUtil::degreesToRadians(a);
 	mTang = tan(a) ;
 	nh = nearD * mTang;
 	nw = nh * ratio; 
 	fh = farD  * mTang;
 	fw = fh * ratio;
}

void frustumCuller::update() 
{
	if (mCamera == NULL)
 	return;
 	
	 	setCamInternals(mCamera->mFov, mCamera->mAspect, mCamera->mNearP, mCamera->mFarP);

		vec3 nc, fc, X, Y, Z;

		// compute the Z axis of camera
		// this axis points in the opposite direction from
		// the looking direction
		Z = mCamera->mPosition - mCamera->mLook;
		Z.normalize();

		// X axis of camera with given "up" vector and Z axis
		X = mCamera->mUp ^ Z;
		X.normalize();

		// the real "up" vector is the cross product of Z and X
		Y = Z ^ X;
		

		// compute the centers of the near and far planes
		nc = mCamera->mPosition - Z * mNearD;
		
		fc = mCamera->mPosition - Z * mFarD;
		
		
		ntl = nc + Y * nh - X * nw;
		ntr = nc + Y * nh + X * nw;
		nbl = nc - Y * nh - X * nw;
		nbr = nc - Y * nh + X * nw;

		ftl = fc + Y * fh - X * fw;
		ftr = fc + Y * fh + X * fw;
		fbl = fc - Y * fh - X * fw;
		fbr = fc - Y * fh + X * fw;
		
 
		mPlanes[TOP].set3Points(ntr,ntl,ftl);
		mPlanes[BOTTOM].set3Points(nbl,nbr,fbr);
		mPlanes[LEFT].set3Points(ntl,nbl,fbl);
		mPlanes[RIGHT].set3Points(nbr,ntr,fbr);
		mPlanes[NEARP].set3Points(ntl,ntr,nbr);
		mPlanes[FARP].set3Points(ftr,ftl,fbl);
		
}

int frustumCuller::pointInFrustum(vec3 p) 
{
	 	int result = INSIDE;
	 	for(int i=0; i < 6; i++) {

	 		if (mPlanes[i].distance(p) < 0)
	 			return OUTSIDE;
	 	}
	 	return result;

}

int frustumCuller::sphereInFrustum(vec3 p, float radius) 
{
	 	int result = INSIDE;
	 	float distance;

	 	for(int i=0; i < 6; i++) {
	 		distance = mPlanes[i].distance(p);
	 		if (distance < -radius)
	 			return OUTSIDE;
	 		else if (distance < radius)
	 			result =  INTERSECT;
	 	}
	 	return result;

}

int frustumCuller::boxInFrustum(box b) 
{
	 	int result = INSIDE;
	 	for(int i=0; i < 6; i++) 
	 	{

	 		vec3 p;
	 		p = b.mPosition - vec3(b.mWidth, b.mHeight, b.mLength) / 2.0f;
	 		
	 		if (mPlanes[i].mNormal.x >= 0.0f)
	 			p.x += b.mWidth;
	 		
	 		if (mPlanes[i].mNormal.y >= 0.0f)
	 			p.y += b.mHeight;
	 		
	 		if (mPlanes[i].mNormal.z >= 0.0f)
	 			p.z += b.mLength;
	 		
	 		float distance = mPlanes[i].distance(p);
	 		
	 		if (distance < 0.0f)
	 		{	
	 			return OUTSIDE;
	 		}
	 		
	 			 
	 	}
	 	return(result);

}

void frustumCuller::setCamera(camera* cam)
{
	mCamera = cam;
	setCamInternals(cam->mFov, cam->mAspect, cam->mNearP, cam->mFarP);
}


