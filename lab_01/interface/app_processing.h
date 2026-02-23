#ifndef APP_PROCESSING_H
#define APP_PROCESSING_H

#include "app.h"
#include "errors.h"

exit_t app_process(const app_settings_t &app, const int delay_ms, const char *filename);

#endif
