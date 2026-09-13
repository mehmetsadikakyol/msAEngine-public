#pragma once

#include <vector>
#include <PxPhysicsAPI.h>
#include "Vehicle.h"
#include "VehicleManager.h"
#include "../Util/averageCalculater.h"


using namespace physx;

class wheelCache
{
public:
	wheelCache();

	std::string mFileName;

	float mWheelWidth;
	float mWheelRadius;
	bool mDirty;
};

class VehiclePhy : public Vehicle
{

	public:

		VehiclePhy();
		virtual ~VehiclePhy();

		void buildConvexMeshes();
	
		PxConvexMesh* mChassisConvexMesh;
		PxConvexMesh* mWheelConvexMeshes4[4];

		PxVehicleDrive4W* mCar;
		
		void preUpdate(VehicleManager vehMan, PxF32 deltaTime);

		void update(VehicleManager vehMan, PxF32 deltaTime);

		void updateTransform(VehicleManager vehMan, float deltaTime);

		void reset();


	protected:

		void processAutoReverse
			(const PxVehicleWheels& focusVehicle, const PxVehicleDriveDynData& driveDynData, const PxVehicleWheelQueryResult& vehicleWheelQueryResults,
			const PxVehicleDrive4WRawInputData& carRawInputs,
			bool& toggleAutoReverse, bool& newIsMovingForwardSlowly, float& neutralTimer, PxF32 deltaTime) const;

		void buildChassisConvexMesh();

		void buildWheelConvexMesh(WheelIndexEnum index);

		wheelCache* getModelCache(const char* fileName);

		

		bool mToggleAutoGears;

		float mNeutralTimer;

		vec3 mPrePos;

	
		int mDumpTimer;

		averageCalculaterVec3 mAccAverage;

		averageCalculaterVec3 mVelAverage;
};





