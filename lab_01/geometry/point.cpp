#include "point.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>

#define EPS 1E-7
#define PI 3.14

static exit_t points_arr_size_fread(size_t &size, FILE *file);
static exit_t points_arr_alloc(point_t **points_arr, const size_t size);
static exit_t point_fread(point_t &point, FILE *file);
static double deg_to_rad(const double angle);

point_t point_set(const double x, const double y, const double z)
{
    point_t point = { x, y, z };
    return point;
}

point_t point_init(void)
{
    return point_set(0, 0, 0);
}

exit_t point_div(point_t &point, const double divisor)
{
    exit_t exit_code = OK;
    if (fabs(divisor) < EPS)
        return DIV_BY_ZERO;

    point.x /= divisor;
    point.y /= divisor;
    point.z /= divisor;  
    return exit_code;
}

points_arr_t points_arr_init(void)
{
    points_arr_t points = { NULL, 0 };
    return points;
}

void points_arr_free(points_arr_t &points)
{
    free(points.data);
    points.data = NULL;
    points.size = 0;
}

exit_t points_arr_fread(points_arr_t &points, FILE *file)
{
    exit_t exit_code = OK;
    if (!file)
        return INVALID_FILE;

    exit_code = points_arr_size_fread(points.size, file);
    if (exit_code == OK)
    {
        exit_code = points_arr_alloc(&points.data, points.size);
        for (size_t i = 0; i < points.size && exit_code == OK; i++)
            exit_code = point_fread(points.data[i], file);
        if (exit_code != OK)
            points_arr_free(points);
    }
    return exit_code;
}

point_t *points_arr_get_data(const points_arr_t &points)
{
    return points.data;
}

size_t points_arr_get_size(const points_arr_t &points)
{
    return points.size;
}

void point_rotate(point_t &point, const point_t &center, const angles_t &angles)
{
    point_t neg_center = { -center.x, -center.y, -center.z };
    point_shift(point, neg_center);

    double cx = cos(deg_to_rad(angles.alpha));
    double sx = sin(deg_to_rad(angles.alpha));
    double cy = cos(deg_to_rad(angles.beta));
    double sy = sin(deg_to_rad(angles.beta));
    double cz = cos(deg_to_rad(angles.gamma));
    double sz = sin(deg_to_rad(angles.gamma));

    double x = point.x;
    double y = point.y;
    double z = point.z;

    double x1 = x * cz - y * sz;
    double y1 = x * sz + y * cz;
    double x2 = x1 * cy + z * sy;
    double z2 = -x1 * sy + z * cy;
    
    point.y = y1 * cx - z2 * sx;
    point.z = y1 * sx + z2 * cx;
    point.x = x2;

    point_shift(point, center);
}

void point_shift(point_t &point, const point_t &shift)
{
    point.x += shift.x;
    point.y += shift.y;
    point.z += shift.z;
}

void point_scale(point_t &point, const scales_t &scales)
{
    point.x *= scales.k_x;
    point.y *= scales.k_y;
    point.z *= scales.k_z;
}

static double deg_to_rad(const double angle)
{
    return angle * (PI / 180);
}


static exit_t points_arr_alloc(point_t **points_arr, const size_t size)
{
    exit_t exit_code = OK;
    if (size == 0)
        return INVALID_ARGS;

    *points_arr = (point_t *)malloc(size * sizeof(point_t));
    if (!*points_arr)
        exit_code = ALLOC_ERR;  
    return exit_code;
}

static exit_t point_fread(point_t &point, FILE *file)
{
    exit_t exit_code = OK;
    if (!file)
        return INVALID_FILE;

    point_t tmp_point;
    if (fscanf(file, "%lf %lf %lf", &tmp_point.x, &tmp_point.y, &tmp_point.z) == 3 || feof(file))
        point = tmp_point;
    else
        exit_code = INVALID_FILE_DATA;       
    return exit_code;
}

static exit_t points_arr_size_fread(size_t &size, FILE *file)
{
    exit_t exit_code = OK;
    if (fscanf(file, "%zu", size) != 2 || size == 0)
        exit_code = INVALID_FILE_DATA;
    return exit_code;
}
