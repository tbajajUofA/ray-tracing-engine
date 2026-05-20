#include <stdio.h>
#include <stdlib.h>
#include "vector.h"
#include "spheres.h"
#include "color.h"

typedef struct {
    Vec3 post;
    float focal_length;
} Camera;


typedef struct {
    float height;
    float width;
    Vec3 post;
} Viewport;


typedef struct {
    Vec3 post;
    float bright;
} LightSource;


Camera camera = {.post = {0.0, 0.0, 0.0}};
Viewport viewport;
LightSource all_of_the_lights;

Vec3 lighting_and_shadow(Vec3 S, Vec3 l, float b, Vec3 p,Vec3 n, Vec3 d, World world, int closest_sphere);

int split(unsigned int a[], int left, int right, int p);
void quicksort(unsigned int a[], int left, int right);

int main(int argc, char *argv[]) {
	if (argc < 3) {return 1;}

	char *input_name = argv[1];
	char *output_name = argv[2];
    
	FILE *inputFile = fopen(input_name, "r");
    	if (!inputFile) {return 1;}

    	FILE *outputFile = fopen(output_name, "w");
	if (!outputFile) {return 1;}

    	int imageH, imageW;
    	float focal_length;

    	fscanf(inputFile, "%d%d", &imageW, &imageH);
    	fscanf(inputFile, "%f", &viewport.height);
    	fscanf(inputFile, "%f", &focal_length);


	viewport.width = viewport.height*((float)imageW/(float)imageH);
    
	// lighting position
	fscanf(inputFile, "%f%f%f%f", &all_of_the_lights.post.x, &all_of_the_lights.post.y,
           &all_of_the_lights.post.z, &all_of_the_lights.bright);


    	int num_of_colors;
    	fscanf(inputFile, "%d", &num_of_colors);

	//irrelevant for ms1
    	unsigned int colors[num_of_colors];
    	for (int i = 0; i < num_of_colors; i++) 
	{fscanf(inputFile, "%i", &colors[i]);}
	quicksort(colors, 0, num_of_colors - 1);

	int background_color_index;
	fscanf(inputFile, "%d", &background_color_index);
    

	int num_of_spheres;
    	fscanf(inputFile, "%d", &num_of_spheres);

    	World world;
    	worldInit(&world);  
	
	for (int i = 0; i < num_of_spheres; i++) 
	{
        	Vec3 temp;
        	float rad;
        	int s_color;

        	fscanf(inputFile, "%f%f%f", &temp.x, &temp.y, &temp.z);
        	fscanf(inputFile, "%f", &rad);
        	fscanf(inputFile, "%d", &s_color);
		
		
        	Sphere *s = createSphere(rad, temp, unpackRGB(colors[s_color]));
        	addSphere(&world, s);
    	}

	fclose(inputFile);

#ifdef MS1

	Vec3 zero_vec = {0.0, 0.0, 0.0};
    
	Vec3 added = add(all_of_the_lights.post, zero_vec);
	fprintf(outputFile, "(0.0, 0.0, 0.0) + (%.1f, %.1f, %.1f) = (%.1f, %.1f, %.1f)",
        	all_of_the_lights.post.x, all_of_the_lights.post.y, all_of_the_lights.post.z,
        	added.x, added.y, added.z);

    
	Vec3 subbed = subtract(zero_vec,all_of_the_lights.post);
    	fprintf(outputFile, "\n(0.0, 0.0, 0.0) - (%.1f, %.1f, %.1f) = (%.1f, %.1f, %.1f)",
        	all_of_the_lights.post.x, all_of_the_lights.post.y, all_of_the_lights.post.z,
            	subbed.x, subbed.y, subbed.z);


    	Vec3 scaled = scalarMultiply(viewport.width, all_of_the_lights.post);
    	fprintf(outputFile, "\n%.1f * (%.1f, %.1f, %.1f) = (%.1f, %.1f, %.1f)",
            	viewport.width, all_of_the_lights.post.x, all_of_the_lights.post.y,
            	all_of_the_lights.post.z, scaled.x, scaled.y, scaled.z);


	Vec3 norm = normalize(all_of_the_lights.post);
    	fprintf(outputFile, "\nnormalize(%.1f, %.1f, %.1f) = (%.1f, %.1f, %.1f)\n",
            	all_of_the_lights.post.x, all_of_the_lights.post.y, all_of_the_lights.post.z,
            	norm.x, norm.y, norm.z);


	Vec3 one_vec = {1.0, 1.0, 1.0};

	for (int i = 0; i < num_of_spheres; i++) 
	{

		Vec3 scaled_d = scalarDivide(one_vec, world.spheres[i]->r);
    		fprintf(outputFile, "\n(1.0, 1.0, 1.0) / %.1f = (%.1f, %.1f, %.1f)",
            		world.spheres[i]->r, scaled_d.x, scaled_d.y, scaled_d.z);

		float dot_result = dot(all_of_the_lights.post, world.spheres[i]->pos);
    		fprintf(outputFile, "\ndot((%.1f, %.1f, %.1f), (%.1f, %.1f, %.1f)) = %.1f",
            		all_of_the_lights.post.x, all_of_the_lights.post.y, all_of_the_lights.post.z,
            		world.spheres[i]->pos.x, world.spheres[i]->pos.y, world.spheres[i]->pos.z, dot_result);


    		float distance_result = distance(all_of_the_lights.post, world.spheres[i]->pos);
    		fprintf(outputFile, "\ndistance((%.1f, %.1f, %.1f), (%.1f, %.1f, %.1f)) = %.1f",
            		all_of_the_lights.post.x, all_of_the_lights.post.y, all_of_the_lights.post.z,
            		world.spheres[i]->pos.x, world.spheres[i]->pos.y, world.spheres[i]->pos.z, distance_result);


    		float length_result = length(world.spheres[i]->pos);
    		fprintf(outputFile, "\nlength(%.1f, %.1f, %.1f) = %.1f\n",
            		world.spheres[i]->pos.x, world.spheres[i]->pos.y, world.spheres[i]->pos.z, length_result);
	}

#endif


#ifdef MS2

fprintf(outputFile, "P3\n");
fprintf(outputFile, "%d %d\n", imageW, imageH);
fprintf(outputFile, "255\n"); 

	for (int y = imageH - 1; y >= 0; y--) 
	{
    	
		for (int x = 0; x < imageW; x++) 
		{
        		float scaled_x = ((((float)x + 0.5) * viewport.width) / imageW) - (viewport.width / 2.0);
        		float scaled_y = ((((float)y + 0.5) * viewport.height) / imageH) - (viewport.height / 2.0);
        
			Vec3 new_temp = {scaled_x, scaled_y, -focal_length};
        		Vec3 dir_vec = subtract(new_temp, camera.post);

        		float t;
        		float t_final = 3.40282e+031; // big throwaway number
        		int closest_sphere = -1; //index for  spheres

       			for (int i = 0; i < world.size; i++) 
			{
            		
				if (doesIntersect(world.spheres[i], camera.post, dir_vec, &t) && t < t_final) 
				{
                			t_final = t;
                			closest_sphere = i;
            			}
        		}
	
			// at least one intersection
        		if (closest_sphere != -1) 
			{

            			Vec3 interP_slope = scalarMultiply(t_final, dir_vec);
            			Vec3 interP_final = add(camera.post, interP_slope);
				Vec3 normal = normalize(subtract(interP_final, world.spheres[closest_sphere]->pos));

            			// Lighting and Calculating Color
            			Vec3 light_dir = normalize(subtract(all_of_the_lights.post, interP_final));

				Vec3 S = {255,255,255}; // color of sphere S
				

				S = lighting_and_shadow(S, all_of_the_lights.post, all_of_the_lights.bright, interP_final, normal, light_dir, world, closest_sphere);
				
				writeColour(outputFile, S);
		        } 
			
			else 
			{
			Vec3 black = {0,0,0};
			writeColour(outputFile, black);
		        }
    

		}
	}

#endif


#ifdef FS
fprintf(outputFile, "P3\n");
fprintf(outputFile, "%d %d\n", imageW, imageH);
fprintf(outputFile, "255\n");

        for (int y = imageH - 1; y >= 0; y--)
        {

                for (int x = 0; x < imageW; x++)
                {
		
			Vec3 sum_of_pixels = {0,0,0};


                	for (int a_x = -1; a_x<=1;a_x++)
			{
				for (int a_y = -1;a_y<=1;a_y++)
				{
			
					float scaled_x =((((float)x +(a_x*0.5)) * viewport.width) / imageW) - (viewport.width / 2.0);
                        		float scaled_y =((((float)y +(a_y*0.5)) * viewport.height) / imageH) - (viewport.height / 2.0);

                        		Vec3 new_temp = {scaled_x, scaled_y, -focal_length};
                        		Vec3 dir_vec = subtract(new_temp, camera.post);

                        		float t;
                        		float t_final = 3.40282e+031; // big throwaway number
                        		int closest_sphere = -1; //index for  spheres

                        		for (int i = 0; i < world.size; i++)
                        		{

                                		if (doesIntersect(world.spheres[i], camera.post, dir_vec, &t) && t < t_final)
                                        	{t_final = t; closest_sphere = i;}
                        		}

                        		// at least one intersection
                        		if (closest_sphere != -1)
                        		{

                                		Vec3 interP_slope = scalarMultiply(t_final, dir_vec);
                                		Vec3 interP_final = add(camera.post, interP_slope);
                                		Vec3 normal = normalize(subtract(interP_final, world.spheres[closest_sphere]->pos));
                                		Vec3 light_dir = normalize(subtract(all_of_the_lights.post, interP_final));
				
				
						// Color of sphere
						Vec3 S = scalarMultiply(255, world.spheres[closest_sphere]->color );
				

						S = lighting_and_shadow(S, all_of_the_lights.post, 
						all_of_the_lights.bright, interP_final, normal, light_dir,
						 world, closest_sphere);

						sum_of_pixels =add(sum_of_pixels,S);
                        		}

                        		else
                        		{
	                        	Vec3 bg = scalarMultiply(255, unpackRGB(colors[background_color_index]));
					sum_of_pixels = add(sum_of_pixels,bg);
					}



       			        }
			}
			sum_of_pixels = scalarMultiply(1.0 / 9.0, sum_of_pixels);
			writeColour(outputFile, sum_of_pixels);
                }
        }





#endif


    fclose(outputFile);
    freeWorld(&world);

    return 0;
}


