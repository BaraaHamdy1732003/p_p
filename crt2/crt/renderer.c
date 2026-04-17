#include "renderer.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <mpi.h>

#include "isect.h"
#include "util.h"
#include "vec.h"

void renderer_init(struct renderer *renderer)
{
    renderer->pixel_width = renderer->sensor_width / renderer->image_width;
    renderer->pixel_height = renderer->sensor_height / renderer->image_height;

    size_t pixel_count = renderer->image_width * renderer->image_height;
    renderer->r = newarr(float, pixel_count);
    renderer->g = newarr(float, pixel_count);
    renderer->b = newarr(float, pixel_count);
}

void renderer_free(struct renderer *renderer)
{
    free(renderer->spheres);
    // free(renderer->scene_simd);
    free(renderer->r);
    free(renderer->g);
    free(renderer->b);
}

struct vec get_point(const struct renderer *renderer, size_t x, size_t y)
{
    // TODO: arbitrary sensor position

    float pixel_width = renderer->pixel_width;
    float pixel_height = renderer->pixel_height;

    float vx = -0.5f * renderer->sensor_width + (x + 0.5f) * pixel_width;
    float vy = 0.5f * renderer->sensor_height - (y + 0.5f) * pixel_height;

    vx += (0.5f - (float)rand() / RAND_MAX) * renderer->pixel_width;
    vy += (0.5f - (float)rand() / RAND_MAX) * renderer->pixel_height;

    return (struct vec)
    {
        .x = vx,
        .y = vy,
        .z = renderer->sensor_pos.z
    };
}

struct isect find_min_isect(const struct renderer *renderer, struct ray *ray)
{
    struct isect min_isect = ISECT_NULL;

    for (size_t i = 0; i < renderer->sphere_count; i++)
    {
        float dist = sphere_hit(renderer->spheres[i], ray);
        if (dist == ISECT_NULL_DIST)
            continue;

        if (dist >= min_isect.distance)
            continue;

        min_isect.sphere_index = i;
        min_isect.distance = dist;
    }

    return min_isect;
}

struct vec trace_ray(struct renderer *renderer, struct ray *ray)
{
    struct vec color = VEC_ONE;

    for (size_t i = 0; i < renderer->max_depth; i++)
    {
        struct isect min_isect = find_min_isect(renderer, ray);
        if (min_isect.sphere_index == -1)
        {
            color = vec_mul(color, renderer->bg_color);
            break;
        }

        struct vec hit_point = vec_add(ray->start, vec_scale(ray->dir, min_isect.distance));
        struct sphere *nearest_sphere = renderer->spheres[min_isect.sphere_index];

        color = vec_mul(color, sphere_color(nearest_sphere, hit_point));

        if (nearest_sphere->is_light_source)
            break;

        // struct vec norm = vec_norm(vec_sub(hit_point, nearest_sphere->center));
        // ray->start = vec_add(hit_point, vec_scale(norm, 0.001f));

        ray->start = hit_point;
        sphere_diffuse(nearest_sphere, ray);
    }

    return color;
}

void renderer_render(struct renderer *renderer, size_t spp)
{
    struct vec start = renderer->camera_pos;

    for (size_t y = 0; y < renderer->image_height; y++)
    for (size_t x = 0; x < renderer->image_width; x++)
    {
        renderer->r[y * renderer->image_width + x] = 0.0f;
        renderer->g[y * renderer->image_width + x] = 0.0f;
        renderer->b[y * renderer->image_width + x] = 0.0f;

        for (size_t i = 0; i < spp; i++)
        {
            struct vec dir = vec_sub(get_point(renderer, x, y), start);
            struct ray ray = { .start = start, .dir = vec_norm(dir) };
            struct vec color = trace_ray(renderer, &ray);

            renderer->r[y * renderer->image_width + x] += color.x;
            renderer->g[y * renderer->image_width + x] += color.y;
            renderer->b[y * renderer->image_width + x] += color.z;
        }

        renderer->r[y * renderer->image_width + x] /= spp;
        renderer->g[y * renderer->image_width + x] /= spp;
        renderer->b[y * renderer->image_width + x] /= spp;
    }
}

void renderer_render_mpi(struct renderer *renderer, size_t spp, size_t row_start, size_t row_end)
{
    struct vec start = renderer->camera_pos;

    for (size_t y = row_start; y < row_end; y++)
    for (size_t x = 0; x < renderer->image_width; x++)
    {
        renderer->r[y * renderer->image_width + x] = 0.0f;
        renderer->g[y * renderer->image_width + x] = 0.0f;
        renderer->b[y * renderer->image_width + x] = 0.0f;

        for (size_t i = 0; i < spp; i++)
        {
            struct vec dir = vec_sub(get_point(renderer, x, y), start);
            struct ray ray = { .start = start, .dir = vec_norm(dir) };
            struct vec color = trace_ray(renderer, &ray);

            renderer->r[y * renderer->image_width + x] += color.x;
            renderer->g[y * renderer->image_width + x] += color.y;
            renderer->b[y * renderer->image_width + x] += color.z;
        }

        renderer->r[y * renderer->image_width + x] /= spp;
        renderer->g[y * renderer->image_width + x] /= spp;
        renderer->b[y * renderer->image_width + x] /= spp;
    }

    size_t idx = row_start * renderer->image_width;
    size_t pix_count = (row_end - row_start) * renderer->image_width;

    MPI_Send(&renderer->r[idx],
             pix_count,
             MPI_FLOAT,
             0,
             101,
             MPI_COMM_WORLD);

    MPI_Send(&renderer->g[idx],
             pix_count,
             MPI_FLOAT,
             0,
             102,
             MPI_COMM_WORLD);

    MPI_Send(&renderer->b[idx],
             pix_count,
             MPI_FLOAT,
             0,
             103,
             MPI_COMM_WORLD);
}

void renderer_adjust_colors(struct renderer *renderer, float max)
{
    size_t pixel_count = renderer->image_width * renderer->image_height;

    for (size_t i = 0; i < pixel_count; i++)
    {
        renderer->r[i] /= max;
        renderer->g[i] /= max;
        renderer->b[i] /= max;

        renderer->r[i] = fminf(renderer->r[i], 1.0f);
        renderer->g[i] = fminf(renderer->g[i], 1.0f);
        renderer->b[i] = fminf(renderer->b[i], 1.0f);

        renderer->r[i] = sqrtf(renderer->r[i]);
        renderer->g[i] = sqrtf(renderer->g[i]);
        renderer->b[i] = sqrtf(renderer->b[i]);
    }
}
