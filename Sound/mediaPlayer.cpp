#include "mediaPlayer.h"


mediaPlayer::mediaPlayer()
{

	for (int i = 0; i < MAXMEDIA; i++)
	{
		mSounds[i] = NULL;		
		mSoundsPlayed[i] = false;
	}
    
	mCurrentPlayIndex = -1;
	mActive = false;
	mEnabled = false;
}

void mediaPlayer::play()
{
	if (!mEnabled)
		return;

	if (mCurrentPlayIndex < 0)
	{
		std::vector<int> indices;
		for (int i = 0; i < MAXMEDIA; i++)
		{
			if (mSounds[i] != NULL)		
			{
				indices.push_back(i);				
			}
		}

		int r = rand() % indices.size();
		mCurrentPlayIndex = indices[r];

	}

	sound* snd = mSounds[mCurrentPlayIndex];

	if (snd == NULL)
		return;

	if (snd->mRepeatable || !isSoundPlaying())
	{
#if defined(IS_PC) | defined(IS_IOS)
		alSourcePlay(snd->alsource);
#endif

#ifdef IS_ANDROID
		if (snd->mPlayer == NULL)
			return;

		(*snd->mPlayer)->SetPlayState(snd->mPlayer, SL_PLAYSTATE_PLAYING);
		snd->isPlaying = true;
#endif
	}

	mSoundsPlayed[mCurrentPlayIndex] = true;
	mActive = true;
}

void mediaPlayer::setEnabled(bool val)
{
	mEnabled = val;
}

void mediaPlayer::pause()
{

	if (!mActive)
		return;

	mActive = false;

	if (mCurrentPlayIndex < 0)
	{
		return;
	}

	sound* snd = mSounds[mCurrentPlayIndex];

	if (snd == NULL)
		return;

	if (isSoundPlaying())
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
	}

}

void mediaPlayer::clear()
{
	pause();
	mCurrentPlayIndex = -1;

	for (int i = 0; i < MAXMEDIA; i++)
	{
		if (mSounds[i] != NULL)		
		{
			mSounds[i]->release();
			delete mSounds[i];
			mSounds[i] = NULL;
		}
	}

}

void mediaPlayer::addMedia(sound* snd)
{
	for (int i = 0; i < MAXMEDIA; i++)
	{
		if (mSounds[i] == NULL)		
		{
			mSounds[i] = snd;
			break;
		}
	}
}

bool mediaPlayer::isSoundPlaying()
{
	if (mCurrentPlayIndex < 0)
	{
		return false;
	}

	sound* snd = mSounds[mCurrentPlayIndex];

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

void mediaPlayer::update()
{
	if (mActive)
	{
		if (!isSoundPlaying())
		{
			std::vector<int> indices;
			for (int i = 0; i < MAXMEDIA; i++)
			{
				if (mSounds[i] != NULL && !mSoundsPlayed[i])		
				{
					indices.push_back(i);				
				}
			}

			if (indices.size() > 0)
			{
				int r = rand() % indices.size();
				mCurrentPlayIndex = indices[r];
			}
			else
			{
				mCurrentPlayIndex = -1;
				for (int i = 0; i < MAXMEDIA; i++)
				{			
					mSoundsPlayed[i] = false;
				}
			}
			play();

		}

	}
}
