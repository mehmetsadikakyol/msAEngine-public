#include "collisionTester.h"



bool collisionTester::testModels(model* m1, model* m2) 
{
	for (int i = 0; i < m1->getNumberOfMeshes(); i ++)
	{
		for (int j = 0; j < m2->getNumberOfMeshes(); j ++)
		{
			if(testMeshes(m1->getMesh(i), m2->getMesh(j)) == true)
				return true;		
		}
	}

	return false;
}

bool collisionTester::testMeshes(mesh* m1, mesh* m2) 
{
	if (m1->getPhysicalDefinition() == NonePhysicalMesh || m2->getPhysicalDefinition() == NonePhysicalMesh)
		return false;
	if (m1->getPhysicalDefinition() == TrianglePhysicalMesh && m2->getPhysicalDefinition() == TrianglePhysicalMesh)
		return false;

	if (m1->getPhysicalDefinition() == SpherePhysicalMesh)
	{
		if( m2->getPhysicalDefinition() == TrianglePhysicalMesh)
		{
			sphere transSph;
			transSph.mRadius = m1->getBoundingSphere().mRadius;
			transSph.mPosition = mathUtil::transformVec3(m1->getBoundingSphere().mPosition, m1->getGlobalTransform());

			return testSphereMesh(transSph, m2);
		}

		if( m2->getPhysicalDefinition() == BoxPhysicalMesh)
			return testSphereBox(m1->getBoundingSphere(), m2->getBoundingBox());

		if( m2->getPhysicalDefinition() == SpherePhysicalMesh)
			return testSphereSphere(m1->getBoundingSphere(), m2->getBoundingSphere());
	}

	if (m1->getPhysicalDefinition() == BoxPhysicalMesh)
	{
		if( m2->getPhysicalDefinition() == TrianglePhysicalMesh)
			return testBoxMesh(m1->getBoundingBox(), m2);

		if( m2->getPhysicalDefinition() == BoxPhysicalMesh)
			return testBoxBox(m1->getBoundingBox(), m2->getBoundingBox());

		if( m2->getPhysicalDefinition() == SpherePhysicalMesh)
			return testSphereBox(m2->getBoundingSphere(), m1->getBoundingBox());
	}

	if (m1->getPhysicalDefinition() == TrianglePhysicalMesh)
	{

		if( m2->getPhysicalDefinition() == BoxPhysicalMesh)
			return testBoxMesh(m2->getBoundingBox(), m1);

		if( m2->getPhysicalDefinition() == SpherePhysicalMesh)
			return testSphereMesh(m2->getBoundingSphere(), m1);
	}


	return false;
}

collisionResult collisionTester::testContinuousSphereModel(sphere sph, sphere sphPrevious, model* m) 
{
	collisionResult res;
	res.collided = false;
	for (int i = 0; i < m->getNumberOfMeshes(); i ++)
	{
		res = testContinuousSphereMesh(sph, sphPrevious, m->getMesh(i));
		if( res.collided == true)
			return res;
	}
	return res;
}

