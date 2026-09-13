#pragma once

#include <vector>
#include "kalmanFilter.h"


enum {
			ACTION_DOWN = 0,
			ACTION_MOVE = 1,
			ACTION_UP = 2,
			ACTION_SENSOR = 3
	};
		
class touchManager 
{
public:

	int mPid;
	

	bool mTouched;
	bool mLeaved;
	
	float mTouchPointX, mTouchPointY;
	float mLeavePointX, mLeavePointY;
	
	
	float mMoveTouchPointX[4];
	float mMoveTouchPointY[4];
	int mTouchPid[4];
	float mDeltaX[4];
	float mDeltaY[4];
	float mTotalDeltaX[4];
	float mTotalDeltaY[4];
	float mMovePointX[4];
	float mMovePointY[4];
	float mDeltaXPerFrame[4];
	float mDeltaYPerFrame[4];
	float mSpeedX[4];
	float mSpeedY[4];
	float mTotalTime[4];

	bool mTouchOnComponent[4];
	


	float mSmoothSensorX, mSmoothSensorY, mSmoothSensorZ;
	float mSensorX, mSensorY, mSensorZ;
    float mX, mY, mZ;

	kalmanFilter *mKalmanAccX, *mKalmanAccY, *mKalmanAccZ;
	kalmanFilter *mKalmanSmoothAccX, *mKalmanSmoothAccY, *mKalmanSmoothAccZ;

	touchManager();
	
	void update(int action, int pid, float screenX, float screenY);
	
	void updateSensor(float x, float y, float z, bool updateSmooth);


};
