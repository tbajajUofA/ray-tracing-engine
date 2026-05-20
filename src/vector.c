#include <stdio.h>
#include "vector.h"
#include <math.h>

Vec3 add(Vec3 v1, Vec3 v2) 
{
	Vec3 output;
	output.x = v1.x + v2.x;
	output.y = v1.y + v2.y;
	output.z = v1.z + v2.z;
	return output;
}

Vec3 subtract(Vec3 v1, Vec3 v2) 
{
	Vec3 output;
	output.x = v1.x - v2.x;
	output.y = v1.y - v2.y;
	output.z = v1.z - v2.z;
	return output;
}

Vec3 scalarMultiply(float s, Vec3 v) 
{
	Vec3 output;
	output.x = v.x * s;
	output.y = v.y * s;
	output.z = v.z * s;
	return output;
}

Vec3 scalarDivide(Vec3 v, float d) 
{
	Vec3 output;
	output.x = v.x / d;
	output.y = v.y / d;
	output.z = v.z / d;
	return output;
}


float dot(Vec3 v1, Vec3 v2) 
{
	float output = 0;
	output += v1.x * v2.x;
	output += v1.y * v2.y;
	output += v1.z * v2.z;
	return output;
}

float length2(Vec3 v) 
{
	float output = 0;
	output += v.x * v.x;
	output += v.y * v.y;
	output += v.z * v.z;
	return output;
}

float length(Vec3 v) 
{
	float output = length2(v);
	output = sqrtf(output);
	return output;
}

float distance2(Vec3 v1, Vec3 v2) 
{
	Vec3 diff = subtract(v1, v2);
	float output = length2(diff);
	return output;
}

float distance(Vec3 v1, Vec3 v2) 
{
	Vec3 diff = subtract(v1, v2);
	float output = length(diff);
	return output;
}

Vec3 normalize(Vec3 v) 
{
	float l = length(v);
	Vec3 output = scalarDivide(v, l);    
	return output;
}
