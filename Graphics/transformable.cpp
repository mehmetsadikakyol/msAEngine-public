

#include "transformable.h"


	
transformable::transformable()
{
	mVisible = true;
	mTransform.makeIdentity();
	mName = "NoName";
	mId = -1;	    
	mParent = NULL;
		 
	mAnimationTime = 0.0f;
	mAnimationState = STOP;
	mActiveAnimationId = 0;
	mCustomUpdateEnable = true;
		 
	mAnimationSpeed = 1.0f;
	//mCustomUpdate = null;
	
	mCullDisabled = false;
	mCastShadow = false;
	mReceiveShadow = false;
		
}

transformable::~transformable()
{
}

matrix transformable::getGlobalTransform() 
{
	if (mParent != NULL)
	{
		matrix matRet = mParent->getGlobalTransform() * mTransform;
		return matRet;
	}
	return mTransform;
}
	
matrix transformable::getTransform() 
{
	return mTransform;
}

	
void transformable::setTransform(matrix transform) 
{
	mTransform = transform;
}

void  transformable::addAnimation(animationSet* a)
{
	mAnimationList.push_back(a);
}
	 
animationSet* transformable::getAnimation(int index)
{
	return mAnimationList[index];
}
	 
int  transformable::getNumberOfAnimations()
{
	return mAnimationList.size();
}

transformable* transformable::getParent() 
{
	return mParent;
}

void transformable::setParent(transformable* parent) 
{
	mParent = parent;
}

float transformable::getAnimationTime() 
{
	return mAnimationTime;
}

	
void transformable::setAnimationTime(float animationTime)
{
	mAnimationTime = animationTime;
}

int transformable::getAnimationState() 
{
	return mAnimationState;
}

void transformable::setAnimationState(int animationState) 
{
	mAnimationState = animationState;
}

int transformable::getActiveAnimationId() 
{
	return mActiveAnimationId;
}

void transformable::setActiveAnimationId(int animationId)
{
	mActiveAnimationId = animationId;
}
	
void transformable::advanceAnimation(float deltaTime)
{

		
	if (getParent() != NULL)
	{
		mAnimationTime += deltaTime * 30.0f * mAnimationSpeed;	

		
		if (!getParent()->getAnimation(mActiveAnimationId)->mLoopAnimation && mAnimationTime >= (getParent()->getAnimation(mActiveAnimationId)->getNumberOfFrames() - 1))
		{
			mAnimationTime = getParent()->getAnimation(mActiveAnimationId)->getNumberOfFrames() - 1.001f;			
			if(mAnimationTime < 0)
			{
				mAnimationTime = 0;
			}
			setAnimationState(STOP);
		}
		
				
		if (getParent()->getAnimation(mActiveAnimationId)->mLoopAnimation && mAnimationTime >= (getParent()->getAnimation(mActiveAnimationId)->getNumberOfFrames() ))
		{
			while( mAnimationTime >= getParent()->getAnimation(mActiveAnimationId)->getNumberOfFrames())
			 mAnimationTime -= getParent()->getAnimation(mActiveAnimationId)->getNumberOfFrames();
		}
	
		
	}
}

bool transformable::getCustomUpdateEnable()
{
	return mCustomUpdateEnable;
}

void transformable::setCustomUpdateEnable(bool customUpdateEnable)
{
	mCustomUpdateEnable = customUpdateEnable;
}

int transformable::getId()
{
	return mId;
}
	
void transformable::setId(int id)
{
	mId = id;
}

sphere transformable::getBoundingSphere()
{
	return mBoundingSphere;
}
	
box transformable::getBoundingBox()
{
	return mBoundingBox;
}
	/*

	
	public void setCustomUpdateEvent(Object object, String methodName)
	{
		mCustomUpdate = new virtualMethod(object, methodName);
	}

	
	


	 */