collisionResult collisionTester::testContinuousSphereMesh(sphere sph, sphere sphPrevious, mesh* m) 
{

	collisionResult res;
	res.collided = false;

	float* activeTransforms = NULL;
	animationSet* anSet = NULL;

	if (m->mSkinned)
	{
		anSet = m->getParent()->getAnimation(m->getActiveAnimationId()); 
		activeTransforms = anSet->getActiveTransforms();
	}
	GLfloat* vertices = m->mVertices;
	GLfloat* boneWeights = NULL;
	GLfloat* boneIndices = NULL;

	if (m->mSkinned)
	{		
		boneWeights = m->getBoneWeights();
		boneIndices = m->getBoneIndices();
	}


	for (int i = 0; i < m->getNumberOfVertices(); i += 3)
	{
		vec3 p1, p2, p3;

		vec3 p12, p22, p32;

		p1.x = vertices[(i + 0) * 8 + 0];
		p1.y = vertices[(i + 0) * 8 + 1];
		p1.z = vertices[(i + 0) * 8 + 2];

		p2.x = vertices[(i + 1) * 8 + 0];
		p2.y = vertices[(i + 1) * 8 + 1];
		p2.z = vertices[(i + 1) * 8 + 2];

		p3.x = vertices[(i + 2) * 8 + 0];
		p3.y = vertices[(i + 2) * 8 + 1];
		p3.z = vertices[(i + 2) * 8 + 2];

		if (m->mSkinned && anSet != NULL)
		{
			vec4 boneIndex1, boneIndex2, boneIndex3;
			vec4 boneWeight1, boneWeight2, boneWeight3;

			boneIndex1.x = boneIndices[(i + 0) * 4 + 0];
			boneIndex1.y = boneIndices[(i + 0) * 4 + 1];
			boneIndex1.z = boneIndices[(i + 0) * 4 + 2];
			boneIndex1.w = boneIndices[(i + 0) * 4 + 3];

			boneIndex2.x = boneIndices[(i + 1) * 4 + 0];
			boneIndex2.y = boneIndices[(i + 1) * 4 + 1];
			boneIndex2.z = boneIndices[(i + 1) * 4 + 2];
			boneIndex2.w = boneIndices[(i + 1) * 4 + 3];

			boneIndex3.x = boneIndices[(i + 2) * 4 + 0];
			boneIndex3.y = boneIndices[(i + 2) * 4 + 1];
			boneIndex3.z = boneIndices[(i + 2) * 4 + 2];
			boneIndex3.w = boneIndices[(i + 2) * 4 + 3];

			boneWeight1.x = boneWeights[(i + 0) * 4 + 0];
			boneWeight1.y = boneWeights[(i + 0) * 4 + 1];
			boneWeight1.z = boneWeights[(i + 0) * 4 + 2];
			boneWeight1.w = boneWeights[(i + 0) * 4 + 3];

			boneWeight2.x = boneWeights[(i + 1) * 4 + 0];
			boneWeight2.y = boneWeights[(i + 1) * 4 + 1];
			boneWeight2.z = boneWeights[(i + 1) * 4 + 2];
			boneWeight2.w = boneWeights[(i + 1) * 4 + 3];

			boneWeight3.x = boneWeights[(i + 2) * 4 + 0];
			boneWeight3.y = boneWeights[(i + 2) * 4 + 1];
			boneWeight3.z = boneWeights[(i + 2) * 4 + 2];
			boneWeight3.w = boneWeights[(i + 2) * 4 + 3];
			matrix mat1, mat2, mat3;

			for (int l = 0; l < 16; l++)
			{
				mat1.m[l] = ( (boneWeight1.x * activeTransforms[int(boneIndex1.x + 0.5) * 16 + l]) +  
					(boneWeight1.y * activeTransforms[int(boneIndex1.y + 0.5) * 16 + l]) +  
					(boneWeight1.z * activeTransforms[int(boneIndex1.z + 0.5) * 16 + l]) +   
					(boneWeight1.w * activeTransforms[int(boneIndex1.w + 0.5) * 16 + l]) ); 

				mat2.m[l] = ( (boneWeight2.x * activeTransforms[int(boneIndex2.x + 0.5) * 16 + l]) +  
					(boneWeight2.y * activeTransforms[int(boneIndex2.y + 0.5) * 16 + l]) +  
					(boneWeight2.z * activeTransforms[int(boneIndex2.z + 0.5) * 16 + l]) +   
					(boneWeight2.w * activeTransforms[int(boneIndex2.w + 0.5) * 16 + l]) ); 

				mat3.m[l] = ( (boneWeight3.x * activeTransforms[int(boneIndex3.x + 0.5) * 16 + l]) +  
					(boneWeight3.y * activeTransforms[int(boneIndex3.y + 0.5) * 16 + l]) +  
					(boneWeight3.z * activeTransforms[int(boneIndex3.z + 0.5) * 16 + l]) +   
					(boneWeight3.w * activeTransforms[int(boneIndex3.w + 0.5) * 16 + l]) );  
			}

			mat1 = m->getGlobalTransform() * mat1;
			mat2 = m->getGlobalTransform() * mat2;
			mat3 = m->getGlobalTransform() * mat3;

			p12 = mathUtil::transformVec3(p1, mat1);
			p22 = mathUtil::transformVec3(p2, mat2);
			p32 = mathUtil::transformVec3(p3, mat3);	

		}
		else
		{
			p12 = mathUtil::transformVec3(p1, m->getGlobalTransform());
			p22 = mathUtil::transformVec3(p2, m->getGlobalTransform());
			p32 = mathUtil::transformVec3(p3, m->getGlobalTransform());		
		}



		vec3 n = mathUtil::calculateNormal(p12, p22, p32);		
		float D = -(n * p12);

		/*vec3 ray = sph.mPosition - sphPrevious.mPosition;

		float div = (n * ray);
		if (div != 0.0f)
		{

		float ratio = D - (n.x * sph.mPosition .x) - (n.y * sph.mPosition .y) - (n.z * sph.mPosition .z)
		}

		float distance1 = -(n * sphPrevious.mPosition + D);
		float distance2 = -(n * sph.mPosition + D);

		if (distance1 * distance2 >= 0.0f)
		{
		if (mathUtil::abs(distance2) <= sph.mRadius)
		{
		res = testPointTriangleWithError(sph.mPosition, p12, p22, p32, sph.mRadius);
		if (res.collided == true)
		{
		res.collidedNor = n;
		return res;
		}
		}
		}
		else
		{

		vec3 testpos = sphPrevious.mPosition + n * distance1;

		res = testPointTriangleWithError(testpos, p12, p22, p32, sph.mRadius);
		if (res.collided == true)
		{
		res.collidedNor = n;
		return res;
		}
		}*/

		float distance1 = -(n * sphPrevious.mPosition + D);
		float distance2 = -(n * sph.mPosition + D);

		if (distance1 * distance2 >= 0.0f)
		{

			res = testLinesNearPoint(sph.mPosition, p12, p22, p32, sph.mRadius);
			if (res.collided == true)
			{
				res.collidedNor = n;
				return res;
			}
			
		}
		else
		{
			vec3 ray = sph.mPosition - sphPrevious.mPosition;
			float rayLen = ray.length();

			//	ray.normalize();		

			float div = (n * ray);
			if (div != 0.0f)
			{
				float distance = -(n * sphPrevious.mPosition + D) / div;

				//if(mathUtil::abs(distance) <= rayLen + sph.mRadius)
				{

					vec3 pPlane;
					pPlane = sphPrevious.mPosition + (ray * distance);

					float test = pPlane * n + D;

					res = testPointTriangleWithError(pPlane, p12, p22, p32, sph.mRadius);
					if (res.collided == true)
					{
						res.collidedNor = n;
						return res;
					}
				}
			}
		}
	}
	return res;
}

bool collisionTester::testSphereMesh(sphere sph, mesh* m2) 
{

	GLfloat* vertices = m2->mVertices;
	for (int i = 0; i < m2->getNumberOfVertices(); i += 3)
	{
		vec3 p1, p2, p3;
		p1.x = vertices[(i + 0) * 8 + 0];
		p1.y = vertices[(i + 0) * 8 + 1];
		p1.z = vertices[(i + 0) * 8 + 2];

		p2.x = vertices[(i + 1) * 8 + 0];
		p2.y = vertices[(i + 1) * 8 + 1];
		p2.z = vertices[(i + 1) * 8 + 2];

		p3.x = vertices[(i + 2) * 8 + 0];
		p3.y = vertices[(i + 2) * 8 + 1];
		p3.z = vertices[(i + 2) * 8 + 2];
		vec3 p12 = mathUtil::transformVec3(p1, m2->getGlobalTransform());
		vec3 p22 = mathUtil::transformVec3(p2, m2->getGlobalTransform());
		vec3 p32 = mathUtil::transformVec3(p3, m2->getGlobalTransform());

		if (testSphereTriangle(sph, p12, p22, p32) == true)
			return true;

	}
	return false;
}

bool collisionTester::testSphereSphere(sphere sph1, sphere sph2) 
{
	if(mathUtil::distance(sph1.mPosition, sph2.mPosition) < sph1.mRadius + sph2.mRadius)
		return true;
	return false;
}

bool collisionTester::testSphereBox(sphere sph, box bx) 
{
	return true;
}

