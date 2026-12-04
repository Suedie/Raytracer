#include "camera.h"
#include "canvas.h"
#include "shape.h"
#include "vector3.h"
#include "scene.h"
#include "render.h"
#include <math.h>
#include <raylib.h>
#include <stdbool.h>
#include "lights.h"


int main () {
    bool moved_this_frame = false;
    bool moved_last_frame = false;
    camera cam = camera_create_default();
    canvas *canv = canvas_create(1920, 1080);
    if (!canv) return 1;

    shape sphere_red        = shape_construct_sphere((vector3) {0.0f, -1.0f, 3.0f}, 1.0f, (material) {pixel_create(255, 0, 0), 500, 0.2f});
    shape sphere_blue       = shape_construct_sphere((vector3) {2.0f, 0.0f, 4.0f}, 1.0f, (material) {pixel_create(0, 0, 255), 500, 0.3f});
    shape sphere_green      = shape_construct_sphere((vector3) {-2.0f, 0.0f, 4.0f}, 1.0f, (material) {pixel_create(0, 255, 0), 10, 0.4f});
    shape plane_yellow      = shape_construct_plane((vector3) {0.0f, -1.0f, 0.0f}, (vector3) {1.0f, 0.0f, 0.0f}, (vector3) {0.0f, 0.0f, 1.0f}, INFINITY, INFINITY, (material) {pixel_create(255, 255, 0), 1000, 0.5f});
    shape plane_purple      = shape_construct_plane((vector3) {-2.0f, 0.0f, 6.0f}, (vector3) {0.0f, 1.0f, 0.0f}, (vector3) {1.0f, 0.0f, 0.0f}, 2.0f, 2.0f, (material) {pixel_create(128, 0, 128), 1000, 0.5f});

    scene *scen = scene_create();
    if (!scen) return 1;

    scene_add_shape(scen, sphere_red);
    scene_add_shape(scen, sphere_blue);
    scene_add_shape(scen, sphere_green);
    scene_add_shape(scen, plane_yellow);
    scene_add_shape(scen, plane_purple);

    point_light pl = {{2.0f, 1.0f, 0.0f}, 0.6f};

    lights_add_point(&scen->scene_lights, pl);
    lights_set_ambient(&scen->scene_lights, (ambient_light){0.2f});
    lights_set_directional(&scen->scene_lights, (directional_light) {{1.0f, 4.0f, 4.0f}, 0.2f});

    render_scene_to_canvas (canv, &cam, scen, false);

    //Render code
    InitWindow(canv->width, canv->height, "Raytracer");
    SetTargetFPS(60);

    // The canvas pixels are tightly packed 8-bit RGB, so raylib can read them directly
    Image image = {
        .data = canv->pixels,
        .width = canv->width,
        .height = canv->height,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8,
    };
    Texture2D texture = LoadTextureFromImage(image);

    while (!WindowShouldClose()) {
        moved_this_frame = false;
        if (IsKeyDown(KEY_W)) {
            camera_move_forward(&cam, GetFrameTime());
            moved_this_frame = true;
        }
        if (IsKeyDown(KEY_S)) {
            camera_move_backward(&cam, GetFrameTime());
            moved_this_frame = true;
        }
        if (IsKeyDown(KEY_D)) {
            camera_move_right(&cam, GetFrameTime());
            moved_this_frame = true;
        }
        if (IsKeyDown(KEY_A)) {
            camera_move_left(&cam, GetFrameTime());
            moved_this_frame = true;
        }
        if (IsKeyDown(KEY_LEFT)) {
            camera_yaw_left(&cam, GetFrameTime());
            moved_this_frame = true;
        }
        if (IsKeyDown(KEY_RIGHT)) {
            camera_yaw_right(&cam, GetFrameTime());
            moved_this_frame = true;
        }

        if (moved_last_frame && !moved_this_frame) {
            render_scene_to_canvas (canv, &cam, scen, false);
            UpdateTexture(texture, canv->pixels);
            moved_last_frame = false;
        }
        else if (moved_this_frame) {
            render_scene_to_canvas (canv, &cam, scen, true);
            UpdateTexture(texture, canv->pixels);
            moved_last_frame = true;
        } else {
            moved_last_frame = false;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexture(texture, 0, 0, WHITE);
        DrawFPS(10, 10);
        EndDrawing();
    }

    UnloadTexture(texture);
    CloseWindow();

    return 0;
}