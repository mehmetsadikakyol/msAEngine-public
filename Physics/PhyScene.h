#pragma once


#include <vector>
#include <string>
#include "../Graphics/model.h"

#include <PxRigidDynamic.h>
#include <PxPhysicsAPI.h>
#include <extensions/PxExtensionsAPI.h>
#include <PxPhysXConfig.h>
#include <foundation/PxMemory.h>
#include <extensions/PxDefaultStreams.h>

using namespace physx;

#define MAXQUERYCOUNT 10
#define MAXQUERYDISTANCE 200000.0f

class CollisionManager;

class msARaycastReport
{
	public:
		msARaycastReport(int entityId, int specificEntityId = 0);
		PxVec3 mHitPos;
		PxVec3 mHitNormal;
		float mDistance;
		int mHitEntityId;
		int mSpecificEntityId;
		int mEntityId;
};



struct PhyModel
{
	model* mModel;
	PxActor* mActor;
	int mAwakeCounter;
	int mId;
};


class PhyScene
{

	public:

		PhyScene();
		virtual ~PhyScene();
		
		void update(double deltaTime);
		

		PxActor* createActor(model* mdl, int coll_flag, int coll_flag_against, PxTriangleMesh *triMesh = NULL, PxTransform trans = PxTransform(PxVec3(0,0,0)));
		void removeActor(int entityId);
		

		PxActor* createTriangleDefinedActor(model* mdl, int coll_flag, int coll_flag_against);
		PxActor* createConvexDefinedActor(model* mdl);
		PxActor* createBoxDefinedActor(model* mdl);

		
		int getNumberOfActors();
		PhyModel* getActor(int index);
		PhyModel* getActorByModelId(int id);


		void clearScene();


		PxTriangleMesh* createTriangleMesh(model* mdl);
	protected:


		PxTriangleMesh* createTriangleMeshShapeDesc(model* mdl, PxVec3* vertices, PxU32* faces, int numVerts, int numFaces, std::string modelFileName, int MeshIndex);

		PxConvexMesh* getConvexMeshFromRegistry(const char* fileName);

		
		std::vector<PhyModel*> mPhyModelList;


};






