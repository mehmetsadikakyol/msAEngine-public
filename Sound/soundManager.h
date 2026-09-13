#pragma once

#include <vector>
#include "../Util/definitions.h"
#include "sound.h"
#include "mediaPlayer.h"



#define MAXSOUNDS 16


class soundManager
{
	
private:

	sound* mSounds[MAXSOUNDS];

	bool mPaused[MAXSOUNDS];

	bool mPausedExternal[MAXSOUNDS];

	bool mEnabled;

	

public:

	soundManager();

	void addSound(int index, const char* fileName, float voice, bool looped = false, bool repeatable = false);

	void changePitch(int index, float pitch);

	void changeGain(int index, float gain);

	void playSound(int index);

	void pauseSound(int index);

	void stopSound(int index);

	bool isSoundPlaying(int index);

	void stopAllSounds();

	void pauseLoopedSounds();

	void resumeLoopedSounds();

	void clear();

	void setEnabled(bool val);

	float getGain(int index);

	void addMedia(const char* fileName);

	void playMediaPlayer();

	void pauseMediaPlayer();

	void clearMediaPlayer();

	mediaPlayer* mMediaPlayer;
};

