#include "object.h"

static exit_t object_fread(object_t &obj, FILE *file);
static exit_t object_transfer(object_t dst, const object_t &src);

static int object_check_edges(const points_arr_t &points, const edges_arr_t &edges);
static int object_check_edge(const edge_t &edge, const size_t points_cnt);

object_t object_init(void)
{
    object_t obj = { points_arr_init(), edges_arr_init() };
    return obj;
}

void object_free(object_t &obj)
{
    points_arr_free(points_arr_get_data(obj.vertices));
    edges_arr_free(edges_arr_get_data(obj.edges));
}

exit_t object_load(object_t &obj, const char *filename)
{
    exit_t exit_code = OK;
    if (!filename)
        return INVALID_ARGS;

    FILE *file = fopen(filename, "rt");
    if (!file)
        exit_code = INVALID_FILE;
    else
    {
        object_t new_obj = object_init();
        exit_code = object_fread(new_obj, file);
        fclose(file);

        if (exit_code == OK)
        {
            exit_code = object_is_valid(new_obj);
            if (exit_code == OK)
                exit_code = object_transfer(obj, new_obj);
            else
                object_free(new_obj);
        }  
    }
    return exit_code;
}

exit_t object_rotate(object_t &obj, const angles_t &angles)
{
    exit_t exit_code = OK;
    if (!points_arr_get_data(obj.vertices) || !edges_arr_get_data(obj.edges))
        return INVALID_ARGS;

    point_t center = point_init();
    exit_code = object_center(center, obj);
    if (exit_code == OK)
        for (size_t i = 0; i < points_arr_get_size(obj.vertices); i++)
            point_rotate(points_arr_get_data(obj.vertices)[i], center, angles);
    return exit_code;
}

exit_t object_shift(object_t &obj, const point_t &shifts)
{
    exit_t exit_code = OK;
    if (!points_arr_get_data(obj.vertices) || !edges_arr_get_data(obj.edges))
        return INVALID_ARGS;

    for (size_t i = 0; i < points_arr_get_size(obj.vertices); i++)
        point_shift(points_arr_get_data(obj.vertices)[i], shifts);
    return exit_code;
}

exit_t object_scale(object_t &obj, const scales_t &scales)
{
    exit_t exit_code = OK;
    if (!points_arr_get_data(obj.vertices) || !edges_arr_get_data(obj.edges))
        return INVALID_ARGS;

    for (size_t i = 0; i < points_arr_get_size(obj.vertices); i++)
        point_scale(points_arr_get_data(obj.vertices)[i], scales);
    return exit_code;
}

exit_t object_center(point_t &center, const object_t &obj)
{
    exit_t exit_code = OK;
    if (points_arr_get_size(obj.vertices) == 0)
        return INVALID_ARGS;

    for (size_t i = 0; i < points_arr_get_size(obj.vertices); i++)
        point_shift(center, points_arr_get_data(obj.vertices)[i]);
    exit_code = point_div(center, points_arr_get_size(obj.vertices));
    return exit_code;
}  

static exit_t object_fread(object_t &obj, FILE *file)
{
    exit_t exit_code = OK;
    if (!file)
        return INVALID_FILE;

    exit_code = points_arr_fread(obj.vertices, file);
    if (exit_code == OK)
    {
        exit_code = edges_arr_fread(obj.edges, file);
        if (exit_code != OK)
            points_arr_free(points_arr_get_data(obj.vertices));
    }
    return exit_code;
}

static exit_t object_transfer(object_t dst, const object_t &src)
{
    dst = src;
    return OK;
}

static exit_t object_is_valid(const object_t &obj)
{
    exit_t exit_code = OK;
    if (!object_check_edges(obj.vertices, obj.edges))
        exit_code = INVALID_OBJECT_EDGES;
    return exit_code;
}

static int object_check_edges(const points_arr_t &points, const edges_arr_t &edges)
{
    int edges_is_valid = 1;
    for (size_t i = 0; i < edges.size && edges_is_valid; i++)
        edges_is_valid = object_check_edge(edges.data[i], points.size);
    return edges_is_valid;
}

static int object_check_edge(const edge_t &edge, const size_t points_cnt)
{
    return edge.first_vertex < points_cnt && edge.second_vertex < points_cnt;
}