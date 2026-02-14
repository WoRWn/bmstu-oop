#ifndef APP_H
#define APP_H

#include <SDL2/SDL.h>
#include "object.h"

typedef struct app_settings app_settings_t;

app_settings_t *app_init(const char *title, int width, int height);
void app_destroy(app_settings_t **app);
void app_delay(int delay_ms);
void app_win_clear(app_settings_t &app);
void app_win_present(app_settings_t &app);
int app_is_running(void);
void app_geometry(const app_settings_t &app, int &width, int &height);
const Uint8 *app_get_keyboard_state(const app_settings_t &app);
exit_t object_draw(const app_settings_t &app, const object_t &obj);

#endif
