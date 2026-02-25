#ifndef EDGE_H
#define EDGE_H

#include <cstdio>
#include "errors.h"

typedef struct edge
{
    size_t first_vertex;
    size_t second_vertex;
} edge_t;

typedef struct edges
{
    edge_t *data;
    size_t size;
} edges_arr_t;

edge_t edge_set(size_t edge_a_ind, size_t const edge_b_ind);
edge_t edge_init(void);
edges_arr_t edges_arr_init(void);
void edges_arr_free(edge_t *edges_data);
exit_t edges_arr_fread(edges_arr_t &edges, FILE *file);
edge_t *edges_arr_get_data(const edges_arr_t &edges);
size_t edges_arr_get_size(const edges_arr_t &edges);

#endif
