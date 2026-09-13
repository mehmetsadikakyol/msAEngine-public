#include "plane.h"
#include "mathUtil.h"





	 plane::plane()
	 {
	 }
	 
	 
     void plane::set3Points( vec3 v1, vec3 v2, vec3 v3)
	 {
	 	mNormal = mathUtil::calculateNormal(v1, v2, v3);
	 	mPoint = v2;
	 	mD = -(mNormal * mPoint);
	 }
	
     void plane::setNormalAndPoint(vec3 normal, vec3 point) 
	 {
		 mNormal = normal;
		 mNormal.normalize();
		 mPoint = point;
		 mD = -(mNormal * mPoint);
	 }
	
     void plane::setCoefficients(float a, float b, float c, float d) 
	 {
	 	// set the normal vector
	 	mNormal = vec3(a, b, c);
	 	
	 	//compute the lenght of the vector
	 	float l = mNormal.length();
	 	// normalize the vector
	 	mNormal = mNormal / l;
	 	
	 	// and divide d by th length as well
	 	mD = d/l;
	 }

     float plane::distance(vec3 p) 
	 {
	 	return (mD + mNormal * p);
	 }





