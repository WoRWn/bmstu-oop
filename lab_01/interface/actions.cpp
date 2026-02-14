#include "actions.h"

exit_t actions_process(actions_data_t data)
{
    exit_t exit_code = OK;
    static object_t obj = object_init();

    switch (data.action)
    {
        case LOAD:
            exit_code = object_load(obj, data.filename);
            break;
        case DRAW:
            object_draw(data.app, obj);
            break;
        case ROTATE:
        {
            point_t center = point_init();
            exit_code = object_center(obj, center);
            if (exit_code == OK)
                object_rotate(obj, center, data.angles);
            break;
        }
        case SHIFT:
            object_shift(obj, data.shifts);
            break;
        case SCALE:
            object_scale(obj, data.scales);
            break;
        case DESTROY:
            object_free(obj);
            break;
        default:
            exit_code = INVALID_ACTION;
            break;
    }
    return exit_code;
}

actions_data_t action_init(const app_settings_t &app, action_t action)
{
    actions_data_t data = { .action = action, .app = app, {} };
    return data;
}
