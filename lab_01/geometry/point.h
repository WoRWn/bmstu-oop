#ifndef POINT_H
#define POINT_H

#include <cstdio>
#include "errors.h"
#include "action_types.h"

typedef struct point
{
    double x;
    double y;
    double z;
} point_t;

typedef struct points
{
    point_t *data;
    size_t size;
} points_arr_t;

point_t point_init(void);
point_t point_set(const double x, const double y, const double z);
exit_t point_div(point_t &point, const double divisor);
points_arr_t points_arr_init(void);
void points_arr_free(point_t *points_data);
exit_t points_arr_fread(points_arr_t &points, FILE *file);
void point_rotate(point_t &point, const point_t &center, const angles_t &angles);
void point_scale(point_t &point, const scales_t &scales);
void point_shift(point_t &point, const point_t &shift);
point_t *points_arr_get_data(const points_arr_t &points);
size_t points_arr_get_size(const points_arr_t &points);
int point_is_visible(const point_t point, const int projection_dist);

#endif
