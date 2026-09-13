#include "camera.h"
#include "mesh.h"

matrix mViewMatrix;
matrix mInverseViewMatrix;
matrix mProjectionMatrix; 
	

camera::camera()
{
 	mFrustumCuller = new frustumCuller();
	mFrustumCuller->setCamera(this);
		 

	mYawPitchRoll.set(0.0f, 0.0f, 0.0f); 
	mPosition.set(0.0f, 0.0f, -1.0f);
	mLook.set(0.0f, 0.0f, 0.0f);
	mUp.set(0.0f, 1.0f, 0.0f);
	
	mViewMatrix.lookAt(mPosition, mLook, mUp);
			 
	changeProjectionMatrix(20.0f, 1.0f, 1.0f, 100.0f);


}

matrix camera::getViewMatrix() 
{
	return mViewMatrix;
}

matrix camera::getInverseViewMatrix()
{
	return mInverseViewMatrix;
}

	
void camera::look(float fromX, float fromY, float fromZ,
				  float toX, float toY, float toZ,
				  float upX, float upY, float upZ)
	{
		mPosition.set(fromX, fromY, fromZ);
		
		mLook.set(toX, toY, toZ);
		
		mUp.set(upX, upY, upZ);
		
		mViewMatrix.lookAt(mPosition, mLook, mUp);

		mInverseViewMatrix = mViewMatrix.getInverse();
	
	}


matrix camera::getProjectionMatrix() 
{
	return mProjectionMatrix;
}

void camera::setProjectionMatrix(matrix projectionMatrix) 
{
	mProjectionMatrix = projectionMatrix;
}

void camera::update(float deltaTime)
{
	getFrustumCuller()->update();
}

frustumCuller*  camera::getFrustumCuller() 
{
	return mFrustumCuller;
}

void camera::updateProjectionMatrix()
{
	changeProjectionMatrix(mFov, mAspect, mNearP, mFarP) ;
}

void camera::changeProjectionMatrix(float fov, float aspect, float nearP, float farP) 
{

	mFarP = farP;
	mNearP = nearP;
	mAspect = aspect;
	mFov = fov;

	

	float h = 1.0 / tan(mathUtil::degreesToRadians(mFov)/2.0f);

	float w = h / mAspect;


	mProjectionMatrix.m[0]  = -w;
	mProjectionMatrix.m[1]  = 0;
	mProjectionMatrix.m[2]  = 0;
	mProjectionMatrix.m[3]  = 0;

	mProjectionMatrix.m[4]  = 0;
	mProjectionMatrix.m[5]  = h;
	mProjectionMatrix.m[6]  = 0;
	mProjectionMatrix.m[7]  = 0;

	mProjectionMatrix.m[8]  = 0;
	mProjectionMatrix.m[9]  = 0;
	mProjectionMatrix.m[10] = -mFarP/(mFarP-mNearP);
	mProjectionMatrix.m[11] = -1;

	mProjectionMatrix.m[12] = 0;
	mProjectionMatrix.m[13] = 0;
	mProjectionMatrix.m[14] = -mNearP*mFarP/(mFarP-mNearP);
	mProjectionMatrix.m[15] = 0;

	getFrustumCuller()->setCamera(this);
	
}

bool camera::isInView(box b, matrix m)
{
 	float maxX, maxY, maxZ, minX, minY, minZ;
	 maxX = maxY = maxZ = -10000000.0f;
	 minX = minY = minZ = 10000000.0f;
		 
		 for (int i = 0; i < 2; i++)
		  for (int j = 0; j < 2; j++)
		   for (int k = 0; k < 2; k++)
		 {
			 vec3 point;
			 point.x = b.mPosition.x - (b.mWidth / 2.0f);
			 if(i == 1)
			 	point.x += (b.mWidth);
			 
			 point.y = b.mPosition.y - (b.mHeight / 2.0f);
			 if(j == 1)
			 	point.y += (b.mHeight);
			 	 
			 point.z = b.mPosition.z - (b.mLength / 2.0f);
			 if(k == 1)
			 	point.z += (b.mLength);
			 
			 
			 point = mathUtil::transformVec3(point, m);
			 
			 if (point.x > maxX) maxX = point.x;
			 if (point.x < minX) minX = point.x;
			 if (point.y > maxY) maxY = point.y;
			 if (point.y < minY) minY = point.y;
			 if (point.z > maxZ) maxZ = point.z;
			 if (point.z < minZ) minZ = point.z;
		 }
		box bx;
	 		
	 	bx.mPosition.x = (maxX + minX) / 2.0f;
	 	bx.mPosition.y = (maxY + minY) / 2.0f;
	 	bx.mPosition.z = (maxZ + minZ) / 2.0f;
	 	
	 	bx.mWidth =  (maxX - minX);
	 	bx.mHeight = (maxY - minY);
	 	bx.mLength = (maxZ - minZ);
	 	
	 	if(mFrustumCuller->boxInFrustum( bx) != frustumCuller::OUTSIDE)
	 	{
	 		return true;
	 	}
	 	
	 	return false;
}

bool camera::isInView(box b)
{
	 if(mFrustumCuller->boxInFrustum( b) != frustumCuller::OUTSIDE)
	 {
		return true;
	 }

	 return false;
}
