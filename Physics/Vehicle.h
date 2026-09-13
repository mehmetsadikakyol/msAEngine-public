#pragma once

#include <vector>
#include "../Util/mathUtil.h"
#include "../Graphics/model.h"
#include "../Util/vec2.h"
#include "../Util/interpolater.h"


#define FAKE_SPEED_SCALE 1.3

//Tire types.
enum TIRE_TYPE
{
	TIRE_TYPE_AI_FRONT_LEFT=0,
	TIRE_TYPE_AI_FRONT_RIGHT=1,
	TIRE_TYPE_AI_REAR_LEFT=2,
	TIRE_TYPE_AI_REAR_RIGHT=3,
	TIRE_TYPE_USER_FRONT_LEFT=4,
	TIRE_TYPE_USER_FRONT_RIGHT=5,
	TIRE_TYPE_USER_REAR_LEFT=6,
	TIRE_TYPE_USER_REAR_RIGHT=7,
	MAX_NUM_TIRE_TYPES
};


class Vehicle
{

	public:

	enum WheelIndexEnum
		{
			LEFT_FRONT_WHEEL			= 0,
			RIGHT_FRONT_WHEEL			= 1,
			LEFT_BACK_WHEEL				= 2,
			RIGHT_BACK_WHEEL			= 3,
		};

		Vehicle();
		virtual ~Vehicle();

		void setMass(float mass);

		float getMass();

		void setSuspensionHeight(float h);

		float getSuspensionHeight();

		void setWheelOffset(WheelIndexEnum index, vec3 offset);

		vec3 getWheelOffset(WheelIndexEnum index);

		void setChassisModel(model* mdl);

		model* getChassisModel();

		void setWheelModel(WheelIndexEnum index, model* mdl);

		model* getWheelModel(WheelIndexEnum index);

		void setThrottle(float val);

		void setBrake(float val);

		void setSteer(float val);

		float getThrottle();

		float getBrake();

		float getSteer();

		void setTransform(matrix m);

		matrix getTransform();

		bool getDirty();

		void clean();

		vec3 getDirection();

		vec3 getSide();

		void setVehicleIndex(int index);

		int  getVehicleIndex();

		float getForwardSpeed();

		void setForwardSpeed(float val);

		int getCurrentGear();

		float getCurrentRPM();

		float getMaxRPM();

		float getPeakTorque();

		void setMaxRPM(float val);

		void setPeakTorque(float val);

		TIRE_TYPE getFrontLeftTireType();

		void setFrontLeftTireType(TIRE_TYPE val);

		TIRE_TYPE getRearLeftTireType();

		void setRearLeftTireType(TIRE_TYPE val);

		TIRE_TYPE getFrontRightTireType();

		void setFrontRightTireType(TIRE_TYPE val);

		TIRE_TYPE getRearRightTireType();

		void setRearRightTireType(TIRE_TYPE val);

		matrix mActorTransform;

		matrix mChassisTransform;

		matrix mWheelTransforms[4];

		// from ode//////////////////////////////////////////////////////////////////////
		float getMaxSpeed();

		void setMaxSpeed(float val);

		float getAcceleration();

		void setAcceleration(float val);

		float getMaxNitro();

		void setMaxNitro(float val);

		float getHandling();

		void setHandling(float val);
		

		void setUserSteer(float val, float sensoffset);

		bool getNitroExtOn();

		void setNitroExtOn(bool val);

		bool getNitroOn();

		void setNitroOn(bool val);

		float getCurrentNitroSpeed();
		
		float getDistanceTraveled();

		void setDistanceTraveled(float val);
		
		int getOrder();

		void setOrder(int val);

		float getSideSpeed();

		void setSideSpeed(float val);

		float getRemaningNitro();
		
		void addNitro(float val);

		void setDirty();

		void setCurrentNitro(float val);

		bool isDrifting();

		void setDrfiting(bool val);

		float getDistanceTraveledInPreviousFrame();
	
		// from ode//////////////////////////////////////////////////////////////////////
	
        float mNoneSmoothSteer;
        int mLeftDriftCount;
        int mRightDriftCount;
        bool mReturning;
    
    
		bool mTouchingVehicle;
		
		bool mCrushed;

		float mPhyDisabledTime;

		bool mTouchedVehicle;
		bool mTouchedSides;

		bool mUserCar;

		bool mTrafficCar;

		bool mNetworkCar;

		bool mIsInAir;

		bool mOutOfRace;

		bool mCanEnablePhy;

		float mPreCosAngle;

		bool mKnockOut;
		// from ode//////////////////////////////////////////////////////////////////////
		vec3 mVelocityDir;

		std::vector<vec3> mContactPoints;

		
		vec3 mLineerVelocity;

		vec3 mLineerAcc;

		float mDynamicAggresiveness;

	protected:
		
		// ATTRIBUTES
		float mMaxSpeed; // KM/H, 180 - 380 + 2 PER LEVEL

		float mAcceleration;  // Second,  4.8 - 3.0 + 0.04 PER LEVEL

		float mMaxNitro; // KM/H, 15 - 25 + 1 PER LEVEL

		float mHandling; // Gs, 1.136 - 1.288 + 0.011 PER LEVEL

		bool mNitroExtOn;

		bool mNitroOn;

		float mCurrentNitroSpeed;

		float mDistanceTraveled;

		float mDistanceTraveledInPreviousFrame;

		int mOrder;

		float mPreSteer;

		float mSideSpeed;
		bool mDrifting;

		float mCurrentNitro;
		
		// from ode//////////////////////////////////////////////////////////////////////

		int mVehicleIndex;

		float mThrottle;

		float mBrake;

		float mSteer;

		float mMass;

		float mSuspensionHeight;

		model* mChassisModel;

		model* mWheelModels[4];

		vec3 mWheelOffsets[4];

		matrix mTransform;

		bool mDirty;

		vec3 mCarDirection;

		vec3 mCarSideDirection;

		float mForwardSpeed;

		int mCurrentGear;

		float mCurrentRPM;

		float mMaxRPM;

		float mPeakTorque;

		TIRE_TYPE mFrontLeftTireType;

		TIRE_TYPE mRearLeftTireType;

		TIRE_TYPE mFrontRightTireType;

		TIRE_TYPE mRearRightTireType;

		bool mTorqueReset;

		interpolater mAccInterpolater;


};





