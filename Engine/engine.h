#pragma once

#include "../Util/vec3.h"
#include "../Util/mathUtil.h"
#include "../Util/fileManager.h"
#include "../Util/touchManager.h"
#include "../Graphics/renderer.h"
#include "../Gui/guiManager.h"
#include "../Gui/image.h"
#include "../Gui/button.h"
#include "../Gui/label.h"
#include "../Sound/soundManager.h"

#include "../Physics/Physics.h"

#include "msAgame.h"

class engine {

public:

	static engine* getInstance();

	void step();

	void restoreGPUdatas();

	static void deleteInstance();

	void setGame(msAgame* game);

	static engine *mEngine;

	renderer* mRenderer;

	guiManager* mGuiManager;

	soundManager* mSoundManager;

	touchManager* mTouchManager;

	msAgame* mGame;
#ifndef DISABLE_PHYSICS
	Physics* mPhysics;
#endif

	bool mSurfaceCreated;

	void pause();

	void resume();

	bool mPaused;

	int renderCountOfInitialImage;

private:

	engine();

	bool mInitStatus;
	bool mInitImageRendered;
	float mInitImageElapsedTime;



};
