#ifndef _VEC_H
#define _VEC_H

struct vec
{
    float x;
    float y;
    float z;
};

#define VEC_ONE (struct vec) { .x = 1.0f, .y = 1.0f, .z = 1.0f }
#define VEC_UNIT_X (struct vec) { .x = 1.0f, .y = 0.0f, .z = 0.0f }
#define VEC_UNIT_Y (struct vec) { .x = 0.0f, .y = 1.0f, .z = 0.0f }
#define VEC_UNIT_Z (struct vec) { .x = 0.0f, .y = 0.0f, .z = 1.0f }
#define VEC_ZERO (struct vec) { .x = 0.0f, .y = 0.0f, .z = 0.0f }

struct vec vec_add(struct vec v0, struct vec v1);
struct vec vec_cross(struct vec v0, struct vec v1);
float vec_dot(struct vec v0, struct vec v1);
float vec_len(struct vec v);
float vec_len_sq(struct vec v);
struct vec vec_mul(struct vec v0, struct vec v1);
struct vec vec_negate(struct vec v);
struct vec vec_norm(struct vec v);
struct vec vec_scale(struct vec v, float s);
struct vec vec_set_all(float value);
struct vec vec_sub(struct vec v0, struct vec v1);
struct vec vec_rand_unit();
struct vec vec_rand_on_ss(struct vec n);

#endif // _VEC_H
