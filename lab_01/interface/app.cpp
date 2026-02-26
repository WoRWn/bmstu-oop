#include "app.h"
#include "errors.h"
#include "color.h"
#include <cstdlib>
#include "object.h"
#include "color.h"
#include "projection.h"

struct app_settings
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    const Uint8 *keyboard_state;
    color_t pen_color;
    color_t bg_color;
};

struct app_geom
{
    int win_width;
    int win_height;
};

static void app_set_color(SDL_Renderer *renderer, const color_t &pen_color);
static exit_t app_draw_lines(const edges_arr_t &edges, const points_arr_t &points, SDL_Renderer *renderer, const app_geom_t app_geom);
static void app_draw_line(SDL_Renderer *renderer, const line3D_t &line3D, const app_geom_t app_geom);
static void draw_line(SDL_Renderer *renderer, point2D_t point2D_a, point2D_t point2D_b);

app_settings_t *app_init(const char *title, const int width, const int height)
{
    if (!title || SDL_Init(SDL_INIT_VIDEO) < 0)
        return NULL;

    app_settings_t *app = (app_settings_t *) malloc(sizeof(app_settings_t));
    if (app)
    {
        app->window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN);
        if (app->window)
            app->renderer = SDL_CreateRenderer(app->window, -1, SDL_RENDERER_ACCELERATED);
    }
    
    if (app && (!app->window || !app->renderer))
    {
        if (app->window)
            SDL_DestroyWindow(app->window);

        free(app);
        app =  NULL;
        SDL_Quit();
    }

    if (app)
    {
        app->keyboard_state = SDL_GetKeyboardState(NULL);
        app->pen_color = PEN_COLOR;
        app->bg_color = BG_COLOR;
    }
    return app;
}

void app_destroy(app_settings_t **app)
{
    if (!app)
        return;

    if ((*app)->renderer)
    {
        SDL_DestroyRenderer((*app)->renderer);
        (*app)->renderer = NULL;
    }
        
    if ((*app)->window)
    {
        SDL_DestroyWindow((*app)->window);
        (*app)->window = NULL;
    }

    free(*app);
    *app = NULL;
    SDL_Quit();
}

void app_delay(const int delay_ms)
{
    SDL_Delay(delay_ms);
}

void app_win_clear(const app_settings_t &app)
{
    SDL_SetRenderDrawColor(app.renderer, app.bg_color.r, app.bg_color.g, app.bg_color.b, app.bg_color.a);
    SDL_RenderClear(app.renderer);
}

void app_win_present(const app_settings_t &app)
{
    SDL_RenderPresent(app.renderer);
}

int app_is_running(void)
{
    int is_running = 1;
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
            is_running = 0;
    }
    return is_running;
}

void app_geometry(SDL_Window *window, app_geom_t &app_geom)
{
    if (!window)
        return;
    SDL_GetWindowSize(window, &app_geom.win_width, &app_geom.win_height);
}

const Uint8 *app_get_keyboard_state(const app_settings_t &app)
{
    return app.keyboard_state;
}

exit_t object_draw(const app_settings_t &app, const object_t &obj)
{
    exit_t exit_code = OK;
        
    app_set_color(app.renderer, app.pen_color);

    app_geom_t app_geom;
    app_geometry(app.window, app_geom);

    app_draw_lines(obj.edges, obj.vertices, app.renderer, app_geom);
    return exit_code;
}

static void app_set_color(SDL_Renderer *renderer, const color_t &pen_color)
{
    if (!renderer)
        return;

    SDL_SetRenderDrawColor(renderer, pen_color.r, pen_color.g, pen_color.b, pen_color.a);
}

static exit_t app_draw_lines(const edges_arr_t &edges, const points_arr_t &points, SDL_Renderer *renderer, const app_geom_t app_geom)
{
    exit_t exit_code = OK;
    if (!renderer)
        return INVALID_ARGS;

    for (size_t i = 0; exit_code == OK && i < edges.size; i++)
    {
        line3D_t line = line_init();
        exit_code = edge_get_points(line, edges.data[i], points);
        if (exit_code == OK)
            app_draw_line(renderer, line, app_geom);
    }
    return exit_code;
}   

static void app_draw_line(SDL_Renderer *renderer, const line3D_t &line3D, const app_geom_t app_geom)
{
    if (!renderer) 
        return;
    
    line2D_t line2D;
    int is_visible = calc_visible_line_projection(line2D, line3D, app_geom.win_width, app_geom.win_height);

    if (is_visible)
        draw_line(renderer, line2D.p_a, line2D.p_b);
}

static void draw_line(SDL_Renderer *renderer, point2D_t point2D_a, point2D_t point2D_b)
{
    SDL_RenderDrawLine(renderer, point2D_a.x, point2D_a.y, point2D_b.x, point2D_b.y);
}
