#include "Physics.h"
#include "../Util/glUtil.h"

#include <PxPhysicsAPI.h>
#include "Vehicle.h"
#include "PhyScene.h"
#include "VehicleManager.h"
#include "vehiclephy.h"
#include "PhyUtils.h"
#include "CollisionManager.h"


float gTimeScale = 1.0f;

using namespace physx;

Physics* gPhysics;

PxPhysics*								mPhysicsSDK;
PxScene*								mNxScene;
PxCooking*								mCooking;
PxMaterial*								mMaterial;
PxDefaultCpuDispatcher*					mCpuDispatcher;
PxU32									mNbThreads;
PxFoundation*							mFoundation;
PxVec3									mGravity;


PhyScene*					mScene;
VehicleManager				mVehicleManager;

CollisionManager* mCollisionManager;


#define MAX_NUM_INDEX_BUFFERS 16

PxVehicleDrivableSurfaceType	mVehicleDrivableSurfaceTypes[16];
PxMaterial*						mStandardMaterials[16];
PxMaterial*						mChassisMaterialDrivable;
PxMaterial*						mChassisMaterialNonDrivable;

std::vector<PxTriangleMesh*> gCacheTriMeshList;

PxErrorCallback& getSampleErrorCallback()
{
	static PxDefaultErrorCallback gDefaultErrorCallback;
	return gDefaultErrorCallback;
}

PX_FORCE_INLINE PxSimulationFilterShader getSampleFilterShader()
{
	return PxDefaultSimulationFilterShader; 
}

enum Word3
{
	CCD_LINEAR = 1,
};


PxFilterFlags getVehicleFilterShader(
	PxFilterObjectAttributes attributes0, PxFilterData filterData0,
	PxFilterObjectAttributes attributes1, PxFilterData filterData1,
	PxPairFlags& pairFlags, const void* constantBlock, PxU32 constantBlockSize)
{
	PX_UNUSED(constantBlock);
	PX_UNUSED(constantBlockSize);

	// let triggers through
	if(PxFilterObjectIsTrigger(attributes0) || PxFilterObjectIsTrigger(attributes1))
	{
		pairFlags = PxPairFlag::eTRIGGER_DEFAULT;
		return PxFilterFlags();
	}



	// use a group-based mechanism for all other pairs:
	// - Objects within the default group (mask 0) always collide
	// - By default, objects of the default group do not collide
	//   with any other group. If they should collide with another
	//   group then this can only be specified through the filter
	//   data of the default group objects (objects of a different
	//   group can not choose to do so)
	// - For objects that are not in the default group, a bitmask
	//   is used to define the groups they should collide with
	if ((filterData0.word0 != 0 || filterData1.word0 != 0) &&
		!(filterData0.word0&filterData1.word1 || filterData1.word0&filterData0.word1))
		return PxFilterFlag::eSUPPRESS;

	// burada phy disabled ise buldum
	if ((filterData0.word0 == COLLISION_FLAG_WHEEL || filterData0.word0 == COLLISION_FLAG_CHASSIS) && (filterData1.word0 == COLLISION_FLAG_WHEEL || filterData1.word0 == COLLISION_FLAG_CHASSIS) ) // these are vehicles
	{
		Vehicle* vhcl1 = gPhysics->getVehicleByIndex(filterData0.word2 - 10000);
		Vehicle* vhcl2 = gPhysics->getVehicleByIndex(filterData1.word2 - 10000);

		if (vhcl1!= NULL && vhcl2 != NULL)
		{
			vhcl1->mCanEnablePhy = false;
			vhcl2->mCanEnablePhy = false;


			if (vhcl1->mPhyDisabledTime > 0.001 || vhcl2->mPhyDisabledTime > 0.001 || vhcl1->mNetworkCar || vhcl2->mNetworkCar)
			{
				return PxFilterFlag::eSUPPRESS;
			}
		}
	}

	pairFlags = PxPairFlag::eCONTACT_DEFAULT;

	if ((filterData0.word0 == COLLISION_FLAG_WHEEL || filterData0.word0 == COLLISION_FLAG_CHASSIS) && (filterData1.word0 == COLLISION_FLAG_WHEEL || filterData1.word0 == COLLISION_FLAG_CHASSIS) ) // these are vehicles
	{		
		pairFlags |= PxPairFlag::eNOTIFY_TOUCH_FOUND;
		if (filterData0.word0 != COLLISION_FLAG_WHEEL && filterData1.word0 != COLLISION_FLAG_WHEEL)
		{
			pairFlags |= PxPairFlag::eNOTIFY_CONTACT_POINTS;
			pairFlags |= PxPairFlag::eNOTIFY_TOUCH_LOST;
		}
		
	}
	
	if (((filterData0.word0 == COLLISION_FLAG_SIDEWALK ) && (filterData1.word0 == COLLISION_FLAG_WHEEL || filterData1.word0 == COLLISION_FLAG_CHASSIS) ) ||
		((filterData1.word0 == COLLISION_FLAG_SIDEWALK ) && (filterData0.word0 == COLLISION_FLAG_WHEEL || filterData0.word0 == COLLISION_FLAG_CHASSIS) ))// vehicle and sidewalk
	{		
		pairFlags |= PxPairFlag::eNOTIFY_TOUCH_FOUND;

		if (filterData0.word0 != COLLISION_FLAG_WHEEL && filterData1.word0 != COLLISION_FLAG_WHEEL)
		{
			pairFlags |= PxPairFlag::eNOTIFY_CONTACT_POINTS;
			pairFlags |= PxPairFlag::eNOTIFY_TOUCH_LOST;
		}
		
	}

	

	//enable CCD stuff -- for now just for everything or nothing.
	if((filterData0.word3|filterData1.word3) & CCD_LINEAR)
		pairFlags |= PxPairFlag::eCCD_LINEAR;

	// The pairFlags for each object are stored in word2 of the filter data. Combine them.
	//pairFlags |= PxPairFlags(PxU16(filterData0.word2 | filterData1.word2));
	// closed to use vehicle index
	return PxFilterFlags();
}

