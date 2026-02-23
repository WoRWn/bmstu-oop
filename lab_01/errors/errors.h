#ifndef ERRORS_H
#define ERRORS_H

typedef enum
{
    OK,
    INVALID_APP_ARGS,
    DIV_BY_ZERO,
    INVALID_FILE,
    INVALID_FILE_DATA,
    ALLOC_ERR,
    INVALID_ARGS,
    APP_INIT_FAILED,
    INVALID_ACTION,
    INVALID_OBJECT_EDGES
} exit_t;

void print_errors(exit_t exit_code);

#endif
 