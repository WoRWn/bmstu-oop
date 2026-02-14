#include "app.h"
#include "errors.h"
#include "app_processing.h"

#define APP_TITLE "3D Viewer"
#define APP_WIDTH 1920
#define APP_HEIGHT 1080
#define APP_DELAY 10

int main(int argc, char *argv[])
{
    exit_t exit_code = OK;
    if (argc != 2)
        exit_code = INVALID_APP_ARGS;
    else
    {
        app_settings_t *app = app_init(APP_TITLE, APP_WIDTH, APP_HEIGHT);
        if (!app)
            exit_code = APP_INIT_FAILED;
        else
            exit_code = app_process(*app, APP_DELAY, argv[1]);
    
        app_destroy(&app);
    }
    
    if (exit_code != OK)
        print_errors(exit_code);
    return exit_code;
}
