#pragma once

#include "../Util/touchManager.h"

#include <vector>
#include <string>

//#define SCREEN_SHOT_MODE 1


class InputCommand
{
	public:

		int mCommandId;
		int mPid;
		float mParam1;
		float mParam2;
		float mParam3;
};

class msAgame {
	
public:

	
	msAgame();
	   
	virtual void step() = 0;
	
	virtual void prestep() = 0;
	
	virtual void poststep() = 0;
	
	virtual void restoreGPUdatas() = 0;
	
	virtual void initGPU() = 0;

	virtual void init(int w, int h) = 0;
	
	virtual void load() = 0;
	
	virtual void backPressed() = 0;
	
	virtual void surfaceCreated() = 0;
	
	virtual void onTouchDown(touchManager* tm) = 0;
	
	virtual void onTouchMove(touchManager* tm) = 0;
	
	virtual void onTouchUp(touchManager* tm) = 0;

	virtual void onSensorChanged(touchManager* tm) = 0;

	virtual void renderPreBuffers() = 0;

	virtual void setSurfaceDirty() = 0;

	virtual void processNetwork() = 0;
	
	virtual void postProcessNetwork() = 0;


	virtual bool canResume() = 0;

	virtual void resume() = 0;

	virtual bool phyCanStep() = 0;

	void processInputs();

	void renderInitImage(bool applyBloomThreshold = true, int index = 0);

	virtual void playInitSound() = 0;

    bool mGamePaused;

    bool mInited;

    std::string mSavePath;

    std::vector<InputCommand> mCommandList;

	std::string mRequestedSavedGameName;

    image* mInitImage;
	image* mInitImage2;
    image* mInitImageBack;

    bool mPaused;

    bool mPhyPaused;

	bool mTutorialPaused;

	float mPauseScreenFactor;

    int mInitImageRenderCountWhileLoading;

    int mBuyProcessActive;
    // general requests
	int reqNickNameEditVisibility;
	int reqLikeFace;
	int reqRateUs;
	int reqWatchVideo;
	int reqMoreapps;
	int reqBanner;
	int reqInterstitial;
	int reqInterstitial2;
	int reqShare;
    int reqRestorePurchases;

	int reqInAppPurchase1; // this may be extended

	int mLikeOperation;

	int reqSaveLoad;
	int reqSave;
	int reqLoad;


};
