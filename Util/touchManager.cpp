#include "touchManager.h"
#include "glUtil.h"


	
touchManager::touchManager()
{
	mLeaved = false;
	mTouched = false;
		


	mTouchPointX = mTouchPointY = 0.0f;
	mLeavePointX = mLeavePointY = 0.0f;
	
	mSensorX = mSensorY = mSensorZ = 0.0f;
	mSmoothSensorX = mSmoothSensorY = mSmoothSensorZ = 0.0f;

	//mKalmanAccX = new kalmanFilter(0.0, 0.022, 0.0117);
	//mKalmanAccY = new kalmanFilter(0.0, 0.022, 0.0117);
	//mKalmanAccZ = new kalmanFilter(0.0, 0.022, 0.0117);

	mKalmanAccX = new kalmanFilter(0.0, 0.022, 0.0087);
	mKalmanAccY = new kalmanFilter(0.0, 0.022, 0.0087);
	mKalmanAccZ = new kalmanFilter(0.0, 0.022, 0.0087);

	mKalmanSmoothAccX = new kalmanFilter(0.0, 0.022, 0.817);
	mKalmanSmoothAccY = new kalmanFilter(0.0, 0.022, 0.817);
	mKalmanSmoothAccZ = new kalmanFilter(0.0, 0.022, 0.817);



	for (int i = 0; i < 4; i++)
	{
		mTouchPid[i] = -1;
		mDeltaX[i] = 0.0f;
		mDeltaY[i] = 0.0f;
		mDeltaXPerFrame[i] = 0.0f;
		mDeltaYPerFrame[i] = 0.0f;
		mMovePointX[i] = -1.0f;
		mMovePointY[i] = -1.0f;
		mTotalTime[i] = 0.0f;
		mTotalDeltaX[i] = 0.0f;
		mTotalDeltaY[i] = 0.0f;
		mSpeedX[i] = 0.0;
		mSpeedY[i] = 0.0;
		mTouchOnComponent[i] = false;
	}

}

void touchManager::updateSensor(float x, float y, float z, bool updateSmooth)
{
    mX = x;
    mY = y;
    mZ = z;

    mSmoothSensorX = (float) mKalmanSmoothAccX->update(x);
    mSmoothSensorY = (float) mKalmanSmoothAccY->update(y);
    mSmoothSensorZ = (float) mKalmanSmoothAccZ->update(z);

    mSensorX = (float) mKalmanAccX->update(x);
    mSensorY = (float) mKalmanAccY->update(y);
    mSensorZ = (float) mKalmanAccZ->update(z);

}



void touchManager::update(int action, int pid, float screenX, float screenY)
{
	float deltaX, deltaY;
	
	mPid = pid;

	//LOGE("action pid  %i %i", action, pid);

	switch(action)
	{
		case ACTION_DOWN:
		
			mTouchPointX = screenX; 
            mTouchPointY = screenY; 
            mTouched = true; 
            mLeaved = false; 
           
			for (int i = 0; i < 4; i++)
			{
				if (mTouchPid[i] == -1)
				{
            		mTouchPid[i] = pid;
            		mMoveTouchPointX[i] = mTouchPointX;
            		mMoveTouchPointY[i] = mTouchPointY;
					mTouchOnComponent[i] = false;
					break;
                }
			}

		break;
		
		case ACTION_MOVE:


			deltaX = 0.0f;
            deltaY = 0.0f;
			for (int i = 0; i < 4; i++)
			{
				if (mTouchPid[i] == pid)
				{
            	
					if (mMovePointX[i] <= 0.0f)
					{
						deltaX = screenX - mMoveTouchPointX[i];
						deltaY = screenY - mMoveTouchPointY[i];
					}
					else
					{
						deltaX = screenX - mMovePointX[i];
						deltaY = screenY - mMovePointY[i];
					}

					mMovePointX[i] = screenX;
					mMovePointY[i] = screenY;

					mDeltaX[i] = deltaX;
					mDeltaY[i] = deltaY;

					mDeltaXPerFrame[i] += deltaX;
					mDeltaYPerFrame[i] += deltaY;

					break;
				}
			}
            	 		
		
			
		break;
		
		case ACTION_UP:
		
			mLeavePointX = screenX; 
            mLeavePointY = screenY; 
            mLeaved = true; 
            mTouched = false; 

			for (int i = 0; i < 4; i++)
			{
				if (mTouchPid[i] == pid)
				{            		
            		mMovePointX[i] = -1.0f;
					mMovePointY[i] = -1.0f;
            		mTouchPid[i] = -1;
            		mDeltaXPerFrame[i] = 0.0f;
            		mDeltaYPerFrame[i] = 0.0f;
            		mTotalTime[i] = 0.0f;
            		mTotalDeltaX[i] = 0.0f;
            		mTotalDeltaY[i] = 0.0f;
            		mSpeedX[i] = 0.0;
            		mSpeedY[i] = 0.0;


					//break;
				}
			}
		break;
	};
}
	
