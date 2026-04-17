#ifndef _RENDERER_H
#define _RENDERER_H

#include <stddef.h>

#include "sphere.h"
#include "vec.h"

struct renderer
{
    size_t max_depth;

    size_t sphere_count;
    struct sphere **spheres;

    struct vec bg_color;

    struct vec camera_pos;
    struct vec sensor_pos;

    float sensor_width;
    float sensor_height;

    size_t image_width;
    size_t image_height;

    float pixel_width;
    float pixel_height;

    float *r;
    float *g;
    float *b;
};

void renderer_init(struct renderer *renderer);
void renderer_render(struct renderer *renderer, size_t spp);
void renderer_adjust_colors(struct renderer *renderer, float max);
void renderer_free(struct renderer *renderer);
struct vec get_point(const struct renderer *renderer, size_t x, size_t y);
struct vec trace_ray(struct renderer *renderer, struct ray *ray);

#endif // _RENDERER_H
