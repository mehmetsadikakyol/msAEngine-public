#pragma once

#include <vector>
#include "../Util/definitions.h"
#include "../Util/fileManager.h"

#include "sound.h"

#define MAXMEDIA 4

class mediaPlayer
{
	
private:

	sound* mSounds[MAXMEDIA];

	bool mSoundsPlayed[MAXMEDIA];

	int mCurrentPlayIndex;

	bool mActive;

	bool mEnabled;

public:

	mediaPlayer();

	void clear();

	void addMedia(sound* snd);
	
	void setEnabled(bool val);

	void play();

	void pause();

	bool isSoundPlaying();

	void update();
	

};

