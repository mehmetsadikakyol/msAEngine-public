#pragma once


#include "vec3.h"

class plane {

public:
	 vec3 mNormal;
	 vec3 mPoint;
	 float mD;
	
	 plane();
	
	 
	 
     void set3Points( vec3 v1, vec3 v2, vec3 v3);
	
	
     void setNormalAndPoint(vec3 normal, vec3 point);
	 
	
    void setCoefficients(float a, float b, float c, float d);
	

    float distance(vec3 p) ;
	
};