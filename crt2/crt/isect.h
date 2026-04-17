#ifndef _ISECT_H
#define _ISECT_H

struct isect
{
    int sphere_index;
    float distance;
};

#define ISECT_NULL_IDX -1
#define ISECT_NULL_DIST FLT_MAX
#define ISECT_NULL                          \
    {                                       \
        .sphere_index = ISECT_NULL_IDX,     \
        .distance = ISECT_NULL_DIST         \
    }

#endif // _ISECT_H
