#include "object.h"

static exit_t object_fread(object_t &obj, FILE *file);

object_t object_init(void)
{
    object_t obj = { points_arr_init(), edges_arr_init() };
    return obj;
}

void object_free(object_t &obj)
{
    points_arr_free(obj.vertices);
    edges_arr_free(obj.edges);
}

exit_t object_load(object_t &obj, const char *filename)
{
    exit_t exit_code = OK;
    if (!filename)
        exit_code = INVALID_ARGS;
    else
    {
        FILE *file = fopen(filename, "rt");
        if (!file)
            exit_code = INVALID_FILE;
        else
            exit_code = object_fread(obj, file);
        if (file)
            fclose(file);
    }
    return exit_code;
}

exit_t object_rotate(object_t &obj, const point_t &center, const angles_t &angles)
{
    exit_t exit_code = OK;
    if (!points_arr_get_data(obj.vertices) || !edges_arr_get_data(obj.edges))
        exit_code = INVALID_ARGS;
    else
        for (size_t i = 0; i < points_arr_get_size(obj.vertices); i++)
            point_rotate(points_arr_get_data(obj.vertices)[i], center, angles);
    return exit_code;
}

exit_t object_shift(object_t &obj, const point_t &shifts)
{
    exit_t exit_code = OK;
    if (!points_arr_get_data(obj.vertices) || !edges_arr_get_data(obj.edges))
        exit_code = INVALID_ARGS;
    else
        for (size_t i = 0; i < points_arr_get_size(obj.vertices); i++)
            point_shift(points_arr_get_data(obj.vertices)[i], shifts);
    return exit_code;
}

exit_t object_scale(object_t &obj, const scales_t &scales)
{
    exit_t exit_code = OK;
    if (!points_arr_get_data(obj.vertices) || !edges_arr_get_data(obj.edges))
        exit_code = INVALID_ARGS;
    else
        for (size_t i = 0; i < points_arr_get_size(obj.vertices); i++)
            point_scale(points_arr_get_data(obj.vertices)[i], scales);
    return exit_code;
}

exit_t object_center(const object_t &obj, point_t &center)
{
    exit_t exit_code = OK;
    if (points_arr_get_size(obj.vertices) == 0)
        exit_code = INVALID_ARGS;
    else
    {
        for (size_t i = 0; i < points_arr_get_size(obj.vertices); i++)
            point_shift(center, points_arr_get_data(obj.vertices)[i]);
        exit_code = point_div(center, points_arr_get_size(obj.vertices));
    }
    return exit_code;
}  

static exit_t object_fread(object_t &obj, FILE *file)
{
    exit_t exit_code = OK;
    if (!file)
        exit_code = INVALID_FILE;
    else
    {
        exit_code = points_arr_fread(obj.vertices, file);
        if (exit_code != OK)
            points_arr_free(obj.vertices);
        else
        {
            exit_code = edges_arr_fread(obj.edges, file);
            if (exit_code != OK)
                edges_arr_free(obj.edges);
        }
    }
    return exit_code;
}
