#pragma once

#include <vector>
#include "../Graphics/model.h"
#include "Vehicle.h"


class Physics
{

	public:

		Physics();
		virtual ~Physics();
	
		void initialize();
		void step(double deltaTime);
		void clear();
		void start();

		void executeModuleMessages();

		int createPhyModelCache(model* mdl);
		//int addPhyModelCache(int cacheId, matrix mat);
		void removePhyModelCache(int createdActorId);

		void addModel(model* mdl,int coll_flag, int coll_flag_against);
		void removeModel(model* mdl);

		Vehicle* createEmptyVehicle();
		void addVehicle(Vehicle* pVeh);
		Vehicle* getVehicleByIndex(int index);

		float getTimeScale();
		void setTimeScale(float val);

		void setTypePairFriction(int surfaceType, int tireType, float value);

	protected:

		void initVehicleManager();

		void substep(double deltaTime);

	

};





