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
    vector3 origin;
    vector3 direction_u;
    vector3 direction_v;
    float scalar_u;
    float scalar_v;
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
shape shape_construct_plane(vector3 origin, vector3 direction_u, vector3 direction_v, float scalar_u, float scalar_v, material mat);
void shape_set_sphere_radius(sphere *sp, float radius);
vector3 shape_normal(vector3 point, const shape *sh);

#endif