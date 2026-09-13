#include "sound.h"
#include "../Util/glUtil.h"
#include "math.h"



float gain_to_attenuation( float gain )
{
    return gain < 0.01F ? -96.0F : 20 * log10( gain );
}


#ifdef IS_ANDROID

std::vector<sound*> gSoundList;
// engine interfaces

extern SLEngineItf mEngine;
// output mix interfaces
extern SLObjectItf mOutputMixObj;

// this callback handler is called every time a buffer finishes playing
void bqPlayerQueueCallback(SLAndroidSimpleBufferQueueItf bq, void *context)
{
	//if (context == NULL) // handle
	for (int i = 0; i < gSoundList.size(); i ++)
	{
		sound* mSound = gSoundList[i];

		if (bq == mSound->mPlayerQueue)
		{
			if (!mSound->mLooped)
			{
				mSound->isPlaying = false;
				(*mSound->mPlayer)->SetPlayState(mSound->mPlayer, SL_PLAYSTATE_STOPPED);
				(*mSound->mPlayerQueue)->Clear(mSound->mPlayerQueue);   // remove any sound from buffer
				(*mSound->mPlayerQueue)->Enqueue(mSound->mPlayerQueue, mSound->mWaveBuffer->buffer, mSound->mWaveBuffer->bufferSize);
			}
			else
			{
				(*mSound->mPlayerQueue)->Clear(mSound->mPlayerQueue);   // remove any sound from buffer
				(*mSound->mPlayerQueue)->Enqueue(mSound->mPlayerQueue, mSound->mWaveBuffer->buffer, mSound->mWaveBuffer->bufferSize);
			}
			break;
		}
	}
}

#endif

