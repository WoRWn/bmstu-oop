#include "projection.h"

#define PROJECTION_DIST 770
#define EPS 1e-6
#define INFINITY_SCALE (1.0 / EPS)

static point2D_t point_projection(const point_t &point, const int win_width, const int win_height);
static line2D_t fully_visible_line_projection(const line3D_t &line3D, int width, int height);
static line2D_t partly_visible_line_projection(const line3D_t &line3D, int width, int height);

point2D_t point2D_init(void)
{
    point2D_t point2D = { 0, 0 };
    return point2D;
}

line3D_t line_init(void)
{
    return { point_init(), point_init() };
}

int calc_visible_line_projection(line2D_t &line2D, const line3D_t &line3D, int width, int height)
{
    int is_visible = 1;
    int point_a_is_vis = point_is_visible(line3D.p_a, PROJECTION_DIST);
    int point_b_is_vis = point_is_visible(line3D.p_b, PROJECTION_DIST);

    if (point_a_is_vis && point_b_is_vis) 
        line2D = fully_visible_line_projection(line3D, width, height);
    else if (point_a_is_vis != point_b_is_vis)
        line2D = partly_visible_line_projection(line3D, width, height);
    else
        is_visible = 0;
    return is_visible;
}

static line2D_t fully_visible_line_projection(const line3D_t &line3D, int width, int height)
{
    point2D_t point2D_a = point_projection(line3D.p_a, width, height);
    point2D_t point2D_b = point_projection(line3D.p_b, width, height);
    return { point2D_a, point2D_b };
}

static line2D_t partly_visible_line_projection(const line3D_t &line3D, int width, int height)
{
    int point_a_is_vis = point_is_visible(line3D.p_a, PROJECTION_DIST);
    point_t visible_point = (point_a_is_vis) ? line3D.p_a : line3D.p_b;
    point_t hidden_point = (point_a_is_vis) ? line3D.p_b : line3D.p_a;
    double t = (PROJECTION_DIST - visible_point.x) / (hidden_point.x - visible_point.x);
    
    point_t clipped_point;
    clipped_point.x = PROJECTION_DIST;
    clipped_point.y = visible_point.y + t * (hidden_point.y - visible_point.y);
    clipped_point.z = visible_point.z + t * (hidden_point.z - visible_point.z);

    line3D_t new_line3D = { visible_point, clipped_point };
    line2D_t line2D = fully_visible_line_projection(new_line3D, width, height);
    return line2D;
}

static point2D_t point_projection(const point_t &point, const int win_width, const int win_height)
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
