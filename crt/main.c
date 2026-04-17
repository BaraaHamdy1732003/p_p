#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "jpeg.h"
#include "vec.h"
#include "renderer.h"
#include "sphere.h"
#include "util.h"
#include "vec.h"

int main(int, char **)
{
    srand(time(NULL));

    struct renderer renderer;

    // max ray intersections
    renderer.max_depth = 50;

    // image size
    renderer.image_width = 512;
    renderer.image_height = 512;

    // background color
    renderer.bg_color = vec_set_all(0.005f);

    // camera settings
    renderer.camera_pos = (struct vec) { .x = 0.0f, .y = 0.0f, .z = -5.0 };
    renderer.sensor_pos = (struct vec) { .x = 0.0f, .y = 0.0f, .z = -4.76 };
    renderer.sensor_width = 0.2f;
    renderer.sensor_height = 0.2f;

    renderer_init(&renderer);
    printf("renderer_init: done\n");

    struct sphere *sph1 = new(struct sphere);
    sph1->center = VEC_ZERO;
    sph1->radius = 1.0f;
    sph1->color = (struct vec) { .x = 0.8f, .y = 0.8f, .z = 0.8f };
    sph1->roughness = 1.0f;
    sph1->is_light_source = false;

    struct sphere *sph2 = new(struct sphere);
    sph2->center = (struct vec) { .x = 0.0f, .y = -6.0f, .z = 0.0f };
    sph2->radius = 5.0f;
    sph2->color = (struct vec) { .x = 0.7f, .y = 0.7f, .z = 0.9f };
    sph2->roughness = 1.0f;
    sph2->is_light_source = false;

    struct sphere *sph3 = new(struct sphere);
    sph3->center = (struct vec) { .x = 1.5f, .y = 0.0f, .z = 0.0f };
    sph3->radius = 0.5f;
    sph3->color = (struct vec) { .x = 0.9f, .y = 0.9f, .z = 0.0f };
    sph3->roughness = 0.0f;
    sph3->is_light_source = false;

    struct sphere *sph4 = new(struct sphere);
    sph4->center = (struct vec) { .x = 1.3f, .y = -0.8f, .z = -0.5f };
    sph4->radius = 0.1f;
    sph4->color = VEC_ONE;
    sph4->roughness = 0.0f;
    sph4->is_light_source = true;

    renderer.sphere_count = 4;
    renderer.spheres = newarr(struct sphere *, renderer.sphere_count);
    renderer.spheres[0] = sph1;
    renderer.spheres[1] = sph2;
    renderer.spheres[2] = sph3;
    renderer.spheres[3] = sph4;

    printf("setup_scene: done\n");

    renderer_render(&renderer, 1'000);
    printf("renderer_render: done\n");
    renderer_adjust_colors(&renderer, 0.1f);
    printf("renderer_adjust_colors: done\n");
    save_jpeg("render.jpg", &renderer);
    printf("save_jpeg: done\n");
    renderer_free(&renderer);
    printf("renderer_free: done\n");
    return EXIT_SUCCESS;
}
