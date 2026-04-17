#include "sphere.h"

#include <float.h>
#include <math.h>

#include "isect.h"
#include "vec.h"

float sphere_hit(const struct sphere *sphere, const struct ray *ray)
{
    struct vec eo = vec_sub(sphere->center, ray->start);

    float v = vec_dot(eo, ray->dir);
    if (v < 0.0f)
        return ISECT_NULL_DIST;

    float disc = sphere->radius * sphere->radius - (vec_dot(eo, eo) - v * v);
    if (disc < 0.0f)
        return ISECT_NULL_DIST;

    float dist = v - sqrtf(disc);
    return dist == 0.0f
        ? ISECT_NULL_DIST
        : dist;
}

struct vec sphere_normal(const struct sphere *sphere, const struct ray *ray)
{
    return vec_norm(vec_sub(ray->start, sphere->center));
}

void sphere_diffuse(const struct sphere *sphere, struct ray *ray)
{
    struct vec normal = sphere_normal(sphere, ray);

    if (sphere->roughness > 0.0f)
    {
        ray->dir = vec_norm(vec_add(normal, vec_rand_unit()));
    }
    else
    {
        struct vec dir_norm_comp = vec_scale(normal, vec_dot(ray->dir, normal));
        ray->dir = vec_sub(ray->dir, vec_scale(dir_norm_comp, 2.0f));
    }
}

struct vec sphere_color(const struct sphere *sphere, struct vec point)
{
    return sphere->color;
}
