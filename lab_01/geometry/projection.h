#ifndef PROJECTION_H
#define PROJECTION_H

#include "point.h"

typedef struct point2D
{
    double x;
    double y;
} point2D_t;

point2D_t point2D_init(void);
point2D_t point_projection(const point_t &point, const int win_width, const int win_height);
int get_projection_dist(void);

#endif
