#include <stdlib.h>
#include "spheres.h"
#include <math.h>

void worldInit(World *world)
{
	world->spheres = malloc(1 * sizeof(Sphere*));  
	world->size = 0;
	world->capacity = 1;
}

void freeWorld(World *world)
{
	for (int i = 0; i < world->size; i++) 
	{
        	free(world->spheres[i]);
    	}

	free(world->spheres);
	world->spheres = NULL;
}

void resize(World *world)
{
	world->capacity = (world->capacity * 2) + 1;
	world->spheres = realloc(world->spheres, world->capacity * sizeof(Sphere *));
}

void addSphere(World *world, Sphere *sphere)
{
	if (world->size >= world->capacity) {resize(world);}
	
	world->spheres[world->size] = sphere; 
    	world->size += 1;
}

Sphere *createSphere(float radius, Vec3 position, Vec3 color)
{
	Sphere *new_thing = malloc(sizeof(Sphere)); 
    	
//	if (new_thing != NULL) 
//	{
        new_thing->r = radius;
        new_thing->pos = position;
        new_thing->color = color;
//    	}

	return new_thing;
}

float calculateDiscriminant(float a, float b, float c)
{
	float dis = (b*b) - (4*a*c);
	return dis;
}

void solveQuadratic(float a, float b, float c, float *t1, float *t2)
{
	float den = 2*a;
	float left_num = -b;
	float squared = sqrtf((b*b)-(4*a*c));
	
	*t1 = (left_num+squared)/den;;
	*t2 = (left_num-squared)/den;;
}


int doesIntersect(const Sphere *sphere, Vec3 rayPos, Vec3 rayDir, float *t) {
	Vec3 spherePos = sphere->pos;  // Sphere center
	float sphereRadius = sphere->r;  // Sphere radius

    	Vec3 V = subtract(rayPos, spherePos);
    	float a = dot(rayDir, rayDir);
    	float b = 2 * dot(rayDir, V);
    	float c = dot(V, V) - (sphereRadius * sphereRadius);
    	float discriminant = calculateDiscriminant(a, b, c);

    	if (discriminant < 0) {return 0;}

	float t1, t2;
    	solveQuadratic(a, b, c, &t1, &t2);

    // Choose the smallest positive t (the first intersection in front of the camera)
    	if ((t1 > 0) && (t2 > 0)) {*t = (t1 < t2) ? t1 : t2;} 
	else if (t1 > 0) {*t = t1;} 
	else if (t2 > 0) {*t = t2;} 
	else {return 0;}  // Both t1 and t2 are behind the camera

    	return 1;  // Intersection found
}
