#include "VehiclePhy.h"
#include <PxPhysicsAPI.h>
#include "PhyUtils.h"
#include <Vehicle/PxVehicleUtil.h>
#include "../Util/fileManager.h"
#include "../Util/vec3.h"
#include "../Util/fileReaderWriter.h"
#include "../Util/profileRepository.h"
#include <sstream>
#include <string>
#include <vector>

using namespace physx;

extern PxPhysics*								mPhysicsSDK;
extern PxScene*									mNxScene;
extern PxCooking*								mCooking;
extern bool gCookSaveEnabled;

extern float gTimeScale;

std::vector<wheelCache*> gWheelIngoCacheList;

//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
wheelCache::wheelCache()
{
	mDirty = true;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
wheelCache* VehiclePhy::getModelCache(const char* fileName)
{
	for (int i = 0; i < gWheelIngoCacheList.size(); i++)
	{
		wheelCache* mc = gWheelIngoCacheList[i];
		if(mc->mFileName.compare(fileName) == 0)
		{
			return mc;
		}
	}
	return NULL;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
VehiclePhy::VehiclePhy()
{ 

	reset();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void VehiclePhy::reset()
{ 
	
	mToggleAutoGears					 = false;	
	mNeutralTimer = 0.0f;
	mTouchingVehicle = false;
	mCanEnablePhy = true;
	mCrushed = false;
	mTouchedSides = false;
	mTouchedVehicle = false;
	mCurrentNitroSpeed = 0.0f;
	mDynamicAggresiveness= 0.0f;
	mDumpTimer = 0;
	mDrifting = false;
	mKnockOut = false;
	mDistanceTraveledInPreviousFrame = 0.0f;

	mVelocityDir = mTransform.forward();
	mCarDirection = mTransform.forward();

	mAccAverage.setValueLimit(15);
	mVelAverage.setValueLimit(15);
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
VehiclePhy::~VehiclePhy()
{ 

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void VehiclePhy::buildConvexMeshes()
{
	buildChassisConvexMesh();

	for (int i = 0; i < 4; i++)
	{
		buildWheelConvexMesh((WheelIndexEnum)i);
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void VehiclePhy::buildChassisConvexMesh()
{
	PxVec3* verts;
	PxU32 *tris;
	model* mdl = getChassisModel();

	int numVertices = 0;
	int numFaces = 0;

	std::string modelFileName = getFileName(mdl->getModelFileName());

	std::stringstream ss;
	ss << "assets/cooked/";
	ss << modelFileName;
	ss << "_mesh_";
	ss << "chassis";
	ss << ".phy";

	std::string cookFile = ss.str();
	if(!gCookSaveEnabled && fileManager::fileExists(cookFile.c_str()))
	{
		unsigned char* fileBuffer;
		int len;
		fileBuffer = fileManager::GetFileBuffer(cookFile.c_str(),&len);
		PxDefaultMemoryInputData id(fileBuffer, len);
		mChassisConvexMesh = mPhysicsSDK->createConvexMesh(id);


		LOGE("cook file name : %s ", cookFile.c_str());
	}
	else
	{
		std::vector<mesh*> allMeshes = mdl->getAllMeshes();
		for (unsigned int i = 0; i < allMeshes.size(); i ++)
		{
			mesh* msh = allMeshes[i];
			if (msh->getPhysicalDefinition() != NonePhysicalMesh)
			{
				numVertices += msh->getNumberOfVertices();
				if (msh->mIndexed)
				{
					numFaces += msh->getNumberOfFaces();
				}
			}

		}

		if (numVertices == 0)
		{
			LOGE("cannot build vehicle with 0 vertices");
			return;
		}
		//Create pointer for vertices
		verts = new PxVec3[numVertices];
		tris = new PxU32[numFaces * 3];

		int vertexIndex = 0;
		int triIndex = 0;
		int triOffset = 0;

		for (unsigned int i = 0; i < allMeshes.size(); i ++)
		{
			mesh* msh = allMeshes[i];


			if (msh->getPhysicalDefinition() != NonePhysicalMesh)
			{
				GLfloat* vertices = msh->mVertices;
				GLushort* indices = msh->mIndices;
				if (msh->mIndexed)
				{
					for (int j = 0; j < msh->getNumberOfFaces(); j ++)
					{

						tris[triIndex + 0] = indices[(j * 3) + 2] + triOffset;
						tris[triIndex + 1] = indices[(j * 3) + 1] + triOffset;
						tris[triIndex + 2] = indices[(j * 3) + 0] + triOffset;

						triIndex += 3;
					}

					triOffset += msh->getNumberOfVertices();

					for (int j = 0; j < msh->getNumberOfVertices(); j ++)
					{
						verts[vertexIndex].x = vertices[(j) * 8 + 0];
						verts[vertexIndex].y = vertices[(j) * 8 + 1];
						verts[vertexIndex].z = vertices[(j) * 8 + 2];
						vertexIndex ++;
					}
				}
				else
				{
					for (int j = 0; j < msh->getNumberOfVertices(); j += 3)
					{
		
						verts[vertexIndex + 0].x = vertices[(j + 2) * 8 + 0];
						verts[vertexIndex + 0].y = vertices[(j + 2) * 8 + 1];
						verts[vertexIndex + 0].z = vertices[(j + 2) * 8 + 2];

						verts[vertexIndex + 1].x = vertices[(j + 1) * 8 + 0];
						verts[vertexIndex + 1].y = vertices[(j + 1) * 8 + 1];
						verts[vertexIndex + 1].z = vertices[(j + 1) * 8 + 2];

						verts[vertexIndex + 2].x = vertices[(j + 0) * 8 + 0];
						verts[vertexIndex + 2].y = vertices[(j + 0) * 8 + 1];
						verts[vertexIndex + 2].z = vertices[(j + 0) * 8 + 2];
		
						vertexIndex += 3;
					}
				}
			}
		}

		// Create descriptor for convex mesh
		PxConvexMeshDesc convexDesc;
		convexDesc.points.count			= numVertices;
		convexDesc.points.stride		= sizeof(PxVec3);
		convexDesc.points.data			= verts;


		if (numFaces > 0)
		{
			convexDesc.triangles.count		= numFaces;
			convexDesc.triangles.stride		= 3*sizeof(PxU32);
			convexDesc.triangles.data		= tris;
		}

		convexDesc.flags				= PxConvexFlag::eCOMPUTE_CONVEX | PxConvexFlag::eINFLATE_CONVEX;

		PxDefaultMemoryOutputStream buf;
		if(mCooking->cookConvexMesh(convexDesc, buf))
		{
			if (gCookSaveEnabled)
			{
				std::stringstream ss;
				ss << profileRepository::getSavePath();
				ss << "/cooked/";
				ss << modelFileName;
				ss << "_mesh_";
				ss << "chassis";
				ss << ".phy";


				PxDefaultFileOutputStream buf(ss.str().c_str());
				mCooking->cookConvexMesh(convexDesc, buf);
			}

			PxDefaultMemoryInputData id(buf.getData(), buf.getSize());
			mChassisConvexMesh = mPhysicsSDK->createConvexMesh(id);			
		}

		delete [] verts;
		if (tris != NULL)
		{
			delete[] tris;
		}

	}



}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void VehiclePhy::buildWheelConvexMesh(WheelIndexEnum index)
{
	PxF32 wheelWidth;
	PxF32 wheelRadius;
	{
		PxVec3* verts;
		model* mdl = getWheelModel(index);

		wheelCache* wc = getModelCache(mdl->getModelFileName());


		if (wc != NULL)
		{
			wheelWidth = wc->mWheelWidth;
			wheelRadius = wc->mWheelRadius;
			LOGE("wheel cached");
		}
		else
		{
			int numVertices = 0;
			int numFaces = 0;

			std::vector<mesh*> allMeshes = mdl->getAllMeshes();
			for (unsigned int i = 0; i < allMeshes.size(); i ++)
			{
				mesh* msh = allMeshes[i];
				if (msh->getPhysicalDefinition() != NonePhysicalMesh)
				{
					numVertices += msh->getNumberOfVertices();
				}
			}

			if (numVertices == 0)
			{
				LOGE("cannot build wheel with 0 vertices");
				return;
			}
			//Create pointer for vertices
			verts = new PxVec3[numVertices];

			int vertexIndex = 0;

			for (unsigned int i = 0; i < allMeshes.size(); i ++)
			{
				mesh* msh = allMeshes[i];
				if (msh->getPhysicalDefinition() != NonePhysicalMesh)
				{
					GLfloat* vertices = msh->mVertices;
		
					if (msh->mIndexed)
					{


						for (int j = 0; j < msh->getNumberOfVertices(); j ++)
						{
							verts[vertexIndex].x = vertices[(j) * 8 + 0];
							verts[vertexIndex].y = vertices[(j) * 8 + 1];
							verts[vertexIndex].z = vertices[(j) * 8 + 2];
							vertexIndex ++;
						}
					}
					else
					{
						for (int j = 0; j < msh->getNumberOfVertices(); j += 3)
						{
							verts[vertexIndex + 0].x = vertices[(j + 2) * 8 + 0];
							verts[vertexIndex + 0].y = vertices[(j + 2) * 8 + 1];
							verts[vertexIndex + 0].z = vertices[(j + 2) * 8 + 2];

							verts[vertexIndex + 1].x = vertices[(j + 1) * 8 + 0];
							verts[vertexIndex + 1].y = vertices[(j + 1) * 8 + 1];
							verts[vertexIndex + 1].z = vertices[(j + 1) * 8 + 2];

							verts[vertexIndex + 2].x = vertices[(j + 0) * 8 + 0];
							verts[vertexIndex + 2].y = vertices[(j + 0) * 8 + 1];
							verts[vertexIndex + 2].z = vertices[(j + 0) * 8 + 2];
							vertexIndex += 3;
						}
					}
				}
			}

			//Extract the wheel radius and width from the aabb of the wheel convex mesh.
			PxVec3 wheelMin(PX_MAX_F32,PX_MAX_F32,PX_MAX_F32);
			PxVec3 wheelMax(-PX_MAX_F32,-PX_MAX_F32,-PX_MAX_F32);
			for(PxU32 i=0;i<numVertices;i++)
			{
				wheelMin.x=PxMin(wheelMin.x,verts[i].x);
				wheelMin.y=PxMin(wheelMin.y,verts[i].y);
				wheelMin.z=PxMin(wheelMin.z,verts[i].z);
				wheelMax.x=PxMax(wheelMax.x,verts[i].x);
				wheelMax.y=PxMax(wheelMax.y,verts[i].y);
				wheelMax.z=PxMax(wheelMax.z,verts[i].z);
			}
			wheelWidth=wheelMax.x-wheelMin.x;
			wheelRadius=PxMax(wheelMax.y,wheelMax.z);

			wc = new wheelCache();
			wc->mFileName = mdl->getModelFileName();
			wc->mDirty = false;
			wc->mWheelWidth = wheelWidth;
			wc->mWheelRadius = wheelRadius;
			gWheelIngoCacheList.push_back(wc);

			delete [] verts;
		}
	}
	{
		PxU32 numCirclePoints = 8; // max 16

		#define  MAX_NUM_VERTS_IN_CIRCLE 16

		PX_ASSERT(numCirclePoints<MAX_NUM_VERTS_IN_CIRCLE);

		PxVec3 verts[2*MAX_NUM_VERTS_IN_CIRCLE];
		PxU32 numVerts=2*numCirclePoints;
		const PxF32 dtheta=2*PxPi/(1.0f*numCirclePoints);

		for(PxU32 i=0;i<MAX_NUM_VERTS_IN_CIRCLE;i++)
		{
			const PxF32 theta=dtheta*i;
			const PxF32 cosTheta=wheelRadius*PxCos(theta);
			const PxF32 sinTheta=wheelRadius*PxSin(theta);
			verts[2*i+0]=PxVec3(-0.5f*wheelWidth, cosTheta, sinTheta);
			verts[2*i+1]=PxVec3(+0.5f*wheelWidth, cosTheta, sinTheta);
		}

		// Create descriptor for convex mesh
		PxConvexMeshDesc convexDesc;
		convexDesc.points.count			= numVerts;
		convexDesc.points.stride		= sizeof(PxVec3);
		convexDesc.points.data			= verts;
		convexDesc.flags				= PxConvexFlag::eCOMPUTE_CONVEX | PxConvexFlag::eINFLATE_CONVEX;

		PxDefaultMemoryOutputStream buf;
		if(mCooking->cookConvexMesh(convexDesc, buf))
		{
			PxDefaultMemoryInputData id(buf.getData(), buf.getSize());
			mWheelConvexMeshes4[index] = mPhysicsSDK->createConvexMesh(id);
		}



	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
PxVehiclePadSmoothingData gCarPadSmoothingData=
{
	{
			6.0f,	//rise rate eANALOG_INPUT_ACCEL		
			6.0f,	//rise rate eANALOG_INPUT_BRAKE		
			12.0f,	//rise rate eANALOG_INPUT_HANDBRAKE	
			2.5f,	//rise rate eANALOG_INPUT_STEER_LEFT	
			2.5f,	//rise rate eANALOG_INPUT_STEER_RIGHT	
	},
	{
		10.0f,	//fall rate eANALOG_INPUT_ACCEL		
			10.0f,	//fall rate eANALOG_INPUT_BRAKE		
			12.0f,	//fall rate eANALOG_INPUT_HANDBRAKE	
			5.0f,	//fall rate eANALOG_INPUT_STEER_LEFT	
			5.0f	//fall rate eANALOG_INPUT_STEER_RIGHT	
		}
};

/*orjinal
PxF32 gSteerVsForwardSpeedData[2*8]=
{
	0.0f,		0.75f,
	5.0f,		0.75f,
	30.0f,		0.125f,
	120.0f,		0.1f,
	PX_MAX_F32, PX_MAX_F32,
	PX_MAX_F32, PX_MAX_F32,
	PX_MAX_F32, PX_MAX_F32,
	PX_MAX_F32, PX_MAX_F32
};
PxFixedSizeLookupTable<8> gSteerVsForwardSpeedTable(gSteerVsForwardSpeedData,4);
*/

/*PxF32 gSteerVsForwardSpeedData[2*8]=
{
	0.0f,		0.75f,
	5.0f,		0.75f,
	30.0f,		0.2f,
	120.0f,		0.15f,
	PX_MAX_F32, PX_MAX_F32,
	PX_MAX_F32, PX_MAX_F32,
	PX_MAX_F32, PX_MAX_F32,
	PX_MAX_F32, PX_MAX_F32
};*/

PxF32 gSteerVsForwardSpeedData[2*8]=
{
	0.0f,		1.0f,
	5.0f,		0.8f,
	30.0f,		0.6f,
	120.0f,		0.25f,
	PX_MAX_F32, PX_MAX_F32,
	PX_MAX_F32, PX_MAX_F32,
	PX_MAX_F32, PX_MAX_F32,
	PX_MAX_F32, PX_MAX_F32
};


PxFixedSizeLookupTable<8> gSteerVsForwardSpeedTable(gSteerVsForwardSpeedData,4);
#define THRESHOLD_FORWARD_SPEED (0.1f) 
#define THRESHOLD_SIDEWAYS_SPEED (0.2f)
#define THRESHOLD_ROLLING_BACKWARDS_SPEED (0.1f)


//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void VehiclePhy::preUpdate(VehicleManager vehMan, PxF32 deltaTime)
{
	mTouchedSides = false;
	mTouchedVehicle = false;

	mTouchingVehicle = false;
	mDistanceTraveledInPreviousFrame = 0.0f;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void VehiclePhy::update(VehicleManager vehMan, PxF32 deltaTime)
{

	if (mPhyDisabledTime > 0.001)
	{
		if (!mOutOfRace)
			mPhyDisabledTime -= deltaTime / gTimeScale;

		if (mPhyDisabledTime <= 0.001)
		{
			if (!mCanEnablePhy)
			{
				mPhyDisabledTime = 1.0f;
			}
			else
			{
				mPhyDisabledTime = 0.0f;
			}
		}
	}

	

	vec3 pos(mChassisTransform.m[12], mChassisTransform.m[13], mChassisTransform.m[14]);
	if (mForwardSpeed >= 1.0f)
	{
		vec3 difPos = pos - mPrePos;
		difPos.y = 0.0f;

		float lyol = difPos.length();
		if (lyol < 0.0)
		{
			lyol = lyol;
		}
		mDistanceTraveledInPreviousFrame += lyol;	

		lyol /= 1000.0f;
		mDistanceTraveled += lyol;		
			
	}

	mPrePos = pos;

	PxVehicleWheels& vehicle = *vehMan.getVehicleByIndex(mVehicleIndex);

	// apply user transfrom
	if (getDirty())
	{
		PxRigidDynamic& vehicleActor = *vehicle.getRigidDynamicActor();

		PxTransform trans = PhyUtils::getPhyTransform(getTransform());

		vehicleActor.setGlobalPose(trans, true);

		if (!mNetworkCar)
		{
			vehicleActor.setAngularVelocity(PxVec3(0.0,0.0,0.0));
			vehicleActor.setLinearVelocity(PxVec3(0.0,0.0,0.0));
		}
		

		clean();
		reset();
	}

	if (mNitroOn)
	{		
		mCurrentNitro -= deltaTime * 0.3;
		if (!mUserCar)
		{
			mCurrentNitro -= deltaTime * 0.1;
		}
		mCurrentNitroSpeed += deltaTime * 0.4 * mMaxNitro;
		if (mCurrentNitro <= 0.0f)
		{
			mCurrentNitro = 0.0f;
			setNitroExtOn(false);
			setNitroOn(false);
		}
	}
	
	if (mNitroExtOn)
	{
		mCurrentNitro -= deltaTime * 0.3;
		if (!mUserCar)
		{
			mCurrentNitro -= deltaTime * 0.1;
		}
		mCurrentNitroSpeed += deltaTime * 0.4 * mMaxNitro;
		if (mCurrentNitro <= 0.0f)
		{
			mCurrentNitro = 0.0f;
			setNitroExtOn(false);
			setNitroOn(false);
		}
	}

	if (mNitroExtOn && mCurrentNitroSpeed > mMaxNitro * 2 )
	{
		mCurrentNitroSpeed = mMaxNitro * 2;
	}
	if (!mNitroExtOn && mNitroOn && mCurrentNitroSpeed > mMaxNitro)
	{
		mCurrentNitroSpeed = mMaxNitro;
	}
	if (!mNitroOn)
	{
		mCurrentNitroSpeed -= deltaTime * 0.4 * mMaxNitro;
		if (mCurrentNitroSpeed < 0.0f)
		{
			mCurrentNitroSpeed = 0.0f;
		}
	}

	if (!mNitroOn && mForwardSpeed > mMaxSpeed * 0.5)
	{
		if (mUserCar)
		{
			addNitro(deltaTime * 0.025);
		}
		else
		{
			addNitro(deltaTime * 0.1);

			if (getRemaningNitro() > 10.0f)
			{
				setCurrentNitro(10.0f);
			}
		}
	}

	if (isDrifting())
	{
		addNitro(deltaTime * 0.25);
	}
	
	//////////////////////////////////////////////////////////////////////////////////////////////////////////


	PxVehicleDrive4W& vehDrive4W=(PxVehicleDrive4W&)vehicle;
	PxVehicleDriveDynData* driveDynData=&vehDrive4W.mDriveDynData;


	if (mTorqueReset)
	{
		mTorqueReset = false;

		PxVehicleEngineData engine = vehDrive4W.mDriveSimData.getEngineData();
		engine.mPeakTorque = mPeakTorque;
		vehDrive4W.mDriveSimData.setEngineData(engine);

	}
	

	//Toggle autogear flag
	if(mToggleAutoGears)
	{
		driveDynData->toggleAutoGears();
		mToggleAutoGears = false;
	}

	//Store raw inputs in replay stream if in recording mode.
	//Set raw inputs from replay stream if in replay mode.
	//Store raw inputs from active stream in handy arrays so we don't need to worry
	//about which stream (live input or replay) is active.
	//Work out if we are using keys or gamepad controls depending on which is being used
	//(gamepad selected if both are being used).
	PxVehicleDrive4WRawInputData carRawInputs;
	
	carRawInputs.setAnalogAccel(getThrottle());
	carRawInputs.setAnalogBrake(getBrake());
	carRawInputs.setAnalogHandbrake(0.0);
	carRawInputs.setAnalogSteer(getSteer());
	carRawInputs.setGearUp(false);
	carRawInputs.setGearDown(false);



	if(driveDynData->getUseAutoGears() && (carRawInputs.getGearDown() || carRawInputs.getGearUp()))
	{
		carRawInputs.setGearDown(false);
		carRawInputs.setGearUp(false);
	}

	const PxVehicleWheelQueryResult& vehicleWheelQueryResults = vehMan.getVehicleWheelQueryResultsByIndex(mVehicleIndex);

    

	float maxspeed = mMaxSpeed;

	if (!mUserCar) // calculate dynamic agresiveness by distance to user car
	{
		maxspeed += maxspeed * mDynamicAggresiveness;
	}


	if (mNitroExtOn)
	{
		maxspeed += mMaxNitro * 2.0f;
	}
	else if (mNitroOn)
	{
		maxspeed += mMaxNitro;
	}



	if (mForwardSpeed >= mMaxSpeed) // auto throttle cut
	{

		if (!mNitroOn && !mNitroExtOn) 
		{
			
			if (mForwardSpeed >= maxspeed - 9.0f)
			{
				float factor = ((mForwardSpeed - maxspeed) + 9.0f) / (30.0f);
				if (factor > 1.0f)
					factor = 1.0f;
				factor = 1.0 - factor;
				factor *= factor;
				


				factor = (1.0f - 0.45f * (1.0 - factor));

				if (factor < 0.0f)
					factor = 0.0f;

				carRawInputs.setAnalogAccel(carRawInputs.getAnalogAccel() * factor);
			}
		}
		else
		{
			if (mForwardSpeed >= maxspeed - 1)
			{
				float factor = ((mForwardSpeed - maxspeed) + 1) / 5.0f;
				if (factor > 1.0f)
					factor = 1.0f;

				factor = (0.75f - 0.75f * factor);

				if (factor < 0.0f)
					factor = 0.0f;

				carRawInputs.setAnalogAccel(carRawInputs.getAnalogAccel() * factor);
			}
		}

	}

	float antiskipfactor = 0.0f;
	if (mUserCar)
	{
		//1.174 - 1.332 + 0.011  PER LEVEL = 1.442
		
		float handling = 0.6 + ((getHandling() - 1.174f) / (1.442f - 1.174f)) * 0.5; 

		float rearToSkidFactor = 1.2;

		float frontleftfric = handling;
		float frontrightfric = handling;
		float rearleftfric = handling * rearToSkidFactor;
		float rearrightfric = handling * rearToSkidFactor;
		
		
		if (getBrake() > 0.5)
		{
			if (mForwardSpeed > mMaxSpeed + 5 && carRawInputs.getAnalogAccel() < 0.75)
                carRawInputs.setAnalogAccel(0.75);
                
            //handling = 0.644775;
            handling = 0.7;
            
            frontleftfric = handling;
            frontrightfric = handling;
            rearleftfric = handling * rearToSkidFactor;
            rearrightfric = handling * rearToSkidFactor;
            
            
            PxVehicleWheels& vehicle = *vehMan.getVehicleByIndex(mVehicleIndex);
			PxRigidDynamic& vehicleActor = *vehicle.getRigidDynamicActor();

			mActorTransform = PhyUtils::getMatrixTransform(vehicleActor.getGlobalPose());
			PxVec3 velDir = vehicleActor.getLinearVelocity();

			//Work out the forward and sideways directions.
			PxVec3 unitZ(0,0,1);
			PxVec3 carDirection = vehicleActor.getGlobalPose().q.rotate(unitZ);

			mCarDirection = vec3(carDirection.x, carDirection.y, carDirection.z);

			vec3 vel(velDir.x,velDir.y,velDir.z);
			vec3 dir = mCarDirection;
			dir.normalize();
			vel.normalize();


			float cosangle = dir * vel;


			if (cosangle < 0.0)
			{
				cosangle = 0.0;
			}
            
            bool left = false;
            bool right = false;
            
			bool mustreturn = false;
            float currentbrake = carRawInputs.getAnalogBrake();

            if (getSteer() > 0.003 && mNoneSmoothSteer > 0.003)
			{
                mLeftDriftCount = 0;
                mRightDriftCount ++;
                if (mRightDriftCount >= 2)
                {
                    right = true;
                 
					//carRawInputs.setAnalogSteer(carRawInputs.getAnalogSteer() * 0.5);
                    carRawInputs.setAnalogBrake(currentbrake * 0.15);
                }
                if (getSideSpeed() > 0.0 && (cosangle <= mPreCosAngle || mForwardSpeed > mMaxSpeed) /*&& cosangle < 0.99*/)
                {
                    mustreturn = true;
                    mReturning = true;
                }
                
            }
            else  if (getSteer() < -0.003 && mNoneSmoothSteer < -0.003)
			{
                mRightDriftCount = 0;
                mLeftDriftCount ++;
                if (mLeftDriftCount >= 2)
                {
                    left = true;
                   
					//carRawInputs.setAnalogSteer(carRawInputs.getAnalogSteer() * 0.5);
                    carRawInputs.setAnalogBrake(currentbrake * 0.15);
                }
                if (getSideSpeed() < 0.0 && (cosangle <= mPreCosAngle || mForwardSpeed > mMaxSpeed)/*&& cosangle < 0.99*/)
                {
                    mustreturn = true;
                    mReturning = true;
                }
            }
            else
            {
                if (mLeftDriftCount == 0 && mRightDriftCount == 0)
                {
                    carRawInputs.setAnalogSteer(0.0f);
                    
                 
                    carRawInputs.setAnalogBrake(currentbrake * 0.025);
                        
                    frontrightfric *= 0.15;
                    frontleftfric *= 0.15;
                    rearrightfric *= 0.15;
                    rearleftfric *= 0.15;
                }
                else
                {
                    if (mRightDriftCount > 0)
                    {
                        mLeftDriftCount = 0;
                        mRightDriftCount ++;
                        if (mRightDriftCount >= 2)
                        {
                            right = true;
                            carRawInputs.setAnalogBrake(currentbrake * 0.15);
                        }
                    }
                    else
                    {
                        mRightDriftCount = 0;
                        mLeftDriftCount ++;
                        if (mLeftDriftCount >= 2)
                        {
                            left = true;
                            carRawInputs.setAnalogBrake(currentbrake * 0.15);
                        }

                    }
                }
                
                
            }


			if (right)
			{				
				

				if (mustreturn)
				{
                    carRawInputs.setAnalogBrake(currentbrake * 0.0);
                  
                    frontrightfric *= 0.175;
                    frontleftfric *= 0.15;
                    rearrightfric *= 0.175;
                    rearleftfric *= 0.15;
                    
				}
                else if (getSideSpeed() > 0.0)
                {
                    frontrightfric *= 0.175;
                    frontleftfric *= 0.175;
                    rearrightfric *= 0.175;
                    rearleftfric *= 0.175;
                }
				else
				{



					if (cosangle < 0.707)
					{
						
                        carRawInputs.setAnalogBrake(currentbrake * 0.0);
                        
                        frontrightfric *= 0.125;
                        frontleftfric *= 0.325;
                        rearrightfric *= 0.125;
                        rearleftfric *= 0.325;
                        
					
					}
                    else if (cosangle < 0.98 || cosangle <= mPreCosAngle - 0.0001 || mForwardSpeed > mMaxSpeed)
					{					
						
						frontrightfric *= 0.125;
						frontleftfric *= 0.325;
						rearrightfric *= 0.125;
						rearleftfric *= 0.325;
                        mReturning = false;
					}
					else
					{
                        if (mReturning)
                        {
                            frontrightfric *= 0.125;
                            frontleftfric *= 0.175;
                            rearrightfric *= 0.125;
                            rearleftfric *= 0.175;

							if (cosangle > mPreCosAngle + 0.0001)
							{
								mReturning = false;
							}
                            
                        }
                        else
                        {							
							frontleftfric = frontleftfric * (0.125);
							frontrightfric = frontrightfric * (0.08);
							rearrightfric = rearrightfric * (0.125);
							rearleftfric = rearleftfric * (0.125);
							
                        }

					}
					
				}

				
			}
			else if (left)
			{
				if (mustreturn)
				{
                    carRawInputs.setAnalogBrake(currentbrake * 0.0);
                    
                    frontrightfric *= 0.15;
                    frontleftfric *= 0.175;
                    rearrightfric *= 0.15;
                    rearleftfric *= 0.175;
                    
                    
				}
                else if (getSideSpeed() < 0.0)
                {
                    frontrightfric *= 0.175;
                    frontleftfric *= 0.175;
                    rearrightfric *= 0.175;
                    rearleftfric *= 0.175;
                }
				else
				{
					if (cosangle < 0.707)
					{
                        
                        carRawInputs.setAnalogBrake(currentbrake * 0.0);
						
                        frontrightfric *= 0.325;
                        frontleftfric *= 0.125;
                        rearrightfric *= 0.325;
                        rearleftfric *= 0.125;
                        
					
					}
                    //son
					else if (cosangle < 0.98 || cosangle <= mPreCosAngle - 0.0001 || mForwardSpeed > mMaxSpeed)
					{
					
						frontrightfric *= 0.325;
						frontleftfric *= 0.125;
						rearrightfric *= 0.325;
						rearleftfric *= 0.125;
                        mReturning = false;
					
					}
					else
					{
                        if (mReturning)
                        {
                            frontrightfric *= 0.175;
                            frontleftfric *= 0.125;
                            rearrightfric *= 0.175;
                            rearleftfric *= 0.125;

							if (cosangle > mPreCosAngle + 0.0001)
							{
								mReturning = false;
							}
                        }
                        else
                        {
							frontrightfric = frontrightfric * (0.125);
							frontleftfric = frontleftfric * (0.08);
							rearrightfric = rearrightfric * (0.125);
							rearleftfric = rearleftfric * (0.125);
							
                        }
					}
			
					
					
				}
			}

			mPreCosAngle = cosangle;
	
		}
		else
		{
			mPreCosAngle = 1.0f;
            mRightDriftCount = 0;
            mLeftDriftCount = 0;
            mReturning = false;
		}
		

		vehMan.mSurfaceTirePairs->setTypePairFriction(0, TIRE_TYPE_USER_FRONT_LEFT, frontleftfric);
		vehMan.mSurfaceTirePairs->setTypePairFriction(0, TIRE_TYPE_USER_FRONT_RIGHT, frontrightfric);
		vehMan.mSurfaceTirePairs->setTypePairFriction(0, TIRE_TYPE_USER_REAR_LEFT, rearleftfric );
		vehMan.mSurfaceTirePairs->setTypePairFriction(0, TIRE_TYPE_USER_REAR_RIGHT, rearrightfric );

	}

	
	
	
	mIsInAir = PxVehicleIsInAir(vehicleWheelQueryResults);
	
	PxVehicleDrive4WSmoothAnalogRawInputsAndSetAnalogInputs(gCarPadSmoothingData,gSteerVsForwardSpeedTable,carRawInputs,deltaTime,mIsInAir,(PxVehicleDrive4W&)vehicle);

}
#define LIN_DAMP 0.0
#define ANG_DAMP 0.05
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void VehiclePhy::updateTransform(VehicleManager vehMan, float deltaTime)
{
	
	// set the transforms
	PxVehicleWheels& vehicle = *vehMan.getVehicleByIndex(mVehicleIndex);
	PxRigidDynamic& vehicleActor = *vehicle.getRigidDynamicActor();

	mActorTransform = PhyUtils::getMatrixTransform(vehicleActor.getGlobalPose());
	PxVec3 velDir = vehicleActor.getLinearVelocity();
	
	vec3 accel = vec3(velDir.x * gTimeScale, velDir.y * gTimeScale, velDir.z * gTimeScale) - mLineerVelocity;
	accel = accel / deltaTime * gTimeScale;

	vec3 vel = vec3(velDir.x * gTimeScale, velDir.y * gTimeScale, velDir.z * gTimeScale);
	mVelAverage.addValue(vel);
	mAccAverage.addValue(accel);


	mLineerAcc = mAccAverage.getAverageValue();
	mLineerVelocity = mVelAverage.getAverageValue();

	float ld = vehicleActor.getLinearDamping();
	float ad = vehicleActor.getAngularDamping();
	
	if (ld > 0.1)
	{
		mDumpTimer ++;

		if (ld > 0.3) // arac
		{
			if (mDumpTimer >= 10)
			{
				vehicleActor.setLinearDamping(LIN_DAMP);
				vehicleActor.setAngularDamping(ANG_DAMP);
				mDumpTimer = 0;
			}
		}
		else // kaldirim
		{
			if (mDumpTimer >= 5)
			{
				vehicleActor.setLinearDamping(LIN_DAMP);
				vehicleActor.setAngularDamping(ANG_DAMP);
				mDumpTimer = 0;
			}
		}


	}
	else
	{
		mDumpTimer = 0;
	}

	const PxU32 numShapes = vehicleActor.getNbShapes();
	PxShape** shapes = (PxShape**)SAMPLE_ALLOC(sizeof(PxShape*)*numShapes);
	vehicleActor.getShapes(shapes, numShapes);

	for(PxU32 j = 0; j < numShapes - 1; j++)
	{
		PxShape* shape = shapes[j];
		PxTransform trans = PxShapeExt::getGlobalPose(*shape, vehicleActor);
		mWheelTransforms[j] = PhyUtils::getMatrixTransform(trans);
	}

	PxShape* shape = shapes[numShapes - 1];
	PxTransform trans = PxShapeExt::getGlobalPose(*shape, vehicleActor);
	mChassisTransform = PhyUtils::getMatrixTransform(trans);

	//Work out the forward and sideways directions.
	PxVec3 unitZ(0,0,1);
	PxVec3 carDirection = trans.q.rotate(unitZ);
	PxVec3 unitX(1,0,0);
	PxVec3 carSideDirection = trans.q.rotate(unitX);

	mCarDirection = vec3(carDirection.x, carDirection.y, carDirection.z);

	mCarSideDirection = vec3(carSideDirection.x, carSideDirection.y, carSideDirection.z);

	mForwardSpeed = vehicle.computeForwardSpeed() *3.6f * (gTimeScale / FAKE_SPEED_SCALE);

	mSideSpeed = vehicle.computeSidewaysSpeed()*3.6f * gTimeScale;

	PxVehicleDrive4W& vehDrive4W=(PxVehicleDrive4W&)vehicle;
	PxVehicleDriveDynData* driveDynData=&vehDrive4W.mDriveDynData;
	PxVehicleDriveSimData* driveSimData=&vehDrive4W.mDriveSimData;

	mCurrentGear = driveDynData->getCurrentGear() - 1;

	mCurrentRPM=driveDynData->getEngineRotationSpeed()*60*0.5f/PxPi;

	//mMaxRPM=driveSimData->getEngineData().mMaxOmega*60*0.5f/PxPi;//Convert from radians per second to rpm
	//const PxF32 invMaxRevs=driveSimData->getEngineData().getRecipMaxOmega();
	//mCurrentRPM = revs*invMaxRevs;

	if (mathUtil::abs(mForwardSpeed) > 0.25)
	{
		mVelocityDir.set(velDir.x, velDir.y, velDir.z);
	}

	mCanEnablePhy = true;
}
