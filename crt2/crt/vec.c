#include "vec.h"

#include <math.h>
#include <stdlib.h>

struct vec vec_add(struct vec v0, struct vec v1)
{
    return (struct vec)
    {
        .x = v0.x + v1.x,
        .y = v0.y + v1.y,
        .z = v0.z + v1.z
    };
}

struct vec vec_cross(struct vec v0, struct vec v1)
{
    return (struct vec)
    {
        .x = v0.z * v1.y - v0.y * v1.z,
        .y = v0.x * v1.z - v0.z * v1.x,
        .z = v0.y * v1.x - v0.x * v1.y
    };
}

float vec_dot(struct vec v0, struct vec v1)
{
    return v0.x * v1.x + v0.y * v1.y + v0.z * v1.z;
}

float vec_len_sq(struct vec v)
{
    return vec_dot(v, v);
}

float vec_len(struct vec v)
{
    return sqrtf(vec_len_sq(v));
}

struct vec vec_mul(struct vec v0, struct vec v1)
{
    return (struct vec)
    {
        .x = v0.x * v1.x,
        .y = v0.y * v1.y,
        .z = v0.z * v1.z
    };
}

struct vec vec_negate(struct vec v)
{
    return (struct vec) { .x = -v.x, .y = -v.y, .z = -v.z };
}

struct vec vec_norm(struct vec v)
{
    float len = vec_len(v);

    if (len == 0.0f)
        return VEC_ZERO;

    return (struct vec)
    {
        .x = v.x / len,
        .y = v.y / len,
        .z = v.z / len
    };
}

struct vec vec_scale(struct vec v, float s)
{
    return (struct vec)
    {
        .x = v.x * s,
        .y = v.y * s,
        .z = v.z * s
    };
}

struct vec vec_set_all(float val)
{
    return (struct vec) { .x = val, .y = val, .z = val };
}

struct vec vec_sub(struct vec v0, struct vec v1)
{
    return (struct vec)
    {
        .x = v0.x - v1.x,
        .y = v0.y - v1.y,
        .z = v0.z - v1.z
    };
}

struct vec vec_rand_unit()
{
    struct vec rand_unit;
    float length;

    do
    {
        rand_unit.x = (float)rand() / RAND_MAX * 2.0f - 1.0f;
        rand_unit.y = (float)rand() / RAND_MAX * 2.0f - 1.0f;
        rand_unit.z = (float)rand() / RAND_MAX * 2.0f - 1.0f;

        length = vec_len(rand_unit);
    }
    while (length == 0.0f || length > 1.0f);

    return vec_norm(rand_unit);
}

struct vec vec_rand_on_ss(struct vec n)
{
    struct vec rand_unit = vec_rand_unit();
    return vec_dot(rand_unit, n) < 0.0f
        ? vec_negate(rand_unit)
        : rand_unit;
}
