# Create MS1_assg, MS2_assg, FS_assg. Delete all intermediate object files
all: MS1_assg MS2_assg FS_assg


# Executables
MS1_assg: src/assg.c vector.o spheres.o color.o src/vector.h src/spheres.h src/color.h
	gcc -Wall -Werror -std=c99 -DMS1 -o MS1_assg src/assg.c vector.o spheres.o color.o -lm

MS2_assg: src/assg.c vector.o spheres.o color.o src/vector.h src/spheres.h src/color.h
	gcc -Wall -Werror -std=c99 -DMS2 -o MS2_assg src/assg.c vector.o spheres.o color.o -lm

FS_assg: src/assg.c vector.o spheres.o color.o src/vector.h src/spheres.h src/color.h
	gcc -Wall -Werror -std=c99 -DFS -o FS_assg src/assg.c vector.o spheres.o color.o -lm


# Object Files
vector.o: src/vector.c src/vector.h
	gcc -Wall -Werror -std=c99 -c src/vector.c -o vector.o

spheres.o: src/spheres.c src/spheres.h
	gcc -Wall -Werror -std=c99 -c src/spheres.c -o spheres.o

color.o: src/color.c src/color.h
	gcc -Wall -Werror -std=c99 -c src/color.c -o color.o

clean:
	rm -f *.o *.out core MS1_assg MS2_assg FS_assg
