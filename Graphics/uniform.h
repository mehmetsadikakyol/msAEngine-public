#pragma once


#include "../Util/definitions.h"
#include "../Util/matrix.h"
#include "../Util/vec2.h"
#include "../Util/vec3.h"
#include "../Util/vec4.h"
#include "program.h"
#include <vector>
#include <string>




enum UniformValueType
{
	UniformFloat					=	0,
	UniformInt						=	1,
	UniformBool						=	2,
	UniformVec2						=	3,
	UniformVec3						=	4,
	UniformVec4						=	5,
	UniformMat						=	6,
};
	
class uniform
{
																						
	public:

	uniform();
	virtual ~uniform();

	void getVariableFromProgram(std::string name, program* prog);

	std::string getUniformName();

		
	UniformValueType getValueType();
	void setValueType(UniformValueType type);

	void setValue(float val);

	void setValue(int val);

	void setValue(bool val);

	void setValue(vec2 val);

	void setValue(vec3 val);

	void setValue(vec4 val);

	void setValue(matrix val);

	float getFloatValue();

	int getIntValue();

	bool getBoolValue();

	vec2 getVec2Value();

	vec3 getVec3Value();

	vec4 getVec4Value();

	matrix getMatValue();


protected:
		
	program* mProgram;

	std::string mUniformName;

	UniformValueType mValueType;

	float mValueFloat;

	int mValueInt;

	bool mValueBool;

	vec2 mValueVec2;

	vec3 mValueVec3;

	vec4 mValueVec4;

	matrix mValueMat;

	GLuint mVariable;

	
		
};
