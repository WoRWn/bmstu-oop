#include "app_processing.h"
#include "actions.h"
#include "app_keys.h"
#include "action_types.h"

#define ROTATE_ANGLE 2
#define SCALE_STEP 1.01
#define SHIFT_STEP 2

static exit_t app_load_action(const app_settings_t &app, const char *filename);
static exit_t app_draw_action(const app_settings_t &app);
static exit_t app_rotate_action(const app_settings_t &app, const angles_t angles);
static exit_t app_shift_action(const app_settings_t &app, const point_t shifts);
static exit_t app_scale_action(const app_settings_t &app, const scales_t scales);
static exit_t app_destroy_action(const app_settings_t &app);
static exit_t app_update_action(const app_settings_t &app);
static angles_t app_rotation_keys(const Uint8 *keys);
static scales_t app_scaling_keys(const Uint8 *keys);
static point_t app_shifting_keys(const Uint8 *keys);
static int is_rotating(const angles_t angles);
static int is_scaling(const scales_t scales);
static int is_shifting(const point_t shifts);

exit_t app_process(const app_settings_t &app, const int delay_ms, const char *filename)
{
    exit_t exit_code = OK;
    if (!filename || delay_ms < 0)
        return INVALID_ARGS;

    exit_code = app_load_action(app, filename);

    if (exit_code == OK)
        exit_code = app_draw_action(app);

    while (exit_code == OK && app_is_running())
    {
        app_win_clear(app);
        exit_code = app_update_action(app);
        if (exit_code == OK)
        {
            exit_code = app_draw_action(app);

            if (exit_code == OK)
            {
                app_win_present(app);
                app_delay(delay_ms);
            }
        }
    }
    
    app_destroy_action(app);
    return exit_code;
}

static exit_t app_load_action(const app_settings_t &app, const char *filename)
{
    if (!filename)
        return INVALID_ARGS;

    actions_data_t data = action_init(app, LOAD);
    data.filename = filename;
    return actions_process(data);
}

static exit_t app_draw_action(const app_settings_t &app)
{
    actions_data_t data = action_init(app, DRAW);
    return actions_process(data);
}

static exit_t app_rotate_action(const app_settings_t &app, const angles_t angles)
{
    actions_data_t data = action_init(app, ROTATE);
    data.angles = angles;
    return actions_process(data);
}

static exit_t app_shift_action(const app_settings_t &app, const point_t shifts)
{
    actions_data_t data = action_init(app, SHIFT);
    data.shifts = shifts;
    return actions_process(data);
}

static exit_t app_scale_action(const app_settings_t &app, const scales_t scales)
{
    actions_data_t data = action_init(app, SCALE);
    data.scales = scales;
    return actions_process(data);
}

static exit_t app_destroy_action(const app_settings_t &app)
{
    actions_data_t data = action_init(app, DESTROY);
    return actions_process(data);
}

static exit_t app_update_action(const app_settings_t &app)
{
    exit_t exit_code = OK;

    scales_t scales = app_scaling_keys(app_get_keyboard_state(app));
    if (is_scaling(scales))
        exit_code = app_scale_action(app, scales);

    if (exit_code == OK)
    {
        angles_t angles = app_rotation_keys(app_get_keyboard_state(app));
        if (is_rotating(angles))
            exit_code = app_rotate_action(app, angles);
    }

    if (exit_code == OK)
    {
        point_t shifts = app_shifting_keys(app_get_keyboard_state(app));
        if (is_shifting(shifts))
            exit_code = app_shift_action(app, shifts);
    }
    return exit_code;
}

static angles_t app_rotation_keys(const Uint8 *keys)
{
    angles_t angles = angles_init();
    if (keys[KEY_ROTATE_OX_FORWARD])
        angles.alpha += ROTATE_ANGLE;
    if (keys[KEY_ROTATE_OX_BACK])
        angles.alpha -= ROTATE_ANGLE;
    if (keys[KEY_ROTATE_OY_FORWARD])
        angles.beta += ROTATE_ANGLE;
    if (keys[KEY_ROTATE_OY_BACK])
        angles.beta -= ROTATE_ANGLE;
    if (keys[KEY_ROTATE_OZ_FORWARD])
        angles.gamma += ROTATE_ANGLE;
    if (keys[KEY_ROTATE_OZ_BACK])
        angles.gamma -= ROTATE_ANGLE;
    return angles;
}

static scales_t app_scaling_keys(const Uint8 *keys)
{
    scales_t scales = scales_init();
    if (keys[KEY_SCALE_ZOOM_IN])
    {
        scales.k_x *= SCALE_STEP;
        scales.k_y *= SCALE_STEP;
        scales.k_z *= SCALE_STEP;

    }
    if (keys[KEY_SCALE_ZOOM_OUT])
    {
        scales.k_x /= SCALE_STEP;
        scales.k_y /= SCALE_STEP;
        scales.k_z /= SCALE_STEP;
    }
    return scales;   
}

static point_t app_shifting_keys(const Uint8 *keys)
{
    point_t shifts = point_init();
    if (keys[KEY_SHIFT_OX_FORWARD])
        shifts.x += SHIFT_STEP;
    if (keys[KEY_SHIFT_OX_BACK])
        shifts.x -= SHIFT_STEP;
    if (keys[KEY_SHIFT_OY_FORWARD])
        shifts.y += SHIFT_STEP;
    if (keys[KEY_SHIFT_OY_BACK])
        shifts.y -= SHIFT_STEP;
    if (keys[KEY_SHIFT_OZ_FORWARD])
        shifts.z += SHIFT_STEP;
    if (keys[KEY_SHIFT_OZ_BACK])
        shifts.z -= SHIFT_STEP;
    return shifts;
}

static int is_rotating(const angles_t angles)
{
    return angles.alpha != 0 || angles.beta != 0 || angles.gamma != 0;
}

static int is_scaling(const scales_t scales)
{
    return scales.k_x != 1 || scales.k_y != 1 || scales.k_z != 1;
}

static int is_shifting(const point_t shifts)
{
    return shifts.x != 0 || shifts.y != 0 || shifts.z != 0;
}
