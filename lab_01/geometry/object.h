#ifndef OBJECT_H
#define OBJECT_H

#include <cstdio>
#include "point.h"
#include "edge.h"
#include "action_types.h"

typedef struct object
{
    points_arr_t vertices;
    edges_arr_t edges;
} object_t;

object_t object_init(void);
void object_free(object_t &obj);
exit_t object_load(object_t &obj, const char *filename);
exit_t object_rotate(object_t &obj, const point_t &center, const angles_t &angles);
exit_t object_shift(object_t &obj, const point_t &shifts);
exit_t object_scale(object_t &obj, const scales_t &scales);
exit_t object_center(const object_t &obj, point_t &center);

#endif
