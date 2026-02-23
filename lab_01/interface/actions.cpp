#include "actions.h"

exit_t actions_process(const actions_data_t actions_data)
{
    exit_t exit_code = OK;
    static object_t obj = object_init();

    switch (actions_data.action)
    {
        case LOAD:
            exit_code = object_load(obj, actions_data.filename);
            break;
        case DRAW:
            exit_code = object_draw(actions_data.app, obj);
            break;
        case ROTATE:
            exit_code = object_rotate(obj, actions_data.angles);
            break;
        case SHIFT:
            exit_code = object_shift(obj, actions_data.shifts);
            break;
        case SCALE:
            exit_code = object_scale(obj, actions_data.scales);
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

actions_data_t action_init(const app_settings_t &app, const action_t action)
{
    actions_data_t data = { .action = action, .app = app, {} };
    return data;
}
