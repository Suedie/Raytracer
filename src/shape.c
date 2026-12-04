#include "shape.h"
#include "vector3.h"

shape shape_construct_sphere(vector3 center_pos, float radius, material mat) {
    return (shape) {
        .type = SHAPE_SPHERE,
        .material = mat,
        .sphere = (sphere) {center_pos, radius, radius * radius}
    };
}

shape shape_construct_plane(vector3 origin, vector3 direction_u, vector3 direction_v, float scalar_u, float scalar_v, material mat) {
    return (shape) {
        .type = SHAPE_PLANE,
        .material = mat,
        .plane = (plane) {.origin = origin,
            .direction_u = direction_u,
            .direction_v = direction_v,
            .scalar_u = scalar_u,
            .scalar_v = scalar_v}
        };
}

void shape_set_sphere_radius(sphere *sp, float radius) {
    sp->radius = radius;
    sp->radius_sqr = radius * radius;
}

static vector3 sphere_normal(vector3 point, sphere sp) {
    return vector3_normalize(vector3_sub(point, sp.centre));
}

static vector3 triangle_normal(triangle tr) {
    return (vector3) {0.0f,0.0f,0.0f};
}

static vector3 plane_normal(plane pl) {
    vector3 normal = vector3_cross(pl.direction_u, pl.direction_v);
    return vector3_normalize(normal);
}

vector3 shape_normal(vector3 point, const shape *sh) {
    switch (sh->type) {
        case SHAPE_SPHERE:
            return sphere_normal(point, sh->sphere);
        case SHAPE_TRIANGLE:
            return triangle_normal(sh->triangle);
        case SHAPE_PLANE:
            return plane_normal(sh->plane);
    }
    return (vector3) {0.0f, 0.0f, 0.0f};
}