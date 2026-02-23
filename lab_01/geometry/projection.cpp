#include "projection.h"

#define PROJECTION_DIST 770
#define EPS 1e-6
#define INFINITY_SCALE (1.0 / EPS)

point2D_t point2D_init(void)
{
    point2D_t point2D = { 0, 0 };
    return point2D;
}

point2D_t point_projection(const point_t &point, const int win_width, const int win_height)
{  
    point2D_t point2D = point2D_init();
    double distance = PROJECTION_DIST - point.x;
    double scale;
    if (distance < EPS)
        scale = INFINITY_SCALE;
    else
        scale = PROJECTION_DIST / distance;
    double x = win_width / 2 + (point.y * scale);    
    double y = win_height / 2 - (point.z * scale);
    point2D = { x, y };
    return point2D;
}

int get_projection_dist(void)
{
    return PROJECTION_DIST;
}
