#ifndef SHAPE_H
#define SHAPE_H

#include "canvas.h"
#include "vector3.h"

typedef enum {
    SPHERE,
    TRIANGLE,
    PLANE
} shape_type;

typedef struct {
    vector3 centre;
    float radius;
    float radius_sqr;
    pixel colour;
    float specular;
    float reflective;
} sphere;

typedef struct {
    pixel colour;
    float specular;
    float reflective;
} material;

typedef struct {
    union {
        sphere sphere;
    };
} shape;

sphere construct_sphere(vector3 center_pos, float radius, pixel colour, float specular, float reflective);
void set_radius(sphere *s, float radius);

#endif