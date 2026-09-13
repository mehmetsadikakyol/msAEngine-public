#include "PhyUtils.h"



extern PxPhysics*								mPhysicsSDK;
extern PxScene*									mNxScene;
extern PxCooking*								mCooking;

//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
matrix PhyUtils::getMatrixTransform(PxTransform trans)
{
	matrix mTransform;

	PxMat33 mat(trans.q);

	mTransform.m[0] = mat.column0.x;
	mTransform.m[1] = mat.column0.y;
	mTransform.m[2] = mat.column0.z;

	mTransform.m[4] = mat.column1.x;
	mTransform.m[5] = mat.column1.y;
	mTransform.m[6] = mat.column1.z;

	mTransform.m[8] = mat.column2.x;
	mTransform.m[9] = mat.column2.y;
	mTransform.m[10] = mat.column2.z;

	mTransform.m[12] = trans.p.x;
	mTransform.m[13] = trans.p.y;
	mTransform.m[14] = trans.p.z;

	return mTransform;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
PxTransform PhyUtils::getPhyTransform(matrix trans)
{
	PxMat33 mat = PxMat33(PxVec3(trans.m[0], trans.m[1], trans.m[2]),
				  PxVec3(trans.m[4], trans.m[5], trans.m[6]),
				  PxVec3(trans.m[8], trans.m[9], trans.m[10]));

	PxVec3 pos = PxVec3(trans.m[12], trans.m[13], trans.m[14]);


	PxTransform mTransform;
	mTransform.q = PxQuat(mat);
	mTransform.p = pos;

	return mTransform;
}
