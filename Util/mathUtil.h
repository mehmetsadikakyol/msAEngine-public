#pragma once


#include <math.h>
#include "vec3.h"
#include "vec4.h"
#include "matrix.h"


#define msA_PI 3.14159265358979323846

 class mathUtil
  {
	
	public:
	 
	 static float degreesToRadians(float angle);
	
	 static float radiansToDegrees(float angle) ;
	 
	 static vec3 transformVec3(vec3 v, matrix transform);
	 
	 static vec4 transformVec4(vec4 v, matrix transform);
		
	 static vec3 calculateNormal(vec3 p1, vec3 p2, vec3 p3);
	
	 static float distance(vec3 v1, vec3 v2);
      
     static float abs(float val);

	 static float getmin(float val1, float val2);

	 static float getmax(float val1, float val2);

     static vec3 dampVec3(vec3 oldPosition, vec3 newPosition, float timestep);

	 static float getNearestDistance(vec3 dst1, vec3 dst2, vec3 src);

};
