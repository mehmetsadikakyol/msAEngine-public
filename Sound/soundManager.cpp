#include "soundManager.h"
#include "../Util/glUtil.h"
#include "math.h"


#if defined(IS_PC) | defined(IS_IOS)

ALCdevice* device = NULL;
ALCcontext* context = NULL;

#endif

#ifdef IS_ANDROID

// engine interfaces
SLObjectItf mEngineObj = NULL;
SLEngineItf mEngine;

// output mix interfaces
SLObjectItf mOutputMixObj = NULL;

#endif



soundManager::soundManager()
{

	mEnabled = true;

	mMediaPlayer = new mediaPlayer();

	for (int i = 0; i < MAXSOUNDS; i++)
	{
		mSounds[i] = NULL;
		mPaused[i] = false;
		mPausedExternal[i] = false;
	}

#if defined(IS_PC) | defined(IS_IOS)

	static const ALint context_attribs[] = { ALC_FREQUENCY, 44100, 0 };

	device = alcOpenDevice(NULL);
	if (!device)
	{
	    //LOGE("Failed to open OpenAL device");
	}

	context = alcCreateContext(device, context_attribs);
    if (!context)
	{
    	//LOGE("Failed to create OpenAL context");
	}
	alcMakeContextCurrent(context);

#endif

#ifdef IS_ANDROID

	  // create OpenSL ES engine
	  SLEngineOption EngineOption[] = {(SLuint32) SL_ENGINEOPTION_THREADSAFE, (SLuint32) SL_BOOLEAN_TRUE};
	  const SLInterfaceID lEngineMixIIDs[] = {SL_IID_ENGINE};
	  const SLboolean lEngineMixReqs[] = {SL_BOOLEAN_TRUE};
	  SLresult res = slCreateEngine(&mEngineObj, 1, EngineOption, 1, lEngineMixIIDs, lEngineMixReqs);
	  res = (*mEngineObj)->Realize(mEngineObj, SL_BOOLEAN_FALSE);
	  res = (*mEngineObj)->GetInterface(mEngineObj, SL_IID_ENGINE, &mEngine);   // get 'engine' interface
	  // create output mix (AKA playback; this represents speakers, headset etc.)
	  res = (*mEngine)->CreateOutputMix(mEngine, &mOutputMixObj, 0,NULL, NULL);
	  res = (*mOutputMixObj)->Realize(mOutputMixObj, SL_BOOLEAN_FALSE);



#endif
}

void soundManager::addMedia(const char* fileName)
{	
	bool looped = false;
	float voice = 0.65;

	wavBuffer* buf =  fileManager::loadWav(fileName);
	sound* snd = new sound(buf, voice, looped, false);
	mMediaPlayer->addMedia(snd);
	
}

void soundManager::playMediaPlayer()
{
	mMediaPlayer->play();
}

void soundManager::pauseMediaPlayer()
{
	mMediaPlayer->pause();
}

void soundManager::clearMediaPlayer()
{
	mMediaPlayer->clear();
}

void soundManager::setEnabled(bool val)
{
	mEnabled = val;
	mMediaPlayer->setEnabled(val);

	if (!mEnabled)
	{
		pauseLoopedSounds();
	}
	else
	{
		resumeLoopedSounds();
	}
}

void soundManager::addSound(int index, const char* fileName, float voice, bool looped, bool repeatable)
{


	wavBuffer* buf =  fileManager::loadWav(fileName);
	sound* snd = new sound(buf, voice, looped, repeatable);
	mSounds[index] = snd;

}

void soundManager::changePitch(int index, float pitch)
{
	sound* snd = mSounds[index];

	if (snd == NULL || !mEnabled)
		return;


#if defined(IS_PC) | defined(IS_IOS)
		alSourcef(snd->alsource, AL_PITCH, pitch);
#endif
#ifdef IS_ANDROID

		int rate = pitch * 1000;
		if (rate < 500)
			rate = 500;
		if (rate > 2000)
			rate = 2000;
		(*snd->mPlayerRate)->SetRate(snd->mPlayerRate, rate);


#endif

}

void soundManager::changeGain(int index, float gain)
{
	sound* snd = mSounds[index];

	if (snd == NULL || !mEnabled)
		return;

	snd->mVoice = gain;


#if defined(IS_PC) | defined(IS_IOS)
		alSourcef(snd->alsource, AL_GAIN, gain);

#endif
#ifdef IS_ANDROID

		if (snd->mPlayerVolume != NULL)
		{
				(*snd->mPlayerVolume)->SetVolumeLevel(snd->mPlayerVolume, (SLmillibel)(gain_to_attenuation( gain ) * 100));
		}

#endif

}


float soundManager::getGain(int index)
{
	sound* snd = mSounds[index];

	if (snd == NULL || !mEnabled)
		return 0.0f;

	return snd->mVoice;
}

