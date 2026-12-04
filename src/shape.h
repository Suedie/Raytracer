#ifndef SHAPE_H
#define SHAPE_H

#include "canvas.h"
#include "vector3.h"

typedef enum {
    SHAPE_SPHERE,
    SHAPE_TRIANGLE,
    SHAPE_PLANE
} shape_type;

typedef struct {
    pixel colour;
    float specular;
    float reflective;
} material;

typedef struct {
    vector3 centre;
    float radius;
    float radius_sqr;
} sphere;

typedef struct {

} plane;

typedef struct {
    vector3 a;
    vector3 b;
    vector3 c;
} triangle;

typedef struct {
    shape_type type;
    material material;
    union {
        sphere sphere;
        triangle triangle;
        plane plane;
    };
} shape;

shape shape_construct_sphere(vector3 center_pos, float radius, material mat);
void shape_set_radius(sphere *s, float radius);

#endif