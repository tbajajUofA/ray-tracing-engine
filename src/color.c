#include "color.h"

void writeColour(FILE *ppmFile, Vec3 color)
{
	int x = (int)color.x;
	int y = (int)color.y;
	int z = (int)color.z;

	fprintf(ppmFile, "%d %d %d ",x,y,z);
}


Vec3 unpackRGB(unsigned int packedRGB)
{
	unsigned int r_bin, g_bin,b_bin;

    	r_bin =  packedRGB >>16;

    	g_bin = (packedRGB - (r_bin<<16))>>8;
     
    	b_bin = (packedRGB - (r_bin<<16)-(g_bin<<8));

	float r = r_bin/255.0;
	float g = g_bin/255.0;
	float b = b_bin/255.0;
	
	Vec3 output = {r,g,b};
	
	return output;
}


int compareColor(const void *a, const void *b)
{
    int a1 = 0, b1 = 0;
    for (int i = 0; i < sizeof(int); i++)
    {
        a1 |= (*((unsigned char*)a + i) & 0x0F) << (i * 8);
        b1 |= (*((unsigned char*)b + i) & 0x0F) << (i * 8);
    }
    
    return (a1 < b1) ? -1 : (b1 < a1) ? 1 : (*((int*)a) < *((int*)b)) ? -1 : (*((int*)a) > *((int*)b)) ? 1 : 0;
}

