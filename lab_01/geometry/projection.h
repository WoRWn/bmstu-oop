#ifndef PROJECTION_H
#define PROJECTION_H

#include "point.h"

typedef struct point2D
{
    double x;
    double y;
} point2D_t;

typedef struct line3D
{
    point_t p_a;
    point_t p_b;
} line3D_t;

typedef struct line2D
{
    point2D_t p_a;
    point2D_t p_b;
} line2D_t;

point2D_t point2D_init(void);
line3D_t line_init(void);
int calc_visible_line_projection(line2D_t &line2D, const line3D_t &line3D, int width, int height);

#endif