sound::sound(wavBuffer* buf, float voice, bool looped, bool repeatable)
{
	mWaveBuffer = buf;
	mLooped = looped;
	mVoice = voice;

	mRepeatable = repeatable;

#if defined(IS_PC) | defined(IS_IOS)



	if (mWaveBuffer->bitsPerSample == 16)
	{
		if (mWaveBuffer->numChannels == 2)
			alformat = AL_FORMAT_STEREO16;
	    else
	        alformat = AL_FORMAT_MONO16;
	}
	else
	{
		if (mWaveBuffer->numChannels == 2)
			alformat = AL_FORMAT_STEREO8;
		else
			alformat = AL_FORMAT_MONO8;
	}


	/* Generate the buffers and source */
	alGenBuffers(1, &albuffer);

	alBufferData(albuffer, alformat, mWaveBuffer->buffer, mWaveBuffer->bufferSize, mWaveBuffer->sampleRate);

	alGenSources(1, &alsource);

	//alSourceQueueBuffers(alsource, 1, &albuffer);

	alSourcei(alsource, AL_BUFFER, albuffer);
	alSourcef(alsource, AL_GAIN, mVoice);

	// Position of the source sound.
	//ALfloat SourcePos[] = { 0.0, 0.0, 0.0 };

	// Velocity of the source sound.
	//ALfloat SourceVel[] = { 0.0, 0.0, 0.1 };

	// Position of the listener.
	//ALfloat ListenerPos[] = { 0.0, 0.0, 0.0 };

	// Velocity of the listener.
	//ALfloat ListenerVel[] = { 0.0, 0.0, 0.0 };

	// Orientation of the listener. (first 3 elements are "at", second 3 are "up")
	//ALfloat ListenerOri[] = { 0.0, 0.0, -1.0,  0.0, 1.0, 0.0 };



	//alSourcef (Source, AL_PITCH,    1.0f     );
	//alSourcefv(Source, AL_POSITION, SourcePos);
	//alSourcefv(Source, AL_VELOCITY, SourceVel);

	//alListenerfv(AL_POSITION,    ListenerPos);
	//alListenerfv(AL_VELOCITY,    ListenerVel);
	//alListenerfv(AL_ORIENTATION, ListenerOri);


	if (mLooped)
	alSourcei (alsource, AL_LOOPING,  AL_TRUE);

#endif


#ifdef IS_ANDROID

	  mPlayer = NULL;
	  // TODO : better loop and gain implementation
	  SLresult lRes;
	  // Set-up sound audio source.
	  SLDataLocator_AndroidSimpleBufferQueue lDataLocatorIn;
	  lDataLocatorIn.locatorType = SL_DATALOCATOR_ANDROIDSIMPLEBUFFERQUEUE;
	  lDataLocatorIn.numBuffers = 1;   // 1 buffer for a one-time load
	  // analyze and set correct PCM format
	  SLDataFormat_PCM lDataFormat;
	  lDataFormat.formatType = SL_DATAFORMAT_PCM;

	  lDataFormat.numChannels = mWaveBuffer->numChannels;     // etc. 1,2
	  lDataFormat.samplesPerSec = mWaveBuffer->sampleRate * 1000;   // etc. 44100 * 1000
	  lDataFormat.bitsPerSample = mWaveBuffer->bitsPerSample;   // etc. 16
	  lDataFormat.containerSize = mWaveBuffer->bitsPerSample;
	  lDataFormat.channelMask = SL_SPEAKER_FRONT_CENTER;
	  lDataFormat.endianness = SL_BYTEORDER_LITTLEENDIAN;

	  SLDataSource lDataSource;
	  lDataSource.pLocator = &lDataLocatorIn;
	  lDataSource.pFormat = &lDataFormat;

	  SLDataLocator_OutputMix lDataLocatorOut;
	  lDataLocatorOut.locatorType = SL_DATALOCATOR_OUTPUTMIX;
	  lDataLocatorOut.outputMix = mOutputMixObj;

	  SLDataSink lDataSink;
	  lDataSink.pLocator = &lDataLocatorOut;
	  lDataSink.pFormat = NULL;

	  const SLInterfaceID lSoundPlayerIIDs[] = { SL_IID_PLAY, SL_IID_ANDROIDSIMPLEBUFFERQUEUE, SL_IID_VOLUME, SL_IID_PLAYBACKRATE, SL_IID_SEEK};
	  const SLboolean lSoundPlayerReqs[] = { SL_BOOLEAN_TRUE, SL_BOOLEAN_TRUE , SL_BOOLEAN_TRUE, SL_BOOLEAN_TRUE, SL_BOOLEAN_FALSE};
	  lRes = (*mEngine)->CreateAudioPlayer(mEngine, &mPlayerObj, &lDataSource, &lDataSink, 5, lSoundPlayerIIDs, lSoundPlayerReqs);
	  if (lRes != SL_RESULT_SUCCESS) { return; }
	  lRes = (*mPlayerObj)->Realize(mPlayerObj, SL_BOOLEAN_FALSE);
	  if (lRes != SL_RESULT_SUCCESS) { return; }
	  lRes = (*mPlayerObj)->GetInterface(mPlayerObj, SL_IID_PLAY, &mPlayer);
	  if (lRes != SL_RESULT_SUCCESS) { return; }



	  lRes = (*mPlayerObj)->GetInterface(mPlayerObj, SL_IID_ANDROIDSIMPLEBUFFERQUEUE, &mPlayerQueue);
	  if (lRes != SL_RESULT_SUCCESS) { return; }
	  lRes = (*mPlayerObj)->GetInterface(mPlayerObj, SL_IID_SEEK, &mPlayerSeek);
	  if (lRes != SL_RESULT_SUCCESS)
	  {
		  mPlayerSeek = NULL;
		  LOGE("SL_IID_SEEK is not supported");
	  }

	  // register callback on the buffer queue

	  /*if (mLooped && mPlayerSeek != NULL)
	  {
	   	   (*mPlayer)->GetDuration(mPlayer, &msec);
		  (*mPlayerSeek)->SetLoop(mPlayerSeek, SL_BOOLEAN_FALSE, 0, SL_TIME_UNKNOWN);
	  }
	  else*/
	  {
		  lRes = (*mPlayerQueue)->RegisterCallback(mPlayerQueue, bqPlayerQueueCallback, NULL);
		  if (lRes != SL_RESULT_SUCCESS) { return; }
		  lRes = (*mPlayer)->SetCallbackEventsMask(mPlayer, SL_PLAYEVENT_HEADATEND);
		  if (lRes != SL_RESULT_SUCCESS) { return; }
	  }


	  lRes = (*mPlayerObj)->GetInterface(mPlayerObj, SL_IID_VOLUME, &mPlayerVolume);
	  if (lRes != SL_RESULT_SUCCESS)
	  {
		  mPlayerVolume = NULL;
		  LOGE("SL_IID_VOLUME is not supported");
	  }
	  else
	  {

			(*mPlayerVolume)->SetVolumeLevel(mPlayerVolume,  (SLmillibel)(gain_to_attenuation( mVoice ) * 100));
	  }


	  lRes = (*mPlayerObj)->GetInterface(mPlayerObj, SL_IID_PLAYBACKRATE, &mPlayerRate);
	  if (lRes != SL_RESULT_SUCCESS)
	  {
		  mPlayerRate = NULL;
		  LOGE("SL_IID_PLAYBACKRATE is not supported");
	  }



	  // ..fetch the data in 'audio->data' from opened FILE* stream and set 'datasize'

	  // feed the buffer with data
	  lRes = (*mPlayerQueue)->Clear(mPlayerQueue);   // remove any sound from buffer
	  lRes = (*mPlayerQueue)->Enqueue(mPlayerQueue, mWaveBuffer->buffer, mWaveBuffer->bufferSize);

	  isPlaying = false;

	  gSoundList.push_back(this);
#endif
}

void sound::release()
{
	delete [] mWaveBuffer->buffer;
	mWaveBuffer->buffer = NULL;
}