bool collisionTester::testBoxMesh(box bx, mesh* m2) 
{
	return true;
}

bool collisionTester::testBoxBox(box bx1, box bx2) 
{
	if (mathUtil::abs(bx1.mPosition.x - bx2.mPosition.x) < (bx1.mWidth + bx2.mWidth) / 2.0f &&
		mathUtil::abs(bx1.mPosition.y - bx2.mPosition.y) < (bx1.mHeight + bx2.mHeight) / 2.0f &&	
		mathUtil::abs(bx1.mPosition.z - bx2.mPosition.z) < (bx1.mLength + bx2.mLength) / 2.0f )
		return true;

	return false;
}

vec3 collisionTester::getPostionOfUv(mesh* m, float u, float v)
{
	vec3 retpos(-100, -100, -100);
	GLfloat* vertices = m->getVertices();

	for (int i = 0; i < m->getNumberOfVertices(); i+=3)
	{
		float pu, pv;
		int iu, iv;
		vec3 v1,v2,v3;
		{
			pu = vertices[(i + 0) * 8 + 6];
			pv = vertices[(i + 0) * 8 + 7];
			iu = pu;
			iv = pv;
			pu -= (float)iu;
			pv -= (float)iv;
			v1.set(pu, pv, 0);			
		}
		{
			pu = vertices[(i + 1) * 8 + 6];
			pv = vertices[(i + 1) * 8 + 7];
			iu = pu;
			iv = pv;
			pu -= (float)iu;
			pv -= (float)iv;
			v2.set(pu, pv, 0);			
		}
		{
			pu = vertices[(i + 2) * 8 + 6];
			pv = vertices[(i + 2) * 8 + 7];
			iu = pu;
			iv = pv;
			pu -= (float)iu;
			pv -= (float)iv;
			v3.set(pu, pv, 0);			
		}

		vec3 p(u, v, 0);

		float s,t;
		if (testPointTriangle(p, v1, v2, v3, &s, &t) == true)
		{
			v1.set(vertices[(i + 0) * 8 + 0], vertices[(i + 0) * 8 + 1], vertices[(i + 0) * 8 + 2]);
			v2.set(vertices[(i + 1) * 8 + 0], vertices[(i + 1) * 8 + 1], vertices[(i + 1) * 8 + 2]);
			v3.set(vertices[(i + 2) * 8 + 0], vertices[(i + 2) * 8 + 1], vertices[(i + 2) * 8 + 2]);

			retpos = v1 + (v3 - v1) * s + (v2 - v1) * t;
			return retpos;
		}
	}
	return retpos;
}

bool collisionTester::testPointTriangle(vec3 p, vec3 a, vec3 b, vec3 c, float *u, float *v) 
{
	// Compute vectors 
	vec3 v0 = c - a;
	vec3 v1 = b - a;
	vec3 v2 = p - a;

	// Compute dot products
	float dot00 = v0 * v0;
	float dot01 = v0 * v1;
	float dot02 = v0 * v2;
	float dot11 = v1 * v1;
	float dot12 = v1 * v2;

	// reject
	if ((dot00 * dot11 - dot01 * dot01) == 0.0f)
		return false;

	// Compute barycentric coordinates
	float invDenom = 1.0f / (dot00 * dot11 - dot01 * dot01);
	(*u) = (dot11 * dot02 - dot01 * dot12) * invDenom;
	(*v) = (dot00 * dot12 - dot01 * dot02) * invDenom;

	// Check if point is in triangle
	if ((*u) >= 0.0f && (*v) >= 0.0f && (*u) + (*v) <= 1.0f)
		return true;

	return false;
}


