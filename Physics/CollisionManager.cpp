#include "CollisionManager.h"
#include "Physics.h"
#include "VehiclePhy.h"


extern float gTimeScale;
extern Physics* gPhysics;
extern VehicleManager				mVehicleManager;
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
CollisionManager::CollisionManager()
{

}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
CollisionManager::~CollisionManager()
{ 

}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
//old impementation
/*void CollisionManager::onContact(PxContactPair& pair, PxU32 events)
{

	PxActor* actor1 = pair.actors[0];
	PxActor* actor2 = pair.actors[1];

	PhyModel* phyModel1 = mScene->getActorByModelId(int(actor1->userData));
	PhyModel* phyModel2 = mScene->getActorByModelId(int(actor2->userData));

	if (phyModel1 != NULL && phyModel2 != NULL)
	{
		// TODO : do what you need
	}

}*/
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void CollisionManager::onConstraintBreak(PxConstraintInfo* constraints, PxU32 count)
{
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void CollisionManager::onWake(PxActor** actors, PxU32 count)
{
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void CollisionManager::onSleep(PxActor** actors, PxU32 count)
{
	count = count;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void CollisionManager::onContact(const PxContactPairHeader& pairHeader, const PxContactPair* pairs, PxU32 nbPairs)
{
	
	const PxU32 bufferSize = 4;
	PxContactPairPoint contacts[bufferSize];

	nbPairs = nbPairs;

	// first handle loss touches
	for(PxU32 i=0; i < nbPairs; i++)
	{
		const PxContactPair& cp = pairs[i];

		if (cp.events & PxPairFlag::eNOTIFY_TOUCH_LOST)
		{
			int id1 = (size_t)pairHeader.actors[0]->userData;
			int id2 = (size_t)pairHeader.actors[1]->userData;

			Vehicle* vhcl1 = NULL;
			Vehicle* vhcl2 = NULL;
			if (id1 >= 10000)
				vhcl1 = gPhysics->getVehicleByIndex(id1 - 10000);
			if (id2 >= 10000)
				vhcl2 = gPhysics->getVehicleByIndex(id2 - 10000);


			if (vhcl1 != NULL)
			{
				vhcl1->mContactPoints.clear();				
			}
			if (vhcl2 != NULL)
			{
				vhcl2->mContactPoints.clear();				
			}
		}
	}

	for(PxU32 i=0; i < nbPairs; i++)
	{
		const PxContactPair& cp = pairs[i];

		if(cp.events & PxPairFlag::eNOTIFY_TOUCH_FOUND)
		{
			// noktalar
			PxU32 nbContacts = pairs[i].extractContacts(contacts, bufferSize);
			


			// araba vs araba
			int id1 = (size_t)pairHeader.actors[0]->userData;
			int id2 = (size_t)pairHeader.actors[1]->userData;

			if (id1 >= 10000 && id2 >= 10000)
			{
				Vehicle* vhcl1 = gPhysics->getVehicleByIndex(id1 - 10000);
				Vehicle* vhcl2 = gPhysics->getVehicleByIndex(id2 - 10000);
				
				if (vhcl1 != NULL && vhcl2 != NULL)
				{
				
					
					vhcl1->mTouchedVehicle = true; // used only for crash sound kaldirma carpinca netcez
					vhcl2->mTouchedVehicle = true;

					vec3 dir1 = vhcl1->getDirection();
					vec3 dir2 = vhcl2->getDirection();
					vec3 s1(vhcl1->getForwardSpeed() * dir1.x , vhcl1->getForwardSpeed() * dir1.y, vhcl1->getForwardSpeed() * dir1.z);
					vec3 s2(vhcl2->getForwardSpeed() * dir2.x , vhcl2->getForwardSpeed() * dir2.y, vhcl2->getForwardSpeed() * dir2.z);

					vec3 pow = s1 - s2;

					//burasi cok hassa birde pozisyon yakinligi falan ekle yada burai sadece bounding kismimi
					vhcl1->mTouchingVehicle = true; // for near miss
					vhcl2->mTouchingVehicle = true;

					if (pow.length() > vhcl1->getMaxSpeed() * 0.45 + 60 || vhcl1->mTrafficCar)
						vhcl1->mCrushed = true;

					if (pow.length() > vhcl2->getMaxSpeed() * 0.45 + 60 || vhcl2->mTrafficCar)
						vhcl2->mCrushed = true;

					PxVehicleWheels& vehicle1 = *mVehicleManager.getVehicleByIndex(id1 - 10000);
					PxRigidDynamic& vehicleActor1 = *vehicle1.getRigidDynamicActor();
					
					PxVehicleWheels& vehicle2 = *mVehicleManager.getVehicleByIndex(id2 - 10000);
					PxRigidDynamic& vehicleActor2 = *vehicle2.getRigidDynamicActor();

					
					float knockdownforce = 2500.0f;
					if (vhcl1->mUserCar)
					{
						vehicleActor1.setLinearDamping(0.35);
						vehicleActor1.setAngularDamping(0.35);
						
						if (!vhcl2->mTrafficCar)
						{
							vhcl1->mTouchingVehicle = false;
							vec3 pdir = vec3(vehicleActor1.getLinearVelocity().x * gTimeScale,
								vehicleActor1.getLinearVelocity().y * gTimeScale,
								vehicleActor1.getLinearVelocity().z * gTimeScale);

							vec3 hitdir(vhcl2->mActorTransform.m[12] - vhcl1->mActorTransform.m[12],
								vhcl2->mActorTransform.m[13] - vhcl1->mActorTransform.m[13],
								vhcl2->mActorTransform.m[14] - vhcl1->mActorTransform.m[14]);
							hitdir.normalize();

							vec3 kopow(hitdir.x * pdir.x , hitdir.y * pdir.y, hitdir.z * pdir.z);

							pdir.normalize();
							float angle = hitdir.x * pdir.x + hitdir.y * pdir.y + hitdir.z * pdir.z;

					
							float len = kopow.length();

							if (len * angle > vhcl1->getMaxSpeed() * 0.2)
							{
								knockdownforce = 5000.0f;
								vhcl2->mKnockOut=true;
								vhcl2->mCrushed = true;
							}
							vehicleActor2.addForce( PxVec3(kopow.x * knockdownforce, kopow.y  * knockdownforce, kopow.z * knockdownforce), PxForceMode::eFORCE);
						}
					
						else
						{
							
							if (vhcl1->mCrushed)
							{
								vehicleActor1.setLinearDamping(1.3);
								vehicleActor1.setAngularDamping(1.3);
							}
						}
					}
					else if (vhcl1->mTrafficCar)
					{
						vehicleActor1.setLinearDamping(1.0);
						vehicleActor1.setAngularDamping(1.0);

						if (vhcl1->mCrushed)
						{
							vehicleActor1.setLinearDamping(2.2);
							vehicleActor1.setAngularDamping(2.2);
						}
					}
					
					
					

					
					if (vhcl2->mUserCar)
					{
						vehicleActor2.setLinearDamping(0.35);
						vehicleActor2.setAngularDamping(0.35);

						if (!vhcl1->mTrafficCar)
						{
							vhcl2->mTouchingVehicle = false;
							vec3 pdir = vec3(vehicleActor2.getLinearVelocity().x * gTimeScale,
								vehicleActor2.getLinearVelocity().y * gTimeScale,
								vehicleActor2.getLinearVelocity().z * gTimeScale);

							vec3 hitdir(vhcl1->mActorTransform.m[12] - vhcl2->mActorTransform.m[12],
								vhcl1->mActorTransform.m[13] - vhcl2->mActorTransform.m[13],
								vhcl1->mActorTransform.m[14] - vhcl2->mActorTransform.m[14]);
							hitdir.normalize();

							vec3 kopow(hitdir.x * pdir.x , hitdir.y * pdir.y, hitdir.z * pdir.z);
					
							pdir.normalize();
							float angle = hitdir.x * pdir.x + hitdir.y * pdir.y + hitdir.z * pdir.z;

							
							float len = kopow.length();

							if (len * angle > vhcl1->getMaxSpeed() * 0.2)
							{
								knockdownforce = 5000.0f;
								vhcl2->mKnockOut=true;
								vhcl2->mCrushed = true;
							}
							vehicleActor1.addForce( PxVec3(kopow.x * knockdownforce, kopow.y  * knockdownforce, kopow.z * knockdownforce), PxForceMode::eFORCE);
						}					
						else
						{
							
							if ( vhcl2->mCrushed)
							{
								vehicleActor2.setLinearDamping(1.3);
								vehicleActor2.setAngularDamping(1.3);
							}
						}
					}
					else if (vhcl2->mTrafficCar)
					{
						vehicleActor2.setLinearDamping(1.0);
						vehicleActor2.setAngularDamping(1.0);

						if (vhcl2->mCrushed)
						{
							vehicleActor2.setLinearDamping(2.2);
							vehicleActor2.setAngularDamping(2.2);
						}
					}

					
					
		
					

			

					matrix tr1 = vhcl1->mChassisTransform;
				
					matrix tr2 = vhcl2->mChassisTransform;

					
					for(PxU32 j=0; j < nbContacts; j++)
					{
						vec3 localPoint1 = vec3(contacts[j].position.x, contacts[j].position.y, contacts[j].position.z) - vec3(tr1.m[12], tr1.m[13], tr1.m[14]);
						vec3 localPoint2 = vec3(contacts[j].position.x, contacts[j].position.y, contacts[j].position.z) - vec3(tr2.m[12], tr2.m[13], tr2.m[14]);

						float r1 = -1;
						if (localPoint1 * vhcl1->getSide() > 0)
						{
							r1 = 1;
						}
						float f1 = -1;
						if (localPoint1 * vhcl1->getDirection() > 0)
						{
							f1 = 1;
						}

						float r2 = -1;
						if (localPoint2 * vhcl2->getSide() > 0)
						{
							r2 = 1;
						}
						float f2 = -1;
						if (localPoint2 * vhcl2->getDirection() > 0)
						{
							f2 = 1;
						}
					
						vhcl1->mContactPoints.push_back(vec3(r1,0,f1));
						vhcl2->mContactPoints.push_back(vec3(r1,0,f1));						
					}
					
				}
			}
			// araba vs kaldirim
			else if (id1 >= 10000 || id2 >= 10000) 
			{
				int id = id1;
				if (id2 >= 10000)
				{
					id = id2;
				}

				Vehicle* vhcl1 = gPhysics->getVehicleByIndex(id - 10000);

				if (vhcl1 != NULL)
				{
					vhcl1->mTouchedSides = true; // used only for crash sound kaldirma carpinca netcez

					PxVehicleWheels& vehicle1 = *mVehicleManager.getVehicleByIndex(id - 10000);
					PxRigidDynamic& vehicleActor1 = *vehicle1.getRigidDynamicActor();			
					vehicleActor1.setLinearDamping(0.25);
					vehicleActor1.setAngularDamping(0.25);

					matrix tr = vhcl1->mChassisTransform;
				
					//vhcl1->mContactPoints.clear();
					for(PxU32 j=0; j < nbContacts; j++)
					{
						vec3 localPoint = vec3(contacts[j].position.x, contacts[j].position.y, contacts[j].position.z) - vec3(tr.m[12], tr.m[13], tr.m[14]);

						float r1 = -1;
						if (localPoint * vhcl1->getSide() > 0)
						{
							r1 = 1;
						}
						float f1 = -1;
						if (localPoint * vhcl1->getDirection() > 0)
						{
							f1 = 1;
						}

						vhcl1->mContactPoints.push_back(vec3(r1,0,f1));						
					}
				}
			}
		}
		
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void CollisionManager::onTrigger(PxTriggerPair* pairs, PxU32 count)
{
	count = count;
}
