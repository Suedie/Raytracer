#include "shape.h"
#include "vector3.h"

shape shape_construct_sphere(vector3 center_pos, float radius, material mat) {
    return (shape) {SHAPE_SPHERE, mat, (sphere) {center_pos, radius, radius * radius}};
}

void shape_set_radius(sphere *s, float radius) {
    s->radius = radius;
    s->radius_sqr = radius * radius;
}