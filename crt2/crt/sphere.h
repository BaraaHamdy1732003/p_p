#ifndef _SPHERE_H
#define _SPHERE_H

#include "ray.h"
#include "vec.h"

struct sphere
{
    struct vec color;
    float roughness;
    struct vec center;
    float radius;
    bool is_light_source;
};

float sphere_hit(const struct sphere *sphere, const struct ray *ray);
void sphere_diffuse(const struct sphere *sphere, struct ray *ray);
struct vec sphere_color(const struct sphere *sphere, struct vec point);

#endif // _SPHERE_H