void soundManager::playSound(int index)
{
	if (!mEnabled)
	{
		return;
	}

	sound* snd = mSounds[index];

	if (snd == NULL || !mEnabled)
		return;

	if (snd->mRepeatable || !isSoundPlaying(index))
	{
#if defined(IS_PC) | defined(IS_IOS)
		alSourcePlay(snd->alsource);
#endif
#ifdef IS_ANDROID
		if (snd->mPlayer == NULL)
		{
			LOGE("invalid sound source : %i", index);
			return;
		}
		if (!mPaused[index])
		{
			(*snd->mPlayerQueue)->Clear(snd->mPlayerQueue);   // remove any sound from buffer
			(*snd->mPlayerQueue)->Enqueue(snd->mPlayerQueue, snd->mWaveBuffer->buffer, snd->mWaveBuffer->bufferSize);
		}
		(*snd->mPlayer)->SetPlayState(snd->mPlayer, SL_PLAYSTATE_PLAYING);
		snd->isPlaying = true;
#endif
		mPaused[index] = false;
	}
}

void soundManager::pauseSound(int index)
{
	sound* snd = mSounds[index];

	if (snd == NULL)
			return;

	if (isSoundPlaying(index))
	{
#if defined(IS_PC) | defined(IS_IOS)
		alSourcePause(snd->alsource);
	#endif
	
#ifdef IS_ANDROID
		if (snd->mPlayer == NULL)
			return;

		snd->isPlaying = false;
		(*snd->mPlayer)->SetPlayState(snd->mPlayer, SL_PLAYSTATE_PAUSED);
#endif
		mPaused[index] = true;
	}
}

void soundManager::stopSound(int index)
{
	sound* snd = mSounds[index];

	if (snd == NULL)
			return;

	//if (isSoundPlaying(index))
	{
#if defined(IS_PC) | defined(IS_IOS)
		alSourceStop(snd->alsource);
	#endif
	
#ifdef IS_ANDROID
		if (snd->mPlayer == NULL)
			return;


		snd->isPlaying = false;
		(*snd->mPlayer)->SetPlayState(snd->mPlayer, SL_PLAYSTATE_STOPPED);
		(*snd->mPlayerQueue)->Clear(snd->mPlayerQueue);   // remove any sound from buffer
		(*snd->mPlayerQueue)->Enqueue(snd->mPlayerQueue, snd->mWaveBuffer->buffer, snd->mWaveBuffer->bufferSize);
#endif
		mPaused[index] = false;
	}

}

void soundManager::stopAllSounds()
{
	for (int i = 0; i < MAXSOUNDS; i++)
	{
		stopSound(i);
	}
}

bool soundManager::isSoundPlaying(int index)
{
	sound* snd = mSounds[index];

	if (snd == NULL)
		return false;


#if defined(IS_PC) | defined(IS_IOS)

	ALenum state;
	alGetSourcei(snd->alsource, AL_SOURCE_STATE, &state);

	if (state == AL_PLAYING)
		return true;

#endif

#ifdef IS_ANDROID

	return snd->isPlaying;
#endif
	return false;
}

void soundManager::pauseLoopedSounds()
{
	for (int i = 0; i < MAXSOUNDS; i++)
	{
		sound* snd = mSounds[i];
		if (snd != NULL)
		{
			if (snd->mLooped && isSoundPlaying(i))
			{
				pauseSound(i);
				mPausedExternal[i] = true;
			}
		}
	}
}

void soundManager::resumeLoopedSounds()
{
	for (int i = 0; i < MAXSOUNDS; i++)
	{
		sound* snd = mSounds[i];
		if (snd != NULL)
		{
			if (snd->mLooped && mPaused[i] && mPausedExternal[i])
			{
				playSound(i);
				mPausedExternal[i] = false;
			}
		}
	}
}

void soundManager::clear()
{

#if defined(IS_PC) | defined(IS_IOS)
	for (int i = 0; i < MAXSOUNDS; i++)
	{
		sound* snd = mSounds[i];
		if (snd != NULL)
		{
			alDeleteSources(1, &snd->alsource);
			alDeleteBuffers(1, &snd->albuffer);
			delete [] snd->mWaveBuffer->buffer;
		}
	}

	if (context)
	{
	    alcMakeContextCurrent(NULL);
	    alcDestroyContext(context);
	}

	if (device)
    {
	    alcCloseDevice(device);
	}
#endif

#ifdef IS_ANDROID

	for (int i = 0; i < MAXSOUNDS; i++)
	{
		sound* snd = mSounds[i];
		if (snd != NULL)
		{
			(*snd->mPlayerObj)->Destroy(snd->mPlayerObj);
			delete [] snd->mWaveBuffer->buffer;
		}
	}

	(*mEngineObj)->Destroy(mEngineObj);

#endif

}