Vec3 lighting_and_shadow(Vec3 S, Vec3 l, float b, Vec3 p,Vec3 n, Vec3 d, World world, int closest_sphere)
{
	// Lighting 
	float i0_den = distance2(l, p);
        float i0_num = dot(d, n)>0?dot(d, n):0;
        float i0 = b * (i0_num/i0_den);

        float I = i0>1?1:i0;

        S = scalarMultiply(I,S);

        // Casting Shadows onto Surfaces
        Vec3 shadow_pos = add(p, scalarMultiply(0.001, n));
	float t_light = length(subtract(l, shadow_pos)); // Distance to light source

        for (int i = 0; i < world.size; i++)
        {
        	//ignore the current sphere
        	if (i != closest_sphere)
                {

                	float t_shadow;
                        if (doesIntersect(world.spheres[i], shadow_pos, d, &t_shadow)==1)
                        {
				if (t_light>t_shadow)
				{
                        		S = scalarMultiply(0.1,S);
                                	break;
				}
                        }
                 }

         }


	return S;
}


void quicksort(unsigned int a[], int left, int right) 
{
	// <= 1 element
    	if (left >= right) {return;}

    	int p = rand() % (right - left + 1) + left; 
    	int k = split(a, left, right, p); 
    	quicksort(a, left, k - 1);      
    	quicksort(a, k + 1, right);   
}

int split(unsigned int a[], int left, int right, int p) 
{
    	int b[right - left + 1];
    	int pivot = a[p];
    	int l = 0, r = right - left;

    // put elements into extra storage based on compareColor

    	for (int i = left; i <= right; i++) 
	{
        	if (i == p) {continue;} // Skip the pivot element
        
		if (compareColor(&a[i], &pivot) < 0) 
			{b[l++] = a[i];} 
		else {b[r--] = a[i];}
    	}

    	b[l] = pivot;

    // Copy back to the OG
    	for (int i = left; i <= right; i++) {a[i] = b[i - left];}

    return left + l; 
}
