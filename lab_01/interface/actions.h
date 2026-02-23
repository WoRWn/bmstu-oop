#ifndef ACTIONS_H
#define ACTIONS_H

#include "errors.h"
#include "object.h"
#include "app.h"

typedef enum
{
    LOAD,
    DRAW,
    ROTATE,
    SHIFT, 
    SCALE,
    DESTROY
} action_t;

typedef struct actions_data
{
    action_t action;
    const app_settings_t &app;
    union 
    {
        const char *filename;
        angles_t angles;
        scales_t scales;
        point_t shifts;
    };
    
} actions_data_t;

exit_t actions_process(const actions_data_t actions_data);
actions_data_t action_init(const app_settings_t &app, const action_t action);

#endif