#pragma once

#include "vehicle/PxVehicleSDK.h"
#include "vehicle/PxVehicleDrive4W.h"
#include "vehicle/PxVehicleDriveNW.h"
#include "vehicle/PxVehicleDriveTank.h"
#include "vehicle/PxVehicleUpdate.h"
#include "foundation/PxFoundation.h"

#include "SceneQuery.h"
#include "WheelQueryResults.h"
#include "Vehicle.h"


using namespace physx;

namespace physx
{
	class PxScene;
	class PxBatchQuery;
	class PxCooking;
	class PxMaterial;
	class PxConvexMesh;
	struct PxVehicleDrivableSurfaceType;
}

class SceneQueryData;
class WheelQueryResults;

class PxVehicle4WAlloc;

//Collision types and flags describing collision interactions of each collision type.
enum
{
	COLLISION_FLAG_GROUND			=	1 << 0,
	COLLISION_FLAG_WHEEL			=	1 << 1,
	COLLISION_FLAG_CHASSIS			=	1 << 2,
	COLLISION_FLAG_SIDEWALK			=	1 << 3,
	

	COLLISION_FLAG_GROUND_AGAINST	=															COLLISION_FLAG_CHASSIS | COLLISION_FLAG_SIDEWALK,
	COLLISION_FLAG_WHEEL_AGAINST	=									COLLISION_FLAG_WHEEL |	COLLISION_FLAG_CHASSIS | COLLISION_FLAG_SIDEWALK,
	COLLISION_FLAG_CHASSIS_AGAINST	=			COLLISION_FLAG_GROUND | COLLISION_FLAG_WHEEL |	COLLISION_FLAG_CHASSIS | COLLISION_FLAG_SIDEWALK,
	COLLISION_FLAG_SIDEWALK_AGAINST	=			COLLISION_FLAG_GROUND |							COLLISION_FLAG_CHASSIS | COLLISION_FLAG_SIDEWALK,
	
};

//Id of drivable surface (used by suspension raycast filtering).
enum
{
	DRIVABLE_SURFACE_ID=0xffffffff
};

//Drivable surface types.
/*enum
{
	SURFACE_TYPE_MUD=0,
	SURFACE_TYPE_TARMAC,
	SURFACE_TYPE_SNOW,
	SURFACE_TYPE_GRASS,
	MAX_NUM_SURFACE_TYPES
};
static char gSurfaceTypes[MAX_NUM_SURFACE_TYPES+1][64]=
{
	"mud",
	"tarmac",
	"ice",
	"grass",
};



static float gTireFrictionMultipliers[MAX_NUM_SURFACE_TYPES][MAX_NUM_TIRE_TYPES]=
{
	//WETS	SLICKS	ICE		MUD
	{0.95f,	0.95f,	0.95f,	0.95f},		//MUD
	{1.10f,	1.15f,	1.10f,	1.10f},		//TARMAC
	{0.70f,	0.70f,	0.70f,	0.70f},		//ICE
	{0.80f,	0.80f,	0.80f,	0.80f}		//GRASS
};*/

enum
{
	SURFACE_TYPE_ASPHALT=0,
	SURFACE_TYPE_WET=1,
	MAX_NUM_SURFACE_TYPES=2
};
static char gSurfaceTypes[MAX_NUM_SURFACE_TYPES+1][64]=
{
	"asphalt",
	"wet"
};



static PxF32 gTireFrictionMultipliers[MAX_NUM_SURFACE_TYPES][MAX_NUM_TIRE_TYPES]=
{
//tiretype	//AIFF  AIFR  AIRL	AIRR  USFL  USFR  USRL  USRR
			{1.0f,	1.0f, 1.2f,	1.2f, 1.0f,	1.0f, 1.0f,	1.0f},		//ASPHALT //surfacetype
			{1.0f,	1.0f, 1.2f,	1.2f, 1.0f,	1.0f, 1.0f,	1.0f}		//WET
};

class VehicleManager
{
public:


	enum
	{
		MAX_NUM_4W_VEHICLES=12,
		MAX_NUM_6W_VEHICLES=0,
		MAX_NUM_4W_TANKS=0
	};

	VehicleManager();
	~VehicleManager();

	void init(PxPhysics& physics, const PxMaterial** drivableSurfaceMaterials, const PxVehicleDrivableSurfaceType* drivableSurfaceTypes);

	void shutdown();

	//Create a vehicle ready to drive.
	void create4WVehicle
		(PxScene& scene, PxPhysics& physics, PxCooking& cooking, const PxMaterial& material,
		 const PxF32 chassisMass, const PxVec3* wheelCentreOffsets4, PxConvexMesh* chassisConvexMesh, PxConvexMesh** wheelConvexMeshes4,
		 const PxTransform& startTransform, const bool useAutoGearFlag, Vehicle* vhcl);


	PX_FORCE_INLINE	PxU32						getNbVehicles()					const	{ return mNumVehicles;		}
	//PX_FORCE_INLINE	PxVehicleWheels*			getVehicle(const PxU32 i)				{ return mVehicles[i];		}
	//PX_FORCE_INLINE const PxVehicleWheelQueryResult& getVehicleWheelQueryResults(const PxU32 i) const { return mVehicleWheelQueryResults[i]; }

	Vehicle* getVehicleInterfaceByIndex(const int index);

	PxVehicleWheels*			getVehicleByIndex(const int index);
	const PxVehicleWheelQueryResult& getVehicleWheelQueryResultsByIndex(const int index);
	void clearVehicles();

	//Start the suspension raycasts (always call before calling update)
	void suspensionRaycasts(PxScene* scene);


	void update(const PxF32 timestep, const PxVec3& gravity);
	//Reset the car back to its rest state with a specified transform.
	void resetNWCar(const PxTransform& transform, const PxU32 vehicleId);

	


	PxSerializationRegistry* getSerializationRegistry() { return mSerializationRegistry; }

	Vehicle* mVehicleInterfaces[MAX_NUM_4W_VEHICLES];

	//Friction from combinations of tire and surface types.
	PxVehicleDrivableSurfaceToTireFrictionPairs* mSurfaceTirePairs;

private:

	//Array of all cars and report data for each car.
	PxVehicleWheels* mVehicles[MAX_NUM_4W_VEHICLES];
	PxVehicleWheelQueryResult mVehicleWheelQueryResults[MAX_NUM_4W_VEHICLES];
	PxU32 mNumVehicles;
	int mActiveVehicleIndex;

	//sdk raycasts (for the suspension lines).
	SceneQueryData* mSqData;
	PxBatchQuery* mSqWheelRaycastBatchQuery;

	//Reports for each wheel.
	WheelQueryResults* mWheelQueryResults;

	//Cached simulation data of focus vehicle in 4W mode.
	PxVehicleWheelsSimData* mWheelsSimData4W;
	PxVehicleDriveSimData4W mDriveSimData4W;
	bool mIsIn3WMode;



	//Initialise a car back to its start transform and state.
	void resetNWCar(const PxTransform& startTransform, PxVehicleWheels* car);

	//Serialization
	PxSerializationRegistry*		mSerializationRegistry;
};


