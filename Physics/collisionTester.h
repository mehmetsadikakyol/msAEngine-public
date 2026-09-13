#pragma once

#include "../Graphics/model.h"
#include "../Util/vec2.h"


class collisionResult 
{
public:
	bool collided;
	vec3 collidedPos;
	vec3 collidedNor;
	vec3 uvw;
};

class collisionTester 
{
public:
	
	
	static bool testModels(model* m1, model* m2);
	
	static bool testMeshes(mesh* m1, mesh* m2); 
	
	static collisionResult testContinuousSphereModel(sphere sph, sphere sphPrevious, model* m);
		
	static collisionResult testContinuousSphereMesh(sphere sph, sphere sphPrevious, mesh* m);
	
	static bool testSphereMesh(sphere sph, mesh* m2); 
	
	static bool testSphereSphere(sphere sph1, sphere sph2); 
	
	static bool testSphereBox(sphere sph, box bx); 
	
	static bool testBoxMesh(box bx, mesh* m2);

	static bool testBoxBox(box bx1, box bx2);	
	
	static vec3 getPostionOfUv(mesh* m, float u, float v); 

	static bool testPointTriangle(vec3 p, vec3 a, vec3 b, vec3 c, float *u, float *v) ;

	static collisionResult testPointTriangleWithError(vec3 p, vec3 a, vec3 b, vec3 c, float error);

	static collisionResult testLinesNearPoint(vec3 p, vec3 a, vec3 b, vec3 c, float error);	
	
	static float distance(vec3 p, vec3 lp0, vec3 lp1);
	
	static bool testSphereTriangle(sphere sph, vec3 p1, vec3 p2, vec3 p3);
	
	static bool testSphereTriangle(sphere sph, vec3 p1, vec3 p2, vec3 p3, vec3 n);
		
	static bool testlineTriangle(vec3 beginP, vec3 endP, vec3 p1, vec3 p2, vec3 p3, vec3 n); 
	
	
	
};