collisionResult collisionTester::testPointTriangleWithError(vec3 p, vec3 a, vec3 b, vec3 c, float error) 
{
	collisionResult res;
	res.collided = false;
	// Compute vectors 
	vec3 v0 = c - a;
	vec3 v1 = b - a;
	vec3 v2 = p - a;

	// Compute dot products
	float dot00 = v0 * v0;
	float dot01 = v0 * v1;
	float dot02 = v0 * v2;
	float dot11 = v1 * v1;
	float dot12 = v1 * v2;

	// reject
	if ((dot00 * dot11 - dot01 * dot01) == 0.0f)
		return res;

	// Compute barycentric coordinates
	float invDenom = 1.0f / (dot00 * dot11 - dot01 * dot01);
	float u = (dot11 * dot02 - dot01 * dot12) * invDenom;
	float v = (dot00 * dot12 - dot01 * dot02) * invDenom;

	// Check if point is in triangle
	if (u >= 0.0f && v >= 0.0f && u + v < 1.0f)
	{
		res.collided = true;
		res.uvw.x = u;
		res.uvw.y = v;
		res.uvw.z = 0.0;
		return res;
	}

	if (distance(p, a, b) <= error)
	{
		res.collided = true;
		res.uvw.x = u;
		res.uvw.y = v;
		res.uvw.z = 0.0;
		return res;
	}

	if (distance(p, a, c) <= error)
	{
		res.collided = true;
		res.uvw.x = u;
		res.uvw.y = v;
		res.uvw.z = 0.0;
		return res;
	}

	if (distance(p, b, c) <= error)
	{
		res.collided = true;
		res.uvw.x = u;
		res.uvw.y = v;
		res.uvw.z = 0.0;
		return res;
	}

	return res;
}


collisionResult collisionTester::testLinesNearPoint(vec3 p, vec3 a, vec3 b, vec3 c, float error) 
{
	collisionResult res;
	res.collided = false;


	if (distance(p, a, b) <= error)
	{
		res.collided = true;
		res.uvw.x = 0;
		res.uvw.y = 0;
		res.uvw.z = 0.0;
		return res;
	}

	if (distance(p, a, c) <= error)
	{
		res.collided = true;
		res.uvw.x = 0;
		res.uvw.y = 0;
		res.uvw.z = 0.0;
		return res;
	}

	if (distance(p, b, c) <= error)
	{
		res.collided = true;
		res.uvw.x = 0;
		res.uvw.y = 0;
		res.uvw.z = 0.0;
		return res;
	}

	return res;
}



float collisionTester::distance(vec3 p, vec3 lp0, vec3 lp1)
{
	vec3 v = lp1 - lp0;
	vec3 w = p - lp0;

	float c1 = w * v;
	if ( c1 <= 0.0f )  // before P0
	{
		return w.length();
	}

	float c2 = v * v;
	if ( c2 <= c1 ) // after P1
	{
		vec3 r = p - lp1;
		return r.length();
	}

	float b = c1 / c2;
	vec3 Pb = lp0 + v * b;

	vec3 r = p - Pb;
	return r.length();
}



bool collisionTester::testSphereTriangle(sphere sph, vec3 p1, vec3 p2, vec3 p3) 
{
	vec3 n = mathUtil::calculateNormal(p1, p2, p3);

	float D = -(n * p1);

	float distance = (n * sph.mPosition + D);

	vec3 pPlane;
	pPlane = sph.mPosition - (n * distance);


	if(mathUtil::abs(distance) > sph.mRadius)
		return false;

	return testPointTriangleWithError(pPlane, p1, p2, p3, sph.mRadius).collided;
}

bool collisionTester::testSphereTriangle(sphere sph, vec3 p1, vec3 p2, vec3 p3, vec3 n) 
{

	float D = -(n * p1);

	float distance = (n * sph.mPosition + D);

	if(mathUtil::abs(distance) > sph.mRadius)
		return false;

	vec3 pPlane;
	pPlane = sph.mPosition - (n * distance);

	float u, v;
	return testPointTriangle(pPlane, p1, p2, p3, &u, &v);
}


bool collisionTester::testlineTriangle(vec3 beginP, vec3 endP, vec3 p1, vec3 p2, vec3 p3, vec3 n) 
{
	vec3 ray = endP - beginP;
	float rayLen = ray.length();

	ray.normalize();

	float D = -(n * p1);

	float distance = -(n * beginP + D) /
		(n * ray);

	if(mathUtil::abs(distance) > rayLen)
		return false;

	vec3 pPlane;
	pPlane = beginP + (ray * distance);

	float u, v;
	return testPointTriangle(pPlane, p1, p2, p3, &u, &v);

}


