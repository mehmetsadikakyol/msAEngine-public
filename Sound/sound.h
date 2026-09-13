#pragma once

#include <vector>
#include "../Util/definitions.h"
#include "../Util/fileManager.h"

#ifdef IS_ANDROID

#include <SLES/OpenSLES.h>
#include <SLES/OpenSLES_Android.h>

#endif

#ifdef IS_IOS

#include <OpenAL/al.h>
#include <OpenAL/alc.h>

#endif

#ifdef IS_PC

#include <al.h>
#include <alc.h>

#endif

float gain_to_attenuation( float gain );



class sound
{
	
private:

	

public:

	sound(wavBuffer* buf, float voice, bool looped, bool repeatable);
	
	wavBuffer* mWaveBuffer;
	bool mLooped;
	float mVoice;
	bool mRepeatable;


	void release();

#if defined(IS_PC) | defined(IS_IOS)

	ALuint alsource;
	ALuint albuffer;

	/* The format of the output stream */
	ALenum alformat;

#endif


#ifdef IS_ANDROID

	// buffer queue player interfaces
	SLObjectItf mPlayerObj;
	SLPlayItf mPlayer;
	SLAndroidSimpleBufferQueueItf mPlayerQueue;

	SLVolumeItf mPlayerVolume;
	SLPlaybackRateItf mPlayerRate;
	SLSeekItf mPlayerSeek;

	bool isPlaying;

	 SLmillisecond msec;
#endif
};

