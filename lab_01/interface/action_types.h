#ifndef ACTION_TYPES_H
#define ACTION_TYPES_H

typedef struct angles
{
    double alpha;
    double beta;
    double gamma;
} angles_t;

typedef struct scales
{
    double k_x;
    double k_y;
    double k_z;
} scales_t;

angles_t angles_init(void);
scales_t scales_init(void);

#endif
