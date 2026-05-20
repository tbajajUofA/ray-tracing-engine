

## Ray Tracing
Having established the theoretical foundations for the gameplay of your new game, your studio informs you they have failed to hire any graphics programmers. Only a minor setback, as you have now been relocated to lead the graphics division. You want to make this a truly next-gen game, so it will be entirely ray traced. Unsatisfied with every game engine and rendering tool on the market, you decide to make your own in standard C to fully customize it for your needs. 

<img src="assets/main2.png" />

## Table of Contents

- [**Assignment Overview**](#overview) (**READ THIS FIRST!!**)

- [**Milestone Task Breakdown**](#milestone-task-breakdown)
    - [General Details Regarding the Milestone Format](#general-details-regarding-the-milestone-format)
    - [Milestone 1](#milestone-1-due-sunday-nov-10-at-2359)
    - [Milestone 2](#milestone-2-due-sunday-dec-1-at-2359)
    - [Final Submission](#final-submission-due-sunday-dec-8-at-2359)

- [**Implementation and Theory**](#implementation-and-theory)
    - [What you've given from input](#what-youre-given-from-input)
    - [Multi-File Structuve](#multi-file-structure)
    - [Makefile](#makefile)
    - [Vectors in 3 Dimensions](#vectors-in-3-dimensions)
    - [Rays](#rays)
    - [The Camera and Viewport](#the-camera-and-viewport)
    - [Representing RGB Colors Using 3D Vectors](#representing-rgb-colors-using-3d-vectors)
    - [Light and Background Color](#light-and-background-color)
    - [Spheres and the World](#spheres-and-the-world)
    - [Checking for Sphere Intersection](#checking-for-sphere-intersection)
    - [Conversion Between HEX and RGB Color Formats](#conversion-between-hex-and-rgb-color-formats)
    - [Assigning Colors](#assigning-colors)
    - [Lighting and Calculating Color](#lighting-and-calculating-color)
    - [Using PPM Files to Render Images](#using-ppm-files-to-render-images)
    - [The Rendering Pipeline](#the-rendering-pipeline)
    - [Anti-Aliasing](#anti-aliasing)

- [**Input and Output**](#input-and-output-specifications-and-examples)
    - [Input](#input)
    - [Output](#output)

        # Ray Tracing Engine

        I built a compact ray tracing engine in C that renders simple 3D scenes composed of spheres. The renderer focuses on clarity and correctness: vector math, ray-sphere intersection, basic lighting and shadows, and PPM output.

        ![render preview](assets/main2.png)

        ## What this project does
        - Implements 3D vector operations and ray construction.
        - Builds a simple scene of spheres and a single point light.
        - Computes sphere intersections, lambertian lighting, and hard shadows.
        - Writes rendered frames to plain PPM images (view with `viewppm` or common image tools).

        ## Build
        This repo includes a `Makefile` that builds the executables used during development. From the project root run:

        ```bash
        make
        ```

        The Makefile produces the milestone binaries (`MS1_assg`, `MS2_assg`, `FS_assg`) used for testing variants of the renderer.

        ## Usage
        Inputs are read from the text files in the `*_Testcases` folders and output images are written as PPM files. To render a scene (example):

        ```bash
        ./MS2_assg < MS2_Testcases/11_input.txt > output.ppm
        ./viewppm output.ppm
        ```

        There are also small helper scripts in the repo (`FS_check.sh`, `MS1_check.sh`, `MS2_check.sh`) used during development to verify outputs against reference images.

        ## Project structure
        - `src/` — source files: `assg.c`, `vector.c`, `spheres.c`, `color.c`.
        - `assets/` — reference images used in the README and examples.
        - `*_Testcases/` — example input and expected output for various modes.
        - `Makefile`, check scripts and small utilities (`viewppm`, `ppmcmp.py`).

        ## Implementation notes
        - Vector math (`Vec3`) is used for points, directions and colors (normalized to [0,1]).
        - The camera sits at the origin and projects rays through a viewport placed at `-focalLength` on the z-axis.
        - Each pixel is sampled at its center; ray-sphere intersection and simple diffuse lighting determine pixel color.
        - Colors are stored as floats in `Vec3`; conversion to integer RGB for PPM is handled in `color.c`.

        ## Theory

        I include the core theory used by the renderer so readers understand the math and design decisions.

        **Vectors and operations:**
        - The code represents points, directions and colors with `Vec3` (x,y,z). Key operations implemented in `src/vector.c` are addition, subtraction, scalar multiply/divide, dot product, length and normalization.
        - Dot product and length:
            - $\mathbf{v}\cdot\mathbf{u}=v_xu_x+v_yu_y+v_zu_z$
            - $\|\mathbf{v}\|=\sqrt{\mathbf{v}\cdot\mathbf{v}}$

        **Rays:**
        - A ray is parameterized as
            $$R(t)=\mathbf{o}+t\mathbf{d}$$
            where $\mathbf{o}$ is the origin (camera position), $\mathbf{d}$ is the direction (normalized), and $t\ge0$.

        **Ray–sphere intersection:**
        - For a sphere with center $\mathbf{c}$ and radius $r$, solve for $t$ in
            $\|\mathbf{o}+t\mathbf{d}-\mathbf{c}\|^2=r^2$. Expanding yields a quadratic
            $$at^2+bt+c=0$$
            with
            $$a=\mathbf{d}\cdot\mathbf{d},\quad b=2(\mathbf{oc}\cdot\mathbf{d}),\quad c=\mathbf{oc}\cdot\mathbf{oc}-r^2$$
            where $\mathbf{oc}=\mathbf{o}-\mathbf{c}$. The discriminant $\Delta=b^2-4ac$ determines hits; pick the smallest positive root for the visible intersection. See `src/spheres.c` for the implementation.

        **Surface normals and shading:**
        - At the hit point $\mathbf{p}=\mathbf{o}+t\mathbf{d}$ the surface normal is
            $$\mathbf{n}=\frac{\mathbf{p}-\mathbf{c}}{\|\mathbf{p}-\mathbf{c}\|}.$$
        - We use a simple Lambertian (diffuse) model: the observed radiance from a surface with albedo $A$ under a point light at direction $\mathbf{l}$ is
            $$L=A\cdot I\cdot\max(0,\mathbf{n}\cdot\mathbf{l}),$$
            where $I$ is light brightness. Shadows are computed by casting a shadow ray from the hit point toward the light and testing for occlusion.

        **Camera, viewport and pixel mapping:**
        - The camera sits at `origin = (0,0,0)` and the viewport is a rectangle at z = $-f$ (focal length). To map pixel coordinates $(i,j)$ to a point on the viewport, compute the normalized image-space coordinates then scale by viewport width/height so the center of the pixel is used when forming the ray direction.

        **Rendering pipeline (high level):**
        1. For each pixel, construct a ray from the camera through the pixel center.
        2. Intersect the ray with every sphere; if no hit, use the background color.
        3. If hit, compute the surface normal, evaluate lambertian shading, cast a shadow ray and modulate by occlusion.
        4. Convert final `Vec3` color in [0,1] to 0–255 integers and write to the PPM file using the routines in `src/color.c`.

        **Anti-aliasing and extensions:**
        - The renderer is structured so multi-sample anti-aliasing (jittered samples per pixel) can be added by averaging multiple ray samples per pixel.
        - The codebase is intentionally small to make it easy to add reflections, additional primitives, or a small scene description format.

        ## Files to look at
        - `src/vector.c` — vector operations and helpers.
        - `src/spheres.c` — world container and sphere creation.
        - `src/color.c` — color helpers and PPM output.
        - `src/assg.c` — program entry, input parsing and renderer loop.

        ## Examples
        - Example inputs are in `MS2_Testcases/` and `FS_Testcases/`. Render one and open `output.ppm` to see the result.

        ## Next steps and improvements
        - Add soft shadows, reflections, and more shapes.
        - Add multi-sample anti-aliasing and a small scene file format.

        If you want the README tuned for a portfolio page or a short project summary, tell me the tone and I'll adapt it.
this can be manipulated into a quadratic equation with variable $t$

$$t^2(\vec d\cdot \vec d)+2t\vec d\cdot(\vec p-\vec c)+(\vec p-\vec c)\cdot(\vec p-\vec c)-r^{2}=0$$

Obtaining the discriminant of this quadratic equation tells us how many intersections there are with the sphere

$$\text{discriminant}=b^2-4ac\quad\implies\quad\text{discriminant}\begin{cases}<0 & \text{No intersections (2 complex roots)} \newline =0 & \text{One intersection} \newline >0 & \text{Two intersections (2 real roots)}\end{cases}$$

If there are any intersections, the quadratic can be solved using the quadratic formula

$$t=\frac{-b\pm\sqrt{b^{2}-4ac}}{2a}$$

Then if there are any intersections, the intersection point will be at

$$\vec p+t\vec d$$

### Pseudocode Overview

Here we provide pseudocode outlining the process of implementing this function.

This is not code you should copy and paste directly as it is missing parts and uses overloaded operators for vectors which you do not have access to. Use this to guide you through implementing the calculation of sphere intersection in your assignment, filling in any missing sections.

```C
Vec3 rayPos; // Ray position
Vec3 rayDir; // Line direction
Vec3 spherePos; // Sphere centre
float sphereRadius; // Sphere radius

// Get a, b, c for the quadratic formula
Vec3 V = rayPos - spherePos;
float a = dot(rayDir, rayDir);
float b = 2*dot(rayDir, V);
float c = dot(V, V) - sphereRadius*sphereRadius;
float discriminant = calculateDiscriminant(a, b, c);

// Check the discriminant.
// This will tell us if there are any intersections.
if (discriminant <  0); // Does not intersect (complex roots)
if (discriminant >= 0); // Does intersect (real root(s))

// Solve for t using the quadratic formula
float t1, t2;
solveQuadratic(a, b, c, &t1, &t2);
// t1 and t2 are the factors for which rayDir is scaled
//   to yield an intersection point.

if (t1 < 0); // First intersection is behind
if (t2 < 0); // Second intersection is behind

if (t1 > 0); // First intersection is in front
if (t2 > 0); // Second intersection is in front

// The solution must be positive, we dont want to render
//   anything that is behind the camera.
// If ray intersects the spheres in two
//   positions (entering and exiting the sphere)
//   then we only care about the one entering
//   the sphere (the lower one).
float t = /* Choose t1 or t2 if there is an intersection */;

// We can finally find our intersection and normal
Vec3 intersectionPoint = rayPos + t*rayDir;
Vec3 normal = intersectionPoint - spherePos;
// NOTE: the normal vector is called normal but it
//   does not need to be normalized.

// Calculate a colour based on these two vectors
```

Just like `vector.c`, you may need to use `sqrt` in `spheres.c` in order to implement `doesIntersect`. Again, make sure you include `math.h` and link your program using `-lm`. More details in the compiling and linking section below.

## Conversion Between HEX and RGB Color Formats

Provided to you is the header file `color.h`. Since the input will provide color not in RGB in the range $[0,1]$, but in HEX, you will have to convert from HEX to RGB.

The HEX format is simply the RGB format on the range $[0,255]$, where each of the three values is in hexadecimal, and represented as a single string. For example, all the following represent the same color in different formats:

| Color Format  | Value             |
| ------------- | ----------------- |
| HEX           | `0x00FF33`        |
| RGB $[0,255]$ | `[0, 255, 51]`    |
| RGB $[0,1]$   | `[0.0, 1.0, 0.2]` |

When reading any color from the input file, it will be in HEX (will always be in the format `0x######` where `#` is a hexadecimal digit). You have to store it in `unsigned int`; this is because you will have to unpack this value and convert it into RGB $[0,1]$ using `Vec3`.

Using the exmple above, `0x00FF33`, which looks like `00000000 11111111 00110011` in binary, should be converted to a `Vec3` in the form `[0.0, 1.0, 0.2]`.

Given to you in `color.h`, is the following function prototype that should be implemented by you in `color.c`. This function should convert from HEX to RGB $[0,1]$ and return it. Implement it using the process described above.

```C
Vec3 unpackRGB(unsigned int packedRGB);
```

## Assigning Colors

There is one additional complication. You are provided with the *color index* each sphere and the background should be, and a list of colors in random order. 

You need to:
1. Read the list of colors in HEX (you are provided with the number of colors, and a list of colors, see [input specifications](#input)).
2. Sort the list of colors using `qsort` according to the following comparison function. You may simply copy and paste this function into your `color.c` file.

```C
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
```

3. Each sphere has a color index. This index corresponds to the *sorted* list, so a sphere color of index $0$ will be the HEX color at index $0$ of the list, and so on.
4. The background color also has an index, as it is simply one of the availiable colors.

Note that several spheres may have the same color index, and one or more spheres may be the same color as the background. However, you will not encounter duplicate colors in the list.

## Lighting and Calculating Color

After calculating intersection, the program has everything it needs to know to calculate a final pixel color and where to write it to. All the things the program needs to know are:
- $(x,y):$ Pixel to write to.
- $\vec{S}:$ Color of the sphere.
- $\vec{l}:$ Light position.
- $b:$ Light brightness.
- $\vec{p}:$ Intersection point.
- $\vec{n}:$ Surface normal.

The final color in RGB, given by $P(x,y)$ should be calculated as follows:

$$
P(x,y)=I\vec{S}
$$

Where $I$ is the intensity of the light. It makes sense for this intensity to decrease gradually as it's distance to the intersection point increases. This is why the intensity is calculated as

$$
I=\min(1,I_{0})\qquad\text{ where }\qquad I_{0}=b\times\frac{\max(\vec{d}\cdot\vec{n},0)}{\text{dist}(\vec{l},\vec{p})^{2}}
$$

Where $\vec{d}$ is the **normalized** light direction from the intersection point (going out of the intersection point, not into) (**HINT:** `subtract` and `normalize` functions should prove useful when calculating $\vec{d}$).

We clamp the dot product between $\vec{d}$ and $\vec{n}$ to be $\ge0$ in order to prevent a negative intensity value.

NOTE: It is very important to cap the intensity at $1$.


## Casting Shadows onto Surfaces

Once an intersection is found by a ray, there is a possibility that there is another sphere is blocking the light. This would result in a shadow.

Simulating this can be done using what has been implemented so far.

---

**Implementation:**

Once a ray intersects with a sphere and the lighting is calculated at that point (details in the [lighting section](#lighting-and-calculating-color)), call this color value `surfaceLightingColor`, checking for a shadow should be done in this way:
1. Cast a ray from the intersection point in the direction of the light.
2. Check if that ray intersects with anything.
    - If it does, then scale `surfaceLightingColor` down by a factor `shadowFactor`, this will make the surface appear darker.
    - If not then there is no shadow here and `surfaceLightingColor` is the final pixel color.

**`shadowFactor` is always equal to `0.1`**

---

**Important:** When casting a ray to check for shadows, make sure that the ray's position vector is not equal to the intersection point exactly. It should be slightly moved in front (this is to avoid floating point precision causing the ray to begin inside the sphere).

This can easily be fixed by moving the intersection point slightly in the surface normal vector's direction.

If $\vec{i}$ is the intersection point and $\vec{n}$ is the surface normal at that point, then the ray that checks for shadows' position vector $\vec{p}$ should be calculated as

$$\vec{p}=\vec{i}+0.001\vec{n}$$

Not doing this will result in very small visual errors such as small black spots on spheres.

---

Below is the difference between **casting shadows**, and **not casting shadows**:

<img src="./assets/12_no_shadows.png" height="400px" />
<img src="./assets/FS12.png" height="400px" />


## Using PPM Files to Render Images

After calculating a color for a pixel, you will have to write it to a PPM file (just like lab 3). You can learn more about this format [here](https://netpbm.sourceforge.net/doc/ppm.html), or read the below section for the relevant information.

Here is an example Portable Pixel Map (PPM) image:

```
P3
3 2
255
255 0 0 0 255 0 0 0 255
255 255 255 0 0 0 120 120 120
```

The first 3 lines is the header and should always be the following:
- `P3` specifies that this PPM file is in ASCII.
- `3 2` are the image width and image height. Change these accordingly to your image.
- `255` specifies the maximum value for intensity. Since we will be using the RGB colour format, 255 is what you should use. This means that white is represented as `255 255 255`, red is `255 0 0`, black is `0 0 0`, etc.

The lines after the header represent pixels:
- Each pixel consists of 3 integers from 0 to 255, representing the R, G, B values
- Each pixel is sequentially written from left to right then top to bottom according to the image width and height specified in the header.
- Each integer value can be separated with any whitespace. The extra spaces and newlines in the example were added for visual clarity

This results in the image:

<img src="./assets/ppm_example.png">

---

Provided to you in `color.h` is the following function prototype

```C
void writeColour(FILE *ppmFile, Vec3 color);
```

This function should be implemented by you in `color.h`, and should write the given color to `ppmFile` in accordance to the appropriate PPM format.

**TIP:** Writing to the image in order from (in image coordinates) `0,0`, to `imgW-1,imgH-1` will result in an upside down image. This is because the first pixel written to a PPM file is always the top left corner of the image. **Make sure your image is not upside down**.

### Viewing PPM Images

You are provided with a program named `viewppm`. This program will take a path to a PPM file as an argument, and display the image on the terminal, including colors. An example on how to use this is `./viewppm FS_Testcases/12_output.ppm`. This will display a very low quality version of the image.

**MAC USERS:** The default terminal in Mac does not support 24-bit colors and so the colors of the output of `viewppm` are slightly off.

`viewppm` is meant to be used to quickly test your program and to make sure that your PPM files are formatted correctly.

To view the image at its full resolution, you have some other options: [This website](https://www.cs.rhodes.edu/welshc/COMP141_F16/ppmReader.html), or if you use Visual Studio Code you can use [this extension](https://marketplace.visualstudio.com/items?itemName=ngtystr.ppm-pgm-viewer-for-vscode) to view them directly in the IDE. Make sure that the file extension is `.ppm`.

### Comparing Images

There is a lot of room for error in this assignment, and since the output is so large we will accept solutions _slightly_ off.

You are provided with a python file named `ppmcmp.py`.

This program requires two positional arguments:
1. PPM image path 1
2. PPM image path 2

The output of this program is a real number in the range $[0,255\sqrt{3}]$. This value represents the average Cartesian distance between each pixel of images 1 and 2 after applying a Gaussian Blur. Basically, the larger the output of this program, the less similar both images are.

Example usage: `python3 ppmcmp.py MS2_Testcases/11_output.ppm MS2_Testcases/11_student.ppm`

An output of $0$ signifies that both images are identical, while an output of $255\sqrt{3}=441.67$, the maximum possible value, occurs when one image is completely white, and the other completely black.

**Your solution is considered passable if the output of `ppmcmp.py` is $\le5$**. Note that if your image barely passes on one example, there may be drastically different results on other examples depending on your mistake, so please test your program thoroughly.

## The Rendering Pipeline

The rendering pipeline is a procedure that runs for each pixel and results in a final color. It will use everything implemented so far so make sure that it is all working correctly.

For each pixel, the rendering pipeline should perform the following tasks (in order):
1. Create a ray (multiple rays when implementing [anti-aliasing](#anti-aliasing)) ([camera and viewport section](#the-camera-and-viewport)).
2. Check for any sphere intersections with that ray ([sphere intersection section](#checking-for-sphere-intersection)).
    - If there are no intersections, then the final color is the background color and the procedure is done.
3. If the ray hits a sphere, then calculate the surface color at that point affected by lighting ([lighting section](#lighting-and-calculating-color)).
    - **IMPORTANT:** Make sure the rendered sphere for each ray is the closest intersecting sphere.
4. If there is any surface between the intersection point and [the light](#light-and-background-color), then a shadow is being cast onto this surface. If this is the case, then darken it accordingly ([shadow casting section](#casting-shadows-onto-surfaces)).
5. The color calculated in step 3 or step 4 is the final color. The procedure is done.

As seen above, there are 3 possibilities for the final color: a lit surface, a shaded surface, or the background color.

After calculating a pixel's final color, it should be written to an image using [the PPM format](#using-ppm-files-to-render-images).

## Anti-Aliasing

Anti-aliasing is a tecnique used in graphics programming to smooth out jagged edges. You may have noticed these jagged edges by this point. Below is an example of the difference between a regular render, and a render using anti-aliasing:

<img src="./assets/11_no_anti_aliasing.png" height="400px" />
<img src="./assets/11_anti_aliasing.png" height="400px" />

There are many ways to produce this effect, for this assignment, you will be implementing grid sampling anti-aliasing. This is done by calculating the final color of each pixel multiple times, in different places, then averaging the result.

In this assignment **you must sample each pixel 9 times**. The places where you must sample each pixel are in the centre of each cell if the pixel was divided into a 3x3 grid. See the diagram below

<img src="./assets/anti-aliased-pixel.png" />

The final pixel color is the average all these samples. The average of an RGB color represented as a `Vec3` can be calculated using vector addition and scalar division.

Note that an entire process of color calculation is done _for each pixel sample_. Yes, adding this feature will make your program run nearly $9$ times slower than before. This is why it is the last feature to implement.

# Input and Output Specifications and Examples

## Input

The **input is the same for all milestones/final submission** and is given in two ways:

Firstly, your program will be given two commandline arguments: `<input file path (char)> <output file path (char)>`. The first argument is the path of the input file which contains all the information needed to build the world. The second argument is the path of the file to which your program should output (this will be a `txt` file for Milestone 1, and a `ppm` file for Milestone 2 and the Final Submission).

Secondly, the information needed to build the world is given in the input file specified in the first commandline argument. The input file will have the following structure:

```
<image width (int)> <image height (int)>
<viewport height (float)>
<focal length (float)>
<light position (3float)> <light brightness (float)>
<number of colors `m` (int)>
<color 1 (HEX)> <color 2 (HEX)> ... <color m (HEX)>
<background color index (int)>
<number of spheres `n` (int)>
<sphere 1 position (3float)> <sphere 1 radius (float)> <sphere 1 color index (int)>
<sphere 2 position (3float)> <sphere 2 radius (float)> <sphere 2 color index (int)>
...
<sphere n position (3float)> <sphere n radius (float)> <sphere n color index (int)>
```

Where:
- `int` is an integer value (will always be able to be stored using `int` in the lab machines).
- `float` is a floating point value (will always be able to be stored using `float` in the lab machines).
- `3float` are three consecutive `float`'s. Together they form a vector in 3 dimensions.
- `HEX` is a color given in the HEX format. This will always be in the format `0x######` where each `#` will be a hexadecimal digit.
    - Furthermore, you **must** store this value as an `unsigned int` since it will be used as an argument in a function expecting a value of this type.

The background and spheres color indices are used to determine their respective color off of the color list. This is explained in more detail in the [color assingment section](#assigning-colors) and the [light and background color section](#light-and-background-color).

**You may assume all input is valid.**

## Output

Your program should output different things based on which milestone/final submission is being tested.

Each milestone/final submission is compiled with a different preprocessor macro. Your program should output the corresponding output for each macro.

---

### Milestone 1 Output

**Milestone 1 will always be compiled using the preprocessor macro `MS1`. Your program should output the following only if `MS1` is defined.**

The output for milestone 1 will test the world you built off the given input, as well as your `vector.h` functions.

In this section, all `Vec3`s should be printed as `(x, y, z)` where `x, y, z` are formatted to one decimal place. Furthermore, all floating point values should also be formatted to one decimal place (`"%.1f"` is sufficient when formatting).

The first four lines will test `add`, `subtract`, `normalize`, and `scalarMultiply` from `vector.h` (in that order). The output should be as follows:

```
<background color (Vec3)> + <light position (Vec3)> = <result (Vec3)>
<background color (Vec3)> - <light position (Vec3)> = <result (Vec3)>
<viewport width (float)> * <light position (Vec3)> = <result (Vec3)>
normalize<light position (Vec3)> = <result (Vec3)>
```

The rest of the output will be repeated for each of the spheres (the order of the spheres should be in the same order as the input). Each sphere will have four lines testing `scalarDivide`, `dot`, `distance`, and `length` (in that order). The output should be as follows for each sphere:

```

<sphere color (Vec3)> / <sphere radius (float)> = <result (Vec3)>
dot(<light position (Vec3)>, <sphere position (Vec3)>) = <result (float)>
distance(<light position (Vec3)>, <sphere position (Vec3)>) = <result (float)>
length<sphere position (Vec3)> = <result (float)>
```

**NOTE:** Notice the newline character at the beginning of each sphere's output.


### Milestone 1 Example I/O

#### Example 1

Input:
```
640 480
2.0
1.0
20.0 20.0 10.0 1000.0
4
0x1188EE 0xDD2266 0xDD7700 0x11CC66
0
3
2.0 0.0 -5.0 2.0 2
-2.0 0.0 -5.0 2.0 3
0.0 -102.0 -5.0 100.0 1
```

Output:
```
(0.0, 0.0, 0.0) + (20.0, 20.0, 10.0) = (20.0, 20.0, 10.0)
(0.0, 0.0, 0.0) - (20.0, 20.0, 10.0) = (-20.0, -20.0, -10.0)
2.7 * (20.0, 20.0, 10.0) = (53.3, 53.3, 26.7)
normalize(20.0, 20.0, 10.0) = (0.7, 0.7, 0.3)

(1.0, 1.0, 1.0) / 2.0 = (0.5, 0.5, 0.5)
dot((20.0, 20.0, 10.0), (2.0, 0.0, -5.0)) = -10.0
distance((20.0, 20.0, 10.0), (2.0, 0.0, -5.0)) = 30.8
length(2.0, 0.0, -5.0) = 5.4

(1.0, 1.0, 1.0) / 2.0 = (0.5, 0.5, 0.5)
dot((20.0, 20.0, 10.0), (-2.0, 0.0, -5.0)) = -90.0
distance((20.0, 20.0, 10.0), (-2.0, 0.0, -5.0)) = 33.3
length(-2.0, 0.0, -5.0) = 5.4

(1.0, 1.0, 1.0) / 100.0 = (0.0, 0.0, 0.0)
dot((20.0, 20.0, 10.0), (0.0, -102.0, -5.0)) = -2090.0
distance((20.0, 20.0, 10.0), (0.0, -102.0, -5.0)) = 124.5
length(0.0, -102.0, -5.0) = 102.1
```

#### Example 2

Input:
```
640 480
2.0
5.0
0.0 20.0 0.0 500.0
5
0x97C4EB 0x88CC66 0xEB6E0A 0xEBBE0A 0xEB3EDA
0
4
0.0 -41.0 -18.0 40.0 1
0.4 1.0 -10.0 0.5 3
0.6 -0.3 -10.2 0.3 4
-0.4 -0.1 -10.5 0.7 2
```

Output:
```
(0.0, 0.0, 0.0) + (0.0, 20.0, 0.0) = (0.0, 20.0, 0.0)
(0.0, 0.0, 0.0) - (0.0, 20.0, 0.0) = (0.0, -20.0, 0.0)
2.7 * (0.0, 20.0, 0.0) = (0.0, 53.3, 0.0)
normalize(0.0, 20.0, 0.0) = (0.0, 1.0, 0.0)

(1.0, 1.0, 1.0) / 40.0 = (0.0, 0.0, 0.0)
dot((0.0, 20.0, 0.0), (0.0, -41.0, -18.0)) = -820.0
distance((0.0, 20.0, 0.0), (0.0, -41.0, -18.0)) = 63.6
length(0.0, -41.0, -18.0) = 44.8

(1.0, 1.0, 1.0) / 0.5 = (2.0, 2.0, 2.0)
dot((0.0, 20.0, 0.0), (0.4, 1.0, -10.0)) = 20.0
distance((0.0, 20.0, 0.0), (0.4, 1.0, -10.0)) = 21.5
length(0.4, 1.0, -10.0) = 10.1

(1.0, 1.0, 1.0) / 0.3 = (3.3, 3.3, 3.3)
dot((0.0, 20.0, 0.0), (0.6, -0.3, -10.2)) = -6.0
distance((0.0, 20.0, 0.0), (0.6, -0.3, -10.2)) = 22.7
length(0.6, -0.3, -10.2) = 10.2

(1.0, 1.0, 1.0) / 0.7 = (1.4, 1.4, 1.4)
dot((0.0, 20.0, 0.0), (-0.4, -0.1, -10.5)) = -2.0
distance((0.0, 20.0, 0.0), (-0.4, -0.1, -10.5)) = 22.7
length(-0.4, -0.1, -10.5) = 10.5
```

#### Example 3

Input:
```
640 480
2.0
5.0
-10.0 10.0 -30.0 500.0
5
0x6ABADA 0xFFFF00 0xFF4500 0x00FF00 0x0000FF
2
4
-6.0 0.0 -50.0 5.0 4
3.0 0.0 -55.0 3.0 3
10.0 0.0 -60.0 2.0 1
15.0 0.0 -65.0 1.0 0
```

Output:
```
(0.0, 0.0, 0.0) + (-10.0, 10.0, -30.0) = (-10.0, 10.0, -30.0)
(0.0, 0.0, 0.0) - (-10.0, 10.0, -30.0) = (10.0, -10.0, 30.0)
2.7 * (-10.0, 10.0, -30.0) = (-26.7, 26.7, -80.0)
normalize(-10.0, 10.0, -30.0) = (-0.3, 0.3, -0.9)

(1.0, 1.0, 1.0) / 5.0 = (0.2, 0.2, 0.2)
dot((-10.0, 10.0, -30.0), (-6.0, 0.0, -50.0)) = 1560.0
distance((-10.0, 10.0, -30.0), (-6.0, 0.0, -50.0)) = 22.7
length(-6.0, 0.0, -50.0) = 50.4

(1.0, 1.0, 1.0) / 3.0 = (0.3, 0.3, 0.3)
dot((-10.0, 10.0, -30.0), (3.0, 0.0, -55.0)) = 1620.0
distance((-10.0, 10.0, -30.0), (3.0, 0.0, -55.0)) = 29.9
length(3.0, 0.0, -55.0) = 55.1

(1.0, 1.0, 1.0) / 2.0 = (0.5, 0.5, 0.5)
dot((-10.0, 10.0, -30.0), (10.0, 0.0, -60.0)) = 1700.0
distance((-10.0, 10.0, -30.0), (10.0, 0.0, -60.0)) = 37.4
length(10.0, 0.0, -60.0) = 60.8

(1.0, 1.0, 1.0) / 1.0 = (1.0, 1.0, 1.0)
dot((-10.0, 10.0, -30.0), (15.0, 0.0, -65.0)) = 1800.0
distance((-10.0, 10.0, -30.0), (15.0, 0.0, -65.0)) = 44.2
length(15.0, 0.0, -65.0) = 66.7
```

All of these and more testcases may be found in `MS1_Testcases`.

---

### Milestone 2 Output

**Milestone 2 will always be compiled using the preprocessor macro `MS2`. Your program should output the following only if `MS2` is defined.**

The output of your program should be one image in the PPM format. Refer to [the section explaining PPM](#using-ppm-files-to-render-images) for details on how to implement this.

This image must be in grayscale. Where spheres are white and the background color is black. The spheres should be lit correctly.

See [milestone 2 examples](#milestone-2-examples) for example I/O.

### Milestone 2 Example I/O

#### Example 1

Input:
```
640 480
2.0
1.0
20.0 20.0 10.0 1000.0
4
0x1188EE 0xDD2266 0xDD7700 0x11CC66
0
3
2.0 0.0 -5.0 2.0 2
-2.0 0.0 -5.0 2.0 3
0.0 -102.0 -5.0 100.0 1
```

Output:

<img src="assets/MS211.png" />

#### Example 2

Input:
```
640 480
2.0
5.0
0.0 20.0 0.0 500.0
5
0x97C4EB 0x88CC66 0xEB6E0A 0xEBBE0A 0xEB3EDA
0
4
0.0 -41.0 -18.0 40.0 1
0.4 1.0 -10.0 0.5 3
0.6 -0.3 -10.2 0.3 4
-0.4 -0.1 -10.5 0.7 2
```

Output:

<img src="assets/MS212.png" />

#### Example 3

Input:
```
640 480
2.0
5.0
-10.0 10.0 -30.0 500.0
5
0x6ABADA 0xFFFF00 0xFF4500 0x00FF00 0x0000FF
2
4
-6.0 0.0 -50.0 5.0 4
3.0 0.0 -55.0 3.0 3
10.0 0.0 -60.0 2.0 1
15.0 0.0 -65.0 1.0 0
```

Output:

<img src="assets/MS213.png" />

All of these and more testcases may be found in `MS2_Testcases`.

---

### Final Submission Output

**The Final Submission will always be compiled using the preprocessor macro `FS`. Your program should output the following only if `FS` is defined.**

Just like milestone 2, the output of your program should be one image in the PPM format. Refer to [the section explaining PPM](#using-ppm-files-to-render-images) for details on how to implement this.

The image must now be in full color according to the color specified in the input file. The image also must be rendered using anti-aliasing.

### Final Submission Example I/O

#### Example 1

Input:
```
640 480
2.0
1.0
20.0 20.0 10.0 1000.0
4
0x1188EE 0xDD2266 0xDD7700 0x11CC66
0
3
2.0 0.0 -5.0 2.0 2
-2.0 0.0 -5.0 2.0 3
0.0 -102.0 -5.0 100.0 1
```

Output:

<img src="assets/FS11.png" />

#### Example 2

Input:
```
640 480
2.0
5.0
0.0 20.0 0.0 500.0
5
0x97C4EB 0x88CC66 0xEB6E0A 0xEBBE0A 0xEB3EDA
0
4
0.0 -41.0 -18.0 40.0 1
0.4 1.0 -10.0 0.5 3
0.6 -0.3 -10.2 0.3 4
-0.4 -0.1 -10.5 0.7 2
```

Output:

<img src="assets/FS12.png" />

#### Example 3

Input:
```
640 480
2.0
5.0
-10.0 10.0 -30.0 500.0
5
0x6ABADA 0xFFFF00 0xFF4500 0x00FF00 0x0000FF
2
4
-6.0 0.0 -50.0 5.0 4
3.0 0.0 -55.0 3.0 3
10.0 0.0 -60.0 2.0 1
15.0 0.0 -65.0 1.0 0
```

Output:

<img src="assets/FS13.png" />

All of these and more testcases may be found in `FS_Testcases`.

# Checking

For this assignment, you are provided with three check scripts, one for each milestone+final submission. This script will compare your program's outputs to the expected outputs. To pass each check script, your program's output should be an exact match to the expected output for all inputs given.

For milestone 1, milestone 2, and the final submission, the check scripts are named `MS1_check.sh`, `MS2_check.sh`, and `FS_check.sh`, and each script will take into account the test cases provided in `MS1_Testcases`, `MS2_Testcases`, and `FS_Testcases` directories respectively. `MS1_check.sh` and `MS2_check.sh` will also compile using the appropriate preprocessor macro, while `FS_check.sh` will use `make` commands to compile (so **make sure you complete your Makefile before you run `FS_check.sh`**).

In order to run each script, first run this command to grant it proper permissions (change `check.sh` to the appropriate check script according to the milestone/final submission you want to check):

`chmod 700 check.sh`

Then to run the script run the command:

`./check.sh`

Read the output for more details should you fail any test cases or fail compilation.

# Marking Scheme

**Milestone 1 (10 pts, worth 2%)**

- If you pass `MS1_check.sh`:
    - Pass `MS1_check.sh` (5 pts).
    - Pass MS1 mark cases (5 pts).
    
- If you fail `MS1_check.sh`:
    - Pass MS1 mark cases (10 pts).
    
- Demo if selected (Pass/Fail)
    - Fail the demo and you will recieve 0 points for this section.

**Milestone 2 (10 pts, 2%)**

- If you pass `MS2_check.sh`:
    - Pass `MS2_check.sh` (5 pts).
    - Pass MS2 mark cases (5 pts).
    
- If you fail `MS2_check.sh`:
    - Pass MS2 mark cases (10 pts).
    
- Demo if selected (Pass/Fail)
    - Fail the demo and you will recieve 0 points for this section.

**Memory Leaks:**
- If your program passes a mark case but leaks memory, 50% of the points that mark case is worth will be deducted.

**Final Submission (20 pts, 13%)**

- If you pass `FS_check.sh`:
    - Pass `check.sh` (10 pts).
    - Pass FS mark cases (10 pts).
    
- If you fail `FS_check.sh`:
    - Pass FS mark cases (20 pts).

**Memory Leaks:** For both milestones and the final submission, if your program passes a mark case but leaks memory, 50% of the points that mark case is worth will be deducted.

**After calculating your points for the final submission, your grade for the final submission will be calculated as the maximum grade between:**
- 40% Milestone 1, 40% Milestone 2, 20% Final Submission.
- 80% Milestone 2, 20% Final Submission.
- 100% Final Submission.

<!-- Assignment description end -->
