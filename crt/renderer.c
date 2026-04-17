#include "renderer.h"
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <omp.h>  // Include OpenMP

#include "isect.h"
#include "util.h"

void renderer_render(struct renderer *renderer, size_t spp)
{
    struct vec start = renderer->camera_pos;

    // Parallelize the loop over the y-axis (scanlines)
#pragma omp parallel for schedule(dynamic) // dynamic scheduling for load balancing
    for (size_t y = 0; y < renderer->image_height; y++)
    {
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

                // Add the color for this sample
                renderer->r[y * renderer->image_width + x] += color.x;
                renderer->g[y * renderer->image_width + x] += color.y;
                renderer->b[y * renderer->image_width + x] += color.z;
            }

            // Average the color for this pixel
            renderer->r[y * renderer->image_width + x] /= spp;
            renderer->g[y * renderer->image_width + x] /= spp;
            renderer->b[y * renderer->image_width + x] /= spp;
        }
    }
}
