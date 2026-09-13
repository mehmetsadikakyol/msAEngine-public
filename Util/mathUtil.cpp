#include "mathUtil.h"
#include "vec3.h"


//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float mathUtil::abs(float val)
{
	if (val < 0.0f)
		return -val;
    return val;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float mathUtil::getmin(float val1, float val2)
{
	if (val1 < val2)
	{
		return val1;
	}
	return val2;	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float mathUtil::getmax(float val1, float val2)
{
	if (val1 > val2)
	{
		return val1;
	}
	return val2;	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float mathUtil::degreesToRadians(float angle)
{
	return angle * (msA_PI / 180.0f);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float mathUtil::radiansToDegrees(float angle)
{
 	return angle *(180.0f / msA_PI);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
vec3 mathUtil::transformVec3(vec3 v, matrix transform)
{
	vec3 pout;
	 	
	pout.x = transform.m[0] * v.x + transform.m[4] * v.y + transform.m[8] * v.z + transform.m[12];
	pout.y = transform.m[1] * v.x + transform.m[5] * v.y + transform.m[9] * v.z + transform.m[13];
	pout.z = transform.m[2] * v.x + transform.m[6] * v.y + transform.m[10] * v.z + transform.m[14];

	return pout;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
vec4 mathUtil::transformVec4(vec4 v, matrix transform)
{
	vec4 pout;
	 	
	pout.x = transform.m[0] * v.x + transform.m[4] * v.y + transform.m[8] * v.z + transform.m[12] * v.w;
	pout.y = transform.m[1] * v.x + transform.m[5] * v.y + transform.m[9] * v.z + transform.m[13] * v.w;
	pout.z = transform.m[2] * v.x + transform.m[6] * v.y + transform.m[10] * v.z + transform.m[14] * v.w;
	pout.w = transform.m[3] * v.x + transform.m[7] * v.y + transform.m[11] * v.z + transform.m[15] * v.w;

 	return pout;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
vec3 mathUtil::dampVec3(vec3 oldPosition, vec3 newPosition, float timestep)
{
 	float t = 11.2f * timestep;
 	if (t > 1.0f)
 		t = 1.0f;

 	vec3 pos = oldPosition * (1.0f - t) + newPosition * t;
 	return pos;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
vec3 mathUtil::calculateNormal(vec3 p1, vec3 p2, vec3 p3)
{
	 vec3 aux1 = p2 - p3;
	 vec3 aux2 = p2 - p1;
			
	 vec3 normal = aux1 ^ aux2;
	 normal.normalize();

	 return normal;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float mathUtil::distance(vec3 v1, vec3 v2)
{
	 vec3 pout = v1 - v2;
		
 	 return pout.length();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float mathUtil::getNearestDistance(vec3 dst1, vec3 dst2, vec3 src)
{

	

	vec3 d = dst2 - dst1;
	vec3 side(d.x, 0.0, d.z);
	vec3 norm(d.z, 0.0, -d.x);
	norm.normalize();

	float y1, y2;
	{
		float c = -(side.x * dst2.x + side.z * dst2.z);
		y1 = side.x * src.x + side.z * src.z + c;
	}
	{
		float c = -(side.x * dst1.x + side.z * dst1.z);
		y2 = side.x * src.x + side.z * src.z + c;
	}

	float dist1 = distance(dst1, src);
	float dist2 = distance(dst2, src);

	if (y1 * y2 < 0.0)
	{
		{
			float c = -(norm.x * dst2.x + norm.z * dst2.z);
			y1 = norm.x * src.x + norm.z * src.z + c;
		}
		{
			float c = -(norm.x * dst1.x + norm.z * dst1.z);
			y2 = norm.x * src.x + norm.z * src.z + c;
		}


		if (mathUtil::abs(y1) < mathUtil::abs(y2))
		{
			return mathUtil::abs(y1);
		}
		return mathUtil::abs(y2);
	}

	

	if (mathUtil::abs(dist1) < mathUtil::abs(dist2))
	{
		return mathUtil::abs(dist1);
	}
	return mathUtil::abs(dist2);

	
}