PxFilterFlags pveFilterShader(	
	PxFilterObjectAttributes attributes0, PxFilterData filterData0, 
	PxFilterObjectAttributes attributes1, PxFilterData filterData1,
	PxPairFlags& pairFlags, const void* constantBlock, PxU32 constantBlockSize)
{

	pairFlags = PxPairFlag::eNOTIFY_TOUCH_FOUND;
	
	return PxFilterFlags();
	
}

//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
Physics::Physics()
{ 
	mNbThreads = 1;

	initialize();

	mScene = new PhyScene();

	initVehicleManager();

	gPhysics = this;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Physics::start()
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Physics::initVehicleManager()
{

	for(PxU32 i=0;i<MAX_NUM_INDEX_BUFFERS;i++)
			mStandardMaterials[i] = NULL;

	const PxF32 restitutions[MAX_NUM_SURFACE_TYPES] = {0.2f, 0.2f};
	const PxF32 staticFrictions[MAX_NUM_SURFACE_TYPES] = {0.5f, 0.5f};
	const PxF32 dynamicFrictions[MAX_NUM_SURFACE_TYPES] = {0.5f, 0.5f};

	for(PxU32 i=0;i<MAX_NUM_SURFACE_TYPES;i++)
	{
		//Create a new material.
		mStandardMaterials[i] = mPhysicsSDK->createMaterial(staticFrictions[i], dynamicFrictions[i], restitutions[i]);
		if(!mStandardMaterials[i])
		{
			//getSampleErrorCallback().reportError(PxErrorCode::eINTERNAL_ERROR, "createMaterial failed", __FILE__, __LINE__);
		}

		//Set up the drivable surface type that will be used for the new material.
		mVehicleDrivableSurfaceTypes[i].mType = i;
	}

	mChassisMaterialDrivable = mPhysicsSDK->createMaterial(0.0f, 0.0f, 0.0f);
	if(!mChassisMaterialDrivable)
	{
		//getSampleErrorCallback().reportError(PxErrorCode::eINTERNAL_ERROR, "createMaterial failed", __FILE__, __LINE__);
	}

	mChassisMaterialNonDrivable = mPhysicsSDK->createMaterial(1.0f, 1.0f, 0.0f);
	if(!mChassisMaterialNonDrivable)
	{
		//getSampleErrorCallback().reportError(PxErrorCode::eINTERNAL_ERROR, "createMaterial failed", __FILE__, __LINE__);
	}


	mVehicleManager.init((*mPhysicsSDK),(const PxMaterial**)mStandardMaterials,mVehicleDrivableSurfaceTypes);
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
Physics::~Physics()
{ 
	mVehicleManager.shutdown();
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
void Physics::initialize()
{

	LOGE("Init pyhsx started!");
	mGravity = PxVec3(0.0f, -9.81f, 0.0f);
	

	bool recordMemoryAllocations = false;

	PxAllocatorCallback* allocator = &gDefaultAllocatorCallback;

	mFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, *allocator, getSampleErrorCallback());
	
	if(!mFoundation)
	{
		LOGE("PxCreateFoundation failed!");
	}

	PxTolerancesScale scale = PxTolerancesScale();

	mPhysicsSDK = PxCreatePhysics(PX_PHYSICS_VERSION, *mFoundation, PxTolerancesScale(), recordMemoryAllocations, NULL );
	if(!mPhysicsSDK)
	{
		LOGE("PxCreatePhysics failed!");
	}

	
	if(!PxInitExtensions(*mPhysicsSDK))
	{
		LOGE("PxInitExtensions failed!");
	}

	PxCookingParams params(scale);
	params.meshWeldTolerance = 0.001f;
	params.meshPreprocessParams = PxMeshPreprocessingFlags(PxMeshPreprocessingFlag::eWELD_VERTICES | PxMeshPreprocessingFlag::eREMOVE_UNREFERENCED_VERTICES | PxMeshPreprocessingFlag::eREMOVE_DUPLICATED_TRIANGLES);
	mCooking = PxCreateCooking(PX_PHYSICS_VERSION, *mFoundation, params);

	//mCooking = PxCreateCooking(PX_PHYSICS_VERSION, *mFoundation, PxCookingParams());
	if(!mCooking)
	{
		LOGE("PxCreateCooking failed!");
	}


		
	// setup default material...
	mMaterial = mPhysicsSDK->createMaterial(0.5f, 0.5f, 0.1f);
	if(!mMaterial)
	{
		LOGE("createMaterial failed!");
	}


	PxSceneDesc sceneDesc(mPhysicsSDK->getTolerancesScale());
	sceneDesc.gravity = mGravity;
	
	if (!sceneDesc.cpuDispatcher)
	{
		mCpuDispatcher = PxDefaultCpuDispatcherCreate(mNbThreads);
		if(!mCpuDispatcher)
		{
			LOGE("PxDefaultCpuDispatcherCreate failed!");
		}

		sceneDesc.cpuDispatcher	= mCpuDispatcher;
	}

	if (!sceneDesc.filterShader)
	//	sceneDesc.filterShader	= getSampleFilterShader();
		sceneDesc.filterShader	= getVehicleFilterShader;

	mCollisionManager = new CollisionManager();

	sceneDesc.simulationEventCallback = mCollisionManager;

	sceneDesc.flags |= PxSceneFlag::eENABLE_ACTIVETRANSFORMS;
	sceneDesc.flags |= PxSceneFlag::eREQUIRE_RW_LOCK;


	//sceneDesc.num16KContactDataBlocks = 16384;
	
	mNxScene = mPhysicsSDK->createScene(sceneDesc);
	if (!mNxScene)
	{
		LOGE("createScene failed!");
	}
	

	LOGE("Init pyhsx ok!");

}

//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
/*pve::ModuleMessage Physics::executeSingleMessage(pve::ModuleMessage mes)
{
	try 
	{	


		ModuleMessage retMes;

		switch (mes.mMessageId)
		{
		case MODMES_CLAMPGROUNDREQ:
			{
				D3DXVECTOR3 dir = D3DXVECTOR3(0.0, -1.0, 0.0);
				D3DXVec3Normalize(&dir, &dir);

				PxVec3 worldImpact;
			
				PxVec3 worldRayOrig	= PxVec3(mes.mVecData1.x, mes.mVecData1.y, -mes.mVecData1.z);
				PxVec3 worldRayDir	= PxVec3(dir.x, dir.y, -dir.z);


				if (mReferenceModel != NULL)
				{					

					dir = D3DXVECTOR3(0.0, -1.0, 0.0);
					D3DXVec3Normalize(&dir, &dir);
					worldRayDir	= PxVec3(dir.x, dir.y, -dir.z);
					worldRayOrig	= PxVec3(mes.mVecData1.x, mes.mVecData1.y + 10000.0, -mes.mVecData1.z);


				}





				int specificId = -1;
				if (mReferenceModel != NULL)
				{
					specificId = mReferenceModel->getModelId();
				}
				else
				{
					retMes.mBoolData1 = false;
					return retMes;
				}
				

				pveRaycastReport rayCastReport(mes.mIntData1, specificId);
				PxRaycastHit hits[MAXQUERYCOUNT];
				bool blockingHit;
				mNxScene->raycastMultiple( worldRayOrig,  
					worldRayDir,  
					MAXQUERYDISTANCE,  
					PxSceneQueryFlag::eIMPACT |PxSceneQueryFlag::eDISTANCE | PxSceneQueryFlag::eNORMAL,  
					hits,  
					MAXQUERYCOUNT,  
					*(&blockingHit)) ;

				for (int j = 0; j < MAXQUERYCOUNT; j++)
				{
					if (hits[j].shape != NULL)
					{
						if (int(hits[j].shape->userData) == rayCastReport.mSpecificEntityId)
						{
							if (rayCastReport.mDistance < 0 || rayCastReport.mDistance > hits[j].distance)

							{
								rayCastReport.mHitPos = hits[j].impact;
								rayCastReport.mHitNormal = hits[j].normal;
								rayCastReport.mDistance = hits[j].distance;
								rayCastReport.mHitEntityId = (int)hits[j].shape->userData;	
							}		
						}
					}
				}

				retMes.mMessageId = MODMES_CLAMPGROUNDRES;
				retMes.mBoolData1 = false;
				if (rayCastReport.mDistance >= 0.0f)
				{
					retMes.mBoolData1 = true;
					retMes.mVecData1 = D3DXVECTOR4(rayCastReport.mHitPos.x,
						rayCastReport.mHitPos.y,
						rayCastReport.mHitPos.z,
						rayCastReport.mDistance);
					retMes.mVecData2 = D3DXVECTOR4(rayCastReport.mHitNormal.x,
						rayCastReport.mHitNormal.y,
						rayCastReport.mHitNormal.z,
						0.0f);
				}

			}
			break;
		case MODMES_HITSPECIFICREQ:
			{
				D3DXVECTOR3 dir = D3DXVECTOR3(0.0, -1.0, 0.0);
				D3DXVec3Normalize(&dir, &dir);

				PxVec3 worldImpact;
				
				PxVec3 worldRayOrig	= PxVec3(mes.mVecData1.x, mes.mVecData1.y, mes.mVecData1.z);
				PxVec3 worldRayDir	= PxVec3(dir.x, dir.y, dir.z);


				int specificId = mes.mIntData2;

				pveRaycastReport rayCastReport(mes.mIntData1, specificId);
				PxRaycastHit hits[MAXQUERYCOUNT];
				bool blockingHit;
				mNxScene->raycastMultiple( worldRayOrig,  
					worldRayDir,  
					MAXQUERYDISTANCE,  
					PxSceneQueryFlag::eIMPACT |PxSceneQueryFlag::eDISTANCE | PxSceneQueryFlag::eNORMAL,  
					hits,  
					MAXQUERYCOUNT,  
					*(&blockingHit)) ;

				for (int j = 0; j < MAXQUERYCOUNT; j++)
				{
					if (hits[j].shape != NULL)
					{
						if (int(hits[j].shape->userData) == rayCastReport.mSpecificEntityId)
						{
							if (rayCastReport.mDistance < 0 || rayCastReport.mDistance > hits[j].distance)
							{
								rayCastReport.mHitPos = hits[j].impact;
								rayCastReport.mHitNormal = hits[j].normal;
								rayCastReport.mDistance = hits[j].distance;
								rayCastReport.mHitEntityId = (int)hits[j].shape->userData;	
							}		
						}			

					}

				}
				
				retMes.mMessageId = MODMES_HITSPECIFICRES;
				retMes.mBoolData1 = false;
				if (rayCastReport.mDistance >= 0.0f)
				{
					retMes.mBoolData1 = true;
					retMes.mVecData1 = D3DXVECTOR4(rayCastReport.mHitPos.x,
						rayCastReport.mHitPos.y,
						rayCastReport.mHitPos.z,
						rayCastReport.mDistance);
					retMes.mVecData2 = D3DXVECTOR4(rayCastReport.mHitNormal.x,
						rayCastReport.mHitNormal.y,
						rayCastReport.mHitNormal.z,
						0.0f);
				}

			}
			break;


		case MODMES_CLEARQUERIES:
			{
				mScene->removeQueries(mes.mIntData1, mes.mIntData2);
			}
			break;

		};


		return retMes;
	}

	catch (...)
	{
		PVE_ERROR_LOG("Error while physx execute single message.");

	}
}*/
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
float Physics::getTimeScale()
{
	return gTimeScale;
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
void Physics::setTimeScale(float val)
{
	gTimeScale = val;
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
void Physics::substep(double deltaTime)
{
	PxF32 elapsedTime = deltaTime;
	
	mScene->update(elapsedTime);

	{
		PxSceneWriteLock scopedLock(*mNxScene);
		for (int i = 0; i < VehicleManager::MAX_NUM_4W_VEHICLES; i++)
		{
			if (mVehicleManager.mVehicleInterfaces[i]!=NULL)
			{
				VehiclePhy* pVeh = dynamic_cast<VehiclePhy*>(mVehicleManager.mVehicleInterfaces[i]);
				pVeh->update(mVehicleManager, elapsedTime);

			}
		}
	}


	mVehicleManager.suspensionRaycasts(mNxScene);

	{
		PxSceneWriteLock scopedLock(*mNxScene);
		mVehicleManager.update(elapsedTime, mGravity);
	}

	{
		PxSceneWriteLock scopedLock(*mNxScene);
		for (int i = 0; i < VehicleManager::MAX_NUM_4W_VEHICLES; i++)
		{
			if (mVehicleManager.mVehicleInterfaces[i]!=NULL)
			{
				VehiclePhy* pVeh = dynamic_cast<VehiclePhy*>(mVehicleManager.mVehicleInterfaces[i]);
				pVeh->updateTransform(mVehicleManager, deltaTime);

			}
		}
	}




	mNxScene->simulate(elapsedTime);

	mNxScene->fetchResults( true);


}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
void Physics::step(double deltaTime)
{

	PxF32 elapsedTime = deltaTime;
	if(elapsedTime <= 0)
		elapsedTime = 0;

	elapsedTime *= gTimeScale;


	int stepcount = (elapsedTime / 0.02f) + 1;
	float substeptime = elapsedTime / (float)stepcount;

	{
		PxSceneWriteLock scopedLock(*mNxScene);
		for (int i = 0; i < VehicleManager::MAX_NUM_4W_VEHICLES; i++)
		{
			if (mVehicleManager.mVehicleInterfaces[i]!=NULL)
			{
				VehiclePhy* pVeh = dynamic_cast<VehiclePhy*>(mVehicleManager.mVehicleInterfaces[i]);
				pVeh->preUpdate(mVehicleManager, elapsedTime);
			}
		}
	}


	for (int i = 0; i < stepcount; i++)
		substep(substeptime);

	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Physics::clear()
{
	mScene->clearScene();
	mVehicleManager.clearVehicles();
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
void Physics::addModel(model* mdl,int coll_flag, int coll_flag_against)
{
	PxActor* actor = mScene->createActor(mdl, coll_flag, coll_flag_against);
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
int Physics::createPhyModelCache(model* mdl)
{
	PxTriangleMesh *triMesh = mScene->createTriangleMesh(mdl);
	gCacheTriMeshList.push_back(triMesh);
	return gCacheTriMeshList.size() - 1;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
/*int Physics::addPhyModelCache(int cacheId, matrix mat)
{
	PxTransform trans = PhyUtils::getPhyTransform(mat);
	PxActor* actor = mScene->createActor(NULL, gCacheTriMeshList[cacheId], trans);


	return int(actor->userData);
}*/
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Physics::removePhyModelCache(int createdActorId)
{
	mScene->removeActor(createdActorId);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Physics::removeModel(model* mdl)
{
	mScene->removeActor(mdl->getModelId());
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
Vehicle* Physics::createEmptyVehicle()
{
	VehiclePhy* pVeh = new VehiclePhy();
	return pVeh;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Physics::setTypePairFriction(int surfaceType, int tireType, float value)
{
	mVehicleManager.mSurfaceTirePairs->setTypePairFriction(surfaceType, tireType, value);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
Vehicle* Physics::getVehicleByIndex(int index)
{
	return mVehicleManager.getVehicleInterfaceByIndex(index);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Physics::addVehicle(Vehicle* vhcl)
{

	VehiclePhy* pVeh = dynamic_cast<VehiclePhy*>(vhcl);

	PxVec3 wheelCentreOffsets4[4];

	wheelCentreOffsets4[0] = PxVec3(pVeh->getWheelOffset(Vehicle::LEFT_FRONT_WHEEL).x, pVeh->getWheelOffset(Vehicle::LEFT_FRONT_WHEEL).y , pVeh->getWheelOffset(Vehicle::LEFT_FRONT_WHEEL).z);
	wheelCentreOffsets4[1] = PxVec3(pVeh->getWheelOffset(Vehicle::RIGHT_FRONT_WHEEL).x, pVeh->getWheelOffset(Vehicle::RIGHT_FRONT_WHEEL).y , pVeh->getWheelOffset(Vehicle::RIGHT_FRONT_WHEEL).z);
	wheelCentreOffsets4[2] = PxVec3(pVeh->getWheelOffset(Vehicle::LEFT_BACK_WHEEL).x, pVeh->getWheelOffset(Vehicle::LEFT_BACK_WHEEL).y , pVeh->getWheelOffset(Vehicle::LEFT_BACK_WHEEL).z);
	wheelCentreOffsets4[3] = PxVec3(pVeh->getWheelOffset(Vehicle::RIGHT_BACK_WHEEL).x, pVeh->getWheelOffset(Vehicle::RIGHT_BACK_WHEEL).y , pVeh->getWheelOffset(Vehicle::RIGHT_BACK_WHEEL).z);

	PxTransform mat = PhyUtils::getPhyTransform(vhcl->getTransform());

	vhcl->clean();

	pVeh->buildConvexMeshes();

	mVehicleManager.create4WVehicle(*mNxScene,*mPhysicsSDK,*mCooking,
			*mChassisMaterialDrivable,pVeh->getMass(),wheelCentreOffsets4,
			pVeh->mChassisConvexMesh,pVeh->mWheelConvexMeshes4,mat,/*true,*/true, vhcl);

}

