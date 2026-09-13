#include "emitter.h"
#include "../Util/glUtil.h"
#include "../Util/fileManager.h"
#include "renderer.h"
#include "shaderDB.h"




//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
emitter::emitter()
{	
	setOffsetPos(vec3(0,0,0));

	mPeriodLifeTime = 0.0f;

	mEffectBillboard = new billboard(1.0f, 1.0f); 
	mEffectBillboard->setActiveTextureIndex(0);

	mReseted = false;
	mActive = true;

	mOffsetType = OffsetType_Relative;
	mSpeedReducementEnabled = true;

	// todo : make parametric
	/*mEffectBillboard->setColor(vec3(0.32, 0.32, 0.38));
	/////////////////////////////////////////////////////////////////////
	mPositionNoiseRadius = 0.125f; // dagitim yaricapi

	mSpeedNoiseRadius = 0.25f; // hiz bozulmasi
	/////////////////////////////////////////////////////////////////////
	mScaleSpeed = 2.0;

	mScale= 0.5;

	mScaleNoiseRadius = 0.125f;

	mScaleSpeedNoiseRadius = 0.25f;
	/////////////////////////////////////////////////////////////////////

	mRotationSpeed = 0.0;

	mRotationSpeedNoise = 0.1;
	/////////////////////////////////////////////////////////////////////

	mParticleCreatePeriod = 0.025f; // her frame 1 tane :)

	mParticleCountPerPeriod = 4; // her peiodta ne kadar particle cikacagi

	mParticleLifeTime = 0.25f; // bir particlein kac saniye yasayacagi

	mLifeTimeNoise = 0.1f;*/


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
emitter::~emitter()
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::setParent(transformable* t)
{
	mParent = t;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::resetParentPos()
{
	mReseted = true;
	mResetTimer = 0.4f;
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::setBlendType(BlendType bt)
{
	mEffectBillboard->setBlendType(bt);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::setFragmentShaderSource(const char *source)
{
	mEffectBillboard->setFragmentShaderSource(source);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::setActive(bool act)
{
	mActive = act;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::createGPUdatas(bool wrap)
{
	mEffectBillboard->createGPUdatas(wrap);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::setDepthWrite(bool val)
{
	mEffectBillboard->mDisableDepthWrite  = !val;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::addTexture(std::string fname)
{	
	mEffectBillboard->addTexture(fname);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::setOffsetPos(vec3 pos)
{
	mOffsetPos = pos;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::update(float dt)
{
	
	mPeriodLifeTime += dt;

	for (int i = 0; i < mParticles.size(); i++)
	{
		mParticles[i].update(dt, mSpeedReducementEnabled);

		if (mParticles[i].getRemaningTime() <= 0.0f)
		{
			//remove
			mParticles.erase(mParticles.begin() + i, mParticles.begin() + i + 1);
			i--;
			continue;
		}
	}

	if (mReseted )
	{
		mResetTimer -= dt;
		if (mResetTimer < 0.0)
		{
			mReseted = false;
			if (mParent != NULL)
			{
				matrix m = mParent->getGlobalTransform();

				mParentPrePos.set(m.m[12], m.m[13], m.m[14]);		
			}
		}
	}
	if (mParent != NULL)
	{
		matrix m = mParent->getGlobalTransform();
	
		if (mPeriodLifeTime >= mParticleCreatePeriod && !mReseted /*&& !renderer::getInstance()->mSuperSlowMotion*/ && mActive)
		{
			
			mPeriodLifeTime = 0.0;

			
			vec3 parentPos(m.m[12], m.m[13], m.m[14]);			
			vec3 speed = parentPos - mParentPrePos;
	
			vec3 pos;
			if (mOffsetType == OffsetType_Absolute)
			{
				pos = parentPos + mOffsetPos;
			}
			else
			{
				pos = mathUtil::transformVec3(mOffsetPos, m);
			}

			for (int i = 0; i < mParticleCountPerPeriod; i++)
			{
				particle p;

				int rposx = rand() % 200 - 100;
				int rposy = rand() % 200 - 100;
				int rposz = rand() % 200 - 100;

				float rfposx = ((float)rposx / 100.0f);
				float rfposy = ((float)rposy / 100.0f);
				float rfposz = ((float)rposz / 100.0f);

				float rspeedx = rand() % 200 - 100;
				float rspeedy = rand() % 200 - 100;
				float rspeedz = rand() % 200 - 100;

				float rfspeedx = ((float)rspeedx / 100.0f);
				float rfspeedy = ((float)rspeedy / 100.0f);
				float rfspeedz = ((float)rspeedz / 100.0f);
				

				// todo : here we add some randomization to life, scale, pos and rotate
				p.setPos(vec3(pos.x + rfposx * mPositionNoiseRadius, pos.y + rfposy * mPositionNoiseRadius, pos.z + rfposz * mPositionNoiseRadius));
				p.setSpeed(vec3((speed.x + rfspeedx * mSpeedNoiseRadius) / dt, (speed.y + rfspeedy * mSpeedNoiseRadius) / dt, (speed.z + rfspeedz * mSpeedNoiseRadius) / dt));
			
				int rscale = rand() % 200 - 100;
				int rscalespeed = rand() % 200 - 100;

				float rfscale = ((float)rscale / 100.0f);
				float rfscalespeed = ((float)rscalespeed / 100.0f);				
				

				p.setScale(mScale + rfscale * mScaleNoiseRadius);
				p.setScaleSpeed(mScaleSpeed + rfscalespeed * mScaleSpeedNoiseRadius);

				int rrot = rand() % 200 - 100;
				int rrotspeed = rand() % 200 - 100;

				float rfrot = ((float)rrot / 100.0f);
				float rfrotspeed = ((float)rrotspeed / 100.0f);				

				p.setAngle(rfrot * 3.14f);
				p.setAngleSpeed(mRotationSpeed + rfrotspeed * mRotationSpeedNoise);


				int rlife = rand() % 200 - 100;				
				float rflife = ((float)rlife / 100.0f); 				

				p.setLifeTime(mParticleLifeTime + rflife * mLifeTimeNoise);


				mParticles.push_back(p);
			}

		
		}
	 
		
		mParentPrePos.set(m.m[12], m.m[13], m.m[14]);
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void emitter::render( camera* cam)
{

	vec3 poscam = cam->mPosition;

	int size = mParticles.size();

	if (size == 0)
	{
		return;
	}

	for (int i = 0; i < size - 1; i++)
	{

		for (int k = i + 1; k < size; k++)
		{
			vec3 posi = mParticles[i].getPos();
			vec3 posk = mParticles[k].getPos();

			float disti = (poscam - posi).length();
			float distk = (poscam - posk).length();

			if (disti < distk)
			{
				particle temp = mParticles[i];
				mParticles[i] = mParticles[k];
				mParticles[k] = temp;
			}

		}

	}


	for (int i = 0; i < mParticles.size() ; i++)
	{
		mEffectBillboard->setPos(mParticles[i].getPos());
		mEffectBillboard->setScale(mParticles[i].getScale(), mParticles[i].getScale());
		mEffectBillboard->setAngle(mParticles[i].getAngle());
		mEffectBillboard->setLife(pow(mParticles[i].getRemaningTime() / mParticles[i].getLifeTime(), 1.0));
		mEffectBillboard->render(cam);
	}


}
	

