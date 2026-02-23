#ifndef APP_H
#define APP_H

#include <SDL2/SDL.h>
#include "object.h"

typedef struct app_settings app_settings_t;
typedef struct app_geom app_geom_t;

app_settings_t *app_init(const char *title, const int width, const int height);
void app_destroy(app_settings_t **app);
void app_delay(const int delay_ms);
void app_win_clear(const app_settings_t &app);
void app_win_present(const app_settings_t &app);
int app_is_running(void);
void app_geometry(const app_settings_t &app, app_geom_t &app_geom);
const Uint8 *app_get_keyboard_state(const app_settings_t &app);
exit_t object_draw(const app_settings_t &app, const object_t &obj);

#endif
