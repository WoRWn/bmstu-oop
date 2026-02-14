#include <cstdio>
#include <cstdlib>
#include "edge.h"

static exit_t edges_arr_alloc(edge_t *&edges_arr, size_t size);
static exit_t edge_fread(edge_t &edge, FILE *file);

edge_t edge_set(size_t edge_a_ind, size_t edge_b_ind)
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

void edges_arr_free(edges_arr_t &edge)
{
    free(edge.data);
    edge.data = NULL;
    edge.size = 0;
}

exit_t edges_arr_fread(edges_arr_t &edges, FILE *file)
{
    exit_t exit_code = OK;
    if (!file)
        exit_code = INVALID_FILE;
    else
    {
        if (fscanf(file, "%zu", &edges.size) != 1 || edges.size == 0)
            exit_code = INVALID_FILE_DATA;
        else
            exit_code = edges_arr_alloc(edges.data, edges.size);

        if (exit_code == OK)
            for (size_t i = 0; i < edges.size && exit_code == OK; i++)
                exit_code = edge_fread(edges.data[i], file);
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

static exit_t edges_arr_alloc(edge_t *&edges_arr, size_t size)
{
    exit_t exit_code = OK;
    if (size == 0)
        exit_code = INVALID_ARGS;
    else
    {
        edges_arr = (edge_t *)malloc(size * sizeof(edge_t));
        if (!edges_arr)
            exit_code = ALLOC_ERR;
    }
    return exit_code;
}

static exit_t edge_fread(edge_t &edge, FILE *file)
{
    exit_t exit_code = OK;
    if (!file)
        exit_code = INVALID_FILE;
    else
    {
        edge_t tmp_edge;
        if (fscanf(file, "%zu %zu", &tmp_edge.first_vertex, &tmp_edge.second_vertex) == 2 || feof(file))
            edge = tmp_edge;
        else
            exit_code = INVALID_FILE_DATA;
    }       
    return exit_code;
}
