#include "PhyScene.h"
#include "CollisionManager.h"
#include "SceneQuery.h"
#include "VehicleManager.h"
#include "PhyUtils.h"
#include "../Util/fileManager.h"
#include "../Util/fileReaderWriter.h"
#include "../Util/profileRepository.h"
#include <extensions/PxDefaultStreams.h>
#include <sstream>
#include <string>

std::vector< std::pair<const char* ,PxConvexMesh*> > gConvexMesh;

extern PxPhysics*								mPhysicsSDK;
extern PxScene*									mNxScene;
extern PxCooking*								mCooking;
extern PxMaterial*								mMaterial;
extern PxMaterial*								mStandardMaterials[16];

bool gCookSaveEnabled = false;
int gCurrentCachedMeshId = 32768;
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
PxConvexMesh* PhyScene::getConvexMeshFromRegistry(const char* fileName)
{
	for (unsigned int i = 0; i < gConvexMesh.size(); i++)
	{
		const char* resName = gConvexMesh[i].first;
		if(strcmp(resName, fileName) == 0)
		{
			return gConvexMesh[i].second;
		}
	}
	return NULL;
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
msARaycastReport::msARaycastReport(int entityId, int specificEntityId)
{
	mEntityId = entityId;
	mSpecificEntityId = specificEntityId;
	mDistance = -1.0f;
	mHitEntityId = -1;
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
PhyScene::PhyScene()
{
		
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
PhyScene::~PhyScene()
{ 

}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
void PhyScene::update(double deltaTime)
{
	// make transform updates
	for (unsigned int i = 0; i < mPhyModelList.size(); i ++)
	{
		if (mPhyModelList[i]->mModel != NULL)
		{
			if (mPhyModelList[i]->mModel->isPhyTransformDirty())
			{
				mPhyModelList[i]->mModel->clearPhyTransform();
				matrix transform = mPhyModelList[i]->mModel->getPhyTransform();

				PxTransform trans = PhyUtils::getPhyTransform(transform);

				if (!mPhyModelList[i]->mActor->isRigidStatic())
				{
					PxRigidActor* rigidActor = (PxRigidActor*)mPhyModelList[i]->mActor;
					if (rigidActor)
					{
						rigidActor->setGlobalPose(trans, true);
					}
				}
			}
			else
			{
				if (!mPhyModelList[i]->mActor->isRigidStatic())
				{
					PxRigidActor* rigidActor = (PxRigidActor*)mPhyModelList[i]->mActor;
					matrix transform = PhyUtils::getMatrixTransform(rigidActor->getGlobalPose());
					mPhyModelList[i]->mModel->setPhyTransform(transform, false);
				}
			}
		}
	}

}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
PxTriangleMesh* PhyScene::createTriangleMeshShapeDesc(model* mdl, PxVec3* vertices, PxU32* faces, int numVerts, int numFaces, std::string modelFileName, int MeshIndex)
{
	// Build physical model
	PxTriangleMeshDesc TriMeshDesc;
	TriMeshDesc.points.count = numVerts;
	TriMeshDesc.triangles.count = numFaces;
	TriMeshDesc.points.stride = sizeof(PxVec3);
	TriMeshDesc.points.data = vertices;


	if (faces != NULL)
	{
		TriMeshDesc.triangles.stride = 3 * sizeof(PxU32);
		TriMeshDesc.triangles.data = faces;	
	}


	if (gCookSaveEnabled)
	{

		std::stringstream ss;
		ss << profileRepository::getSavePath();
		ss << "/cooked/";
		ss << modelFileName;
		ss << "_mesh_";
		ss << MeshIndex;
		ss << ".phy";


		PxDefaultFileOutputStream buf(ss.str().c_str());
		bool status = mCooking->cookTriangleMesh(TriMeshDesc, buf);
	}

	// Cooking from memory
	PxDefaultMemoryOutputStream buf;
	bool status = mCooking->cookTriangleMesh(TriMeshDesc, buf);


	if (!status)
	{
		LOGE("Cannot cook triangle mesh of : %s" , mdl->getModelFileName());
		return NULL;
	}

	PxTriangleMesh* triMesh = NULL;

	PxDefaultMemoryInputData id(buf.getData(), buf.getSize());
	triMesh = mPhysicsSDK->createTriangleMesh(id);
	if(!triMesh) 
		LOGE("Cannot create triangle mesh of : %s" , mdl->getModelFileName());

	return triMesh;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
PxTriangleMesh* PhyScene::createTriangleMesh(model* mdl)
{
	// create actor

	std::vector<mesh*> allMeshes = mdl->getAllMeshes();

	std::string modelFileName = getFileName(mdl->getModelFileName());

	int numFaces = 0;
	int numVertices = 0;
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
		return NULL;
	}
	//Create pointer for vertices
	PxVec3* verts = new PxVec3[numVertices];
	PxU32 *tris = NULL;

	if (numFaces > 0)
		tris = new PxU32[numFaces * 3];

	int vertexIndex = 0;
	int triIndex = 0;
	int triOffset = 0;

	PxTriangleMesh* triMesh = NULL;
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

	triMesh = createTriangleMeshShapeDesc(mdl, verts, tris, numVertices, numFaces, modelFileName, 0 );

	delete[] verts;
	if (tris != NULL)
	{
		delete[] tris;
	}


	if (triMesh == NULL)
	{
		LOGE("Could not create triangle shape desc");
	}

	return triMesh;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
PxActor* PhyScene::createTriangleDefinedActor(model* mdl, int coll_flag, int coll_flag_against)
{

	// create actor
	PxRigidStatic* iglooActor = mPhysicsSDK->createRigidStatic(PxTransform(PxVec3(0,0,0)));
	if(!iglooActor)
		LOGE("creating triangle actor failed");

	iglooActor->userData = (void*)mdl->getModelId();
	iglooActor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);

	PxTriangleMesh* triMesh = createTriangleMesh(mdl);

	if (triMesh != NULL)
	{
		PxTriangleMeshGeometry geom(triMesh);
		PxShape* iglooShape = iglooActor->createShape(geom, *(mStandardMaterials[0]));
		if(!iglooShape)
			LOGE("creating triangle shape failed");

		//iglooShape->userData = (void*)mdl->getModelId();

		PxFilterData simulationFilterData;
		simulationFilterData.word0=coll_flag;
		simulationFilterData.word1=coll_flag_against;
		PxFilterData queryFilterData;
		SampleVehicleSetupDrivableShapeQueryFilterData(&queryFilterData);

		iglooShape->setSimulationFilterData(simulationFilterData);
		iglooShape->setQueryFilterData(queryFilterData);
		iglooShape->setFlag(PxShapeFlag::eVISUALIZATION,false);

	}

	return iglooActor;


}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
PxActor* PhyScene::createConvexDefinedActor(model* mdl)
{

	bool kinematic = false; // disables gravity

	PxRigidDynamic* newActor = NULL;

	PxU32 *tris = NULL;
	PxVec3* verts = NULL;

	PxConvexMesh* convexMesh = getConvexMeshFromRegistry(mdl->getModelFileName());

	if (convexMesh == NULL)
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
				if (msh->mIndexed)
				{
					numFaces += msh->getNumberOfFaces();
				}
			}		
		}

		if (numVertices == 0)
		{
			return NULL;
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





		PxConvexMeshDesc convexDesc;
		convexDesc.points.count		= numVertices;
		convexDesc.points.stride	= sizeof(PxVec3);
		convexDesc.points.data		= verts;		
		if (numFaces > 0)
		{
			convexDesc.triangles.count		= numFaces;
			convexDesc.triangles.stride		= 3*sizeof(PxU32);
			convexDesc.triangles.data		= tris;
		}

		convexDesc.flags			= PxConvexFlag::eCOMPUTE_CONVEX;



		// Cooking from memory
		PxDefaultMemoryOutputStream buf;

		if(mCooking->cookConvexMesh(convexDesc, buf))
		{
			PxDefaultMemoryInputData id(buf.getData(), buf.getSize());
			convexMesh = mPhysicsSDK->createConvexMesh(id);
			if (!convexMesh)
			{
				delete[] verts;
				if (tris != NULL)
				{
					delete[] tris;
				}
				LOGE("Cannot create convex mesh of : %s" , mdl->getModelFileName());
				return createBoxDefinedActor(mdl);
			}

		}
		else
		{
			delete[] verts;
			if (tris != NULL)
			{
				delete[] tris;
			}
			LOGE("Cannot create convex mesh of : %s" , mdl->getModelFileName());
			return createBoxDefinedActor(mdl);
		}



		gConvexMesh.push_back(std::pair<const char*, PxConvexMesh*>(mdl->getModelFileName(), convexMesh));



		PxTransform trans = PxTransform(PxVec3(0));

		if (!kinematic)
		{
			newActor = mPhysicsSDK->createRigidDynamic(trans);
			PxShape* shape = newActor->createShape(PxConvexMeshGeometry(convexMesh), *(mMaterial));
		}
		else
		{
			newActor = PxCreateKinematic(*(mPhysicsSDK), trans, PxConvexMeshGeometry(convexMesh), *(mMaterial), 10.0f);
		}
		if(!newActor) 
			LOGE("creating convex actor failed");
	}
	else
	{
		PxTransform trans = PxTransform(PxVec3(0));

		if (!kinematic)
		{
			newActor = mPhysicsSDK->createRigidDynamic(trans);
			PxShape* shape = newActor->createShape(PxConvexMeshGeometry(convexMesh), *(mMaterial));
		}
		else
		{
			newActor = PxCreateKinematic(*(mPhysicsSDK), trans, PxConvexMeshGeometry(convexMesh), *(mMaterial), 10.0f);
		}
		if(!newActor) 
			LOGE("creating convex actor failed");

	}


	if(newActor)
	{



		newActor->userData = (void*)mdl->getModelId();
		//newActor->setName( model->getName());



		if (kinematic)
		{
			newActor->setLinearDamping(0.0f);
			newActor->setAngularDamping(1.0f);
			newActor->setRigidDynamicFlag(PxRigidDynamicFlag::eKINEMATIC, false);
			newActor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);
		}
		else
		{
			newActor->setLinearDamping(0.5f);
			newActor->setAngularDamping(0.5f);
			newActor->setRigidDynamicFlag(PxRigidDynamicFlag::eKINEMATIC, false);
		}

		PxShape* shape;
		newActor->getShapes(&shape, 1);

		if (shape)
		{
			shape->userData = (void*)mdl->getModelId();
			PxFilterData filterData(1,1,1,1);

			bool collDisable = false;

			if (collDisable)
			{
				shape->setFlags(PxShapeFlags(PxShapeFlag::eSCENE_QUERY_SHAPE));
			}
			else
			{
				shape->setFlags(PxShapeFlags(PxShapeFlag::eSIMULATION_SHAPE)
					| PxShapeFlags(PxShapeFlag::eSCENE_QUERY_SHAPE));
			}

			shape->setSimulationFilterData(filterData);
		}

	}



	if (verts != NULL)
	{
		delete[] verts;
	}
	if (tris != NULL)
	{
		delete[] tris;
	}

	return newActor;

}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
PxActor* PhyScene::createBoxDefinedActor(model* mdl)
{
	PxRigidDynamic* newActor = NULL;

	PxVec3 pos = PxVec3(0.0, 0.0, 0.0);

	float xSize = mdl->getBoundingBox().mWidth / 2.0f;
	float ySize = mdl->getBoundingBox().mHeight / 2.0f;
	float zSize = mdl->getBoundingBox().mLength / 2.0f;



	PxGeometry geom = PxBoxGeometry(PxVec3(xSize, ySize, zSize));
	PxTransform trans = PxTransform(PxVec3(0));


	newActor = PxCreateKinematic(*(mPhysicsSDK), trans, geom, *(mMaterial), 10.0f);


	if(newActor)
	{
		newActor->setLinearDamping(0.0f);
		newActor->setAngularDamping(1.0f);
		newActor->setRigidDynamicFlag(PxRigidDynamicFlag::eKINEMATIC, false);		
		//newActor->wakeUp(0.33);
		newActor->setMass(1);


		newActor->userData = (void*)mdl->getModelId();
		//newActor->setName( model->getName());
		newActor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);

		PxShape* shape;
		newActor->getShapes(&shape, 1);

		if (shape)
		{
			shape->userData = (void*)mdl->getModelId();


			PxFilterData filterData(1,1,1,1);

			shape->setSimulationFilterData(filterData);

			bool collDisable = false;

			if (collDisable)
			{
				shape->setFlags(PxShapeFlags(PxShapeFlag::eSCENE_QUERY_SHAPE));
			}
			else
			{
				shape->setFlags(PxShapeFlags(PxShapeFlag::eSIMULATION_SHAPE)
					| PxShapeFlags(PxShapeFlag::eSCENE_QUERY_SHAPE));
			}

		}

	}

	return newActor;
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
void PhyScene::removeActor(int entityId)
{
	for (unsigned int i = 0; i < mPhyModelList.size(); i++)
	{
		if (mPhyModelList[i]->mId == entityId)
		{
			mNxScene->removeActor(*mPhyModelList[i]->mActor);
			mPhyModelList.erase(mPhyModelList.begin() + i, mPhyModelList.begin() + i + 1);
			break;
		}
	}	

}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
int PhyScene::getNumberOfActors()
{
	return mPhyModelList.size();
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
PhyModel* PhyScene::getActor(int index)
{
	return mPhyModelList[index];
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
PhyModel* PhyScene::getActorByModelId(int id)
{
	for (unsigned int i = 0; i < mPhyModelList.size(); i++)
	{
		if (mPhyModelList[i]->mModel->getModelId() == id)
		{
			return mPhyModelList[i];
		}
	}
	return NULL;
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
void PhyScene::clearScene()
{
	gConvexMesh.clear();

	for (unsigned int i = 0; i < mPhyModelList.size(); i ++)
	{
		PxActor* actor = mPhyModelList[i]->mActor;
		mNxScene->removeActor(*actor);
	}
	mPhyModelList.clear();
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
PxActor* PhyScene::createActor(model* mdl, int coll_flag, int coll_flag_against, PxTriangleMesh *triMesh, PxTransform trans)
{
	PxActor* actor = NULL;


	if (triMesh != NULL)
	{

		PxRigidStatic* iglooActor = mPhysicsSDK->createRigidStatic(trans);
		iglooActor->userData = (void*)gCurrentCachedMeshId;
		gCurrentCachedMeshId ++;
		iglooActor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);

		PxTriangleMeshGeometry geom(triMesh);
		PxShape* iglooShape = iglooActor->createShape(geom, *(mStandardMaterials[0]));

		PxFilterData simulationFilterData;
		simulationFilterData.word0=coll_flag;
		simulationFilterData.word1=coll_flag_against;
		PxFilterData queryFilterData;
		SampleVehicleSetupDrivableShapeQueryFilterData(&queryFilterData);

		iglooShape->setSimulationFilterData(simulationFilterData);
		iglooShape->setQueryFilterData(queryFilterData);
		iglooShape->setFlag(PxShapeFlag::eVISUALIZATION,false);

		actor = iglooActor;

		if (actor != NULL)
		{
			PxSceneWriteLock scopedLock(*mNxScene);

			PhyModel* phyModel = new PhyModel;
			phyModel->mModel = NULL;
			phyModel->mId = size_t(iglooActor->userData);
			phyModel->mActor = actor;
			phyModel->mAwakeCounter = 60;
			mPhyModelList.push_back(phyModel);
			mNxScene->addActor(*actor);
		}

	}
	else
	{
		// remove old actor
		removeActor(mdl->getModelId());


		std::vector<mesh*> allMeshes = mdl->getAllMeshes();

		if (allMeshes.size() == 0)
		{
			return actor;
		}

		if (allMeshes[0]->getPhysicalDefinition() == ConvexPhysicalMesh
			|| allMeshes[0]->getPhysicalDefinition() == NonePhysicalMesh)
		{
			actor = createConvexDefinedActor(mdl);

		}

		else if (allMeshes[0]->getPhysicalDefinition() == TrianglePhysicalMesh)
		{
			actor = createTriangleDefinedActor(mdl, coll_flag, coll_flag_against);
		}

		else if (allMeshes[0]->getPhysicalDefinition() == BoxPhysicalMesh)
		{
			actor = createBoxDefinedActor(mdl);
		}
		if (actor != NULL)
		{
			PxSceneWriteLock scopedLock(*mNxScene);

			PhyModel* phyModel = new PhyModel;
			phyModel->mModel = mdl;
			phyModel->mId = mdl->getModelId();
			phyModel->mActor = actor;
			phyModel->mAwakeCounter = 60;
			mPhyModelList.push_back(phyModel);
			mNxScene->addActor(*actor);
		}
	}



	return actor;
}
