#ifndef SCENE_H
#define SCENE_H

#include "shape.h"
#include "lights.h"

typedef struct {
    shape *shapes;
    int shape_count;
    int shape_capacity;

    lights scene_lights;
} scene;

scene *scene_create (void);
void scene_add_shape (scene *s, shape sh);

#endif