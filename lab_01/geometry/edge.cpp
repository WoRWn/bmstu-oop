#include <cstdio>
#include <cstdlib>
#include "edge.h"
#include <cstring>
#include "point.h"

static exit_t edges_arr_alloc(edge_t **edges_arr, const size_t size);
static exit_t edge_fread(edge_t &edge, FILE *file);
static exit_t edges_arr_size_fread(size_t &size, FILE *file);
static int check_edge_vertex(size_t index, size_t points_cnt);

edge_t edge_set(size_t edge_a_ind, const size_t edge_b_ind)
{
    edge_t edge = { edge_a_ind, edge_b_ind };
    return edge;
}

edge_t edge_init(void)
{
    return edge_set(0, 0);
}

edges_arr_t edges_arr_init(void)
{
    edges_arr_t edges = { NULL, 0 };
    return edges;
}

void edges_arr_free(edge_t *edges_data)
{
    free(edges_data);
}

exit_t edges_arr_fread(edges_arr_t &edges, FILE *file)
{
    exit_t exit_code = OK;
    if (!file)
        return INVALID_FILE;

    exit_code = edges_arr_size_fread(edges.size, file);
    if (exit_code == OK)
    {
        exit_code = edges_arr_alloc(&edges.data, edges.size);
        for (size_t i = 0; exit_code == OK && i < edges.size; i++)
            exit_code = edge_fread(edges.data[i], file);
        if (exit_code != OK)
            edges_arr_free(edges.data);
    }
    return exit_code;
}

edge_t *edges_arr_get_data(const edges_arr_t &edges)
{
    return edges.data;
}

size_t edges_arr_get_size(const edges_arr_t &edges)
{
    return edges.size;
}

exit_t edge_get_points(line3D_t &line, const edge_t &edge, const points_arr_t &points)
{
    exit_t exit_code = OK;
    if (!check_edge_vertex(edge.first_vertex, points.size) || !check_edge_vertex(edge.second_vertex, points.size))
        return INVALID_OBJECT_EDGES;
    
    line.p_a = points.data[edge.first_vertex];
    line.p_b = points.data[edge.second_vertex];
    return exit_code;
}

int check_edge(const edge_t &edge, const size_t points_cnt)
{
    return check_edge_vertex(edge.first_vertex, points_cnt) && check_edge_vertex(edge.second_vertex, points_cnt);
}

static int check_edge_vertex(size_t index, size_t points_cnt)
{
    return index < points_cnt;
}

static exit_t edges_arr_alloc(edge_t **edges_arr, const size_t size)
{
    exit_t exit_code = OK;
    if (size == 0)
        return INVALID_ARGS;

    *edges_arr = (edge_t *)malloc(size * sizeof(edge_t));
    if (!*edges_arr)
        exit_code = ALLOC_ERR;
    return exit_code;
}

static exit_t edge_fread(edge_t &edge, FILE *file)
{
    exit_t exit_code = OK;
    if (!file)
        return INVALID_FILE;

    edge_t tmp_edge;
    if (fscanf(file, "%zu %zu", &tmp_edge.first_vertex, &tmp_edge.second_vertex) == 2 || feof(file))
        edge = tmp_edge;
    else
        exit_code = INVALID_FILE_DATA;    
    return exit_code;
}

static exit_t edges_arr_size_fread(size_t &size, FILE *file)
{
    exit_t exit_code = OK;
    if (fscanf(file, "%zu", &size) != 1 || size == 0)
        exit_code = INVALID_FILE_DATA;
    return exit_code;
}