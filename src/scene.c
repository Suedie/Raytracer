#include "scene.h"
#include "lights.h"
#include "shape.h"
#include <stdlib.h>

scene *scene_create (void) {
    scene *scene = malloc(sizeof(*scene));
    if (!scene) {
        return NULL;
    }
    scene->shapes = NULL;
    scene->shape_count = 0;
    scene->shape_capacity = 0;
    scene->scene_lights = lights_create();
    return scene;
}

void scene_add_shape (scene *s, shape sh) {
    if (s->shape_count >= s->shape_capacity) {
        int new_cap;
        if (s->shape_capacity <= 0) {
            new_cap = 4;
        } else {
            new_cap = s->shape_capacity * 2;
        }

        shape *new_shapes = realloc(s->shapes, new_cap * sizeof(*s->shapes));
        if (!new_shapes) {
            return;
        }
        s->shapes = new_shapes;
        s->shape_capacity = new_cap;
    }
    s->shapes[s->shape_count] = sh;
    s->shape_count++;
}