#pragma once


#include <PxContactModifyCallback.h>
#include <PxRigidDynamic.h>
#include <PxPhysicsAPI.h>
#include <extensions/PxExtensionsAPI.h>
#include <PxPhysXConfig.h>
#include <foundation/PxMemory.h>
#include <extensions/PxDefaultStreams.h>
#include "PhyScene.h"


using namespace physx;

class PhyScene;

class CollisionManager :  public PxSimulationEventCallback
{
	public:
		CollisionManager();
		virtual ~CollisionManager();

	protected:
		//old impementation
		//virtual	void onContact(PxContactPair& pair, PxU32 events);

		virtual void onConstraintBreak(PxConstraintInfo* constraints, PxU32 count);

		virtual void onWake(PxActor** actors, PxU32 count);

		virtual void onSleep(PxActor** actors, PxU32 count);

		virtual void onContact(const PxContactPairHeader& pairHeader, const PxContactPair* pairs, PxU32 nbPairs);

		virtual void onTrigger(PxTriggerPair* pairs, PxU32 count);

};






