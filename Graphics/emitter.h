#pragma once

#include "../Util/definitions.h"

#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif

 
#include "../Graphics/surface.h"
#include "../Graphics/transformable.h"
#include "../Graphics/particle.h"
#include "../Graphics/camera.h"
#include "../Graphics/billboard.h"



enum OffsetType
{
	OffsetType_Relative = 0,
	OffsetType_Absolute = 1
};


class emitter 
{
	

public :

	
	emitter();
	
	virtual ~emitter();

	virtual void createGPUdatas(bool wrap = false);
	
	virtual void update(float dt);

	virtual void render(camera* cam);
	

	void setParent(transformable* t);

	void resetParentPos();

	void setOffsetPos(vec3 pos);

	void addTexture(std::string fname);

	void setBlendType(BlendType bt);

	void setFragmentShaderSource(const char *source);

	void setActive(bool act);

	void setDepthWrite(bool val);

public:

	bool mActive;

	vec3 mOffsetPos;

	vec3 mParentPrePos;

	transformable* mParent;

	std::vector<particle> mParticles;

	billboard* mEffectBillboard;

	float mPeriodLifeTime;

	float mParticleCreatePeriod;

	float mParticleLifeTime;

	int mParticleCountPerPeriod;

	float mPositionNoiseRadius;

	int mSpeedNoiseRadius;

	bool mReseted;

	float mResetTimer;

	float mScale;

	float mScaleSpeed;
	
	float mScaleNoiseRadius;

	float mScaleSpeedNoiseRadius;

	float mLifeTimeNoise;

	float mRotationSpeed;

	float mRotationSpeedNoise;

	OffsetType mOffsetType;

	bool mSpeedReducementEnabled;

};
