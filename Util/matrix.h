#pragma once



#include "vec3.h"
#include "definitions.h"

#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif

class matrix{

public:
	matrix();
	
	matrix(float a11, float a12, float a13, float a14,
		   float a21, float a22, float a23, float a24,
		   float a31, float a32, float a33, float a34,
		   float a41, float a42, float a43, float a44);
	
	matrix(float vals[16]);

	void copy(float vals[16]);
	
	void scale(float scl);
	
	void translate(float x, float y, float z);

	void makeIdentity();
	
	void rotateX(float degrees);
	
	void rotateY(float degrees);
	
	void rotateZ(float degrees);
	
	void rotateWithAxis(vec3 axis, float degrees);
    
	void makeOrtho(float width, float height, float near, float far);

	matrix operator * (const matrix& rhs) const;
	
	void lookAt(vec3 from, vec3 to, vec3 up);
	
	matrix getInverse(bool clearPos = false);

	matrix getRealInverse();
	
	vec3 getYawPitchRoll();

	vec3 getScale();

    inline vec3 left() const { return vec3(-m[0], -m[1], -m[2]); }
    inline vec3 right() const { return vec3(m[0], m[1], m[2]); }
    inline vec3 backward() const { return vec3(-m[8], -m[9], -m[10]); }
    inline vec3 forward() const { return vec3(m[8], m[9], m[10]); }
    inline vec3 down() const { return vec3(-m[4], -m[5], -m[6]); }
    inline vec3 up() const { return vec3(m[4], m[5], m[6]); }


	float m[16];
};
