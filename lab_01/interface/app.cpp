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

static void app_set_color(const app_settings_t &app);
static exit_t app_draw_lines(const edges_arr_t &edges, const points_arr_t &points, SDL_Renderer *renderer, const app_geom_t app_geom);
static void app_draw_line(SDL_Renderer *renderer, const point_t point_a, const point_t point_b, const app_geom_t app_geom);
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

void app_geometry(const app_settings_t &app, app_geom_t &app_geom)
{
    SDL_GetWindowSize(app.window, &app_geom.win_width, &app_geom.win_height);
}

const Uint8 *app_get_keyboard_state(const app_settings_t &app)
{
    return app.keyboard_state;
}

exit_t object_draw(const app_settings_t &app, const object_t &obj)
{
    exit_t exit_code = OK;
        
    app_set_color(app);

    app_geom_t app_geom;
    app_geometry(app, app_geom);

    app_draw_lines(obj.edges, obj.vertices, app.renderer, app_geom);
    return exit_code;
}

static void app_set_color(const app_settings_t &app)
{
    color_t pen_color = app.pen_color;
    SDL_SetRenderDrawColor(app.renderer, pen_color.r, pen_color.g, pen_color.b, pen_color.a);
}

static exit_t app_draw_lines(const edges_arr_t &edges, const points_arr_t &points, SDL_Renderer *renderer, const app_geom_t app_geom)
{
    exit_t exit_code = OK;
    if (!renderer || edges.size == 0 || points.size == 0)
        return INVALID_ARGS;

    for (size_t i = 0; i < edges.size; i++)
    {
        int ind1 = edges_arr_get_data(edges)[i].first_vertex;
        int ind2 = edges_arr_get_data(edges)[i].second_vertex;
        app_draw_line(renderer, points.data[ind1], points.data[ind2], app_geom);
    }
    return exit_code;
}

static void app_draw_line(SDL_Renderer *renderer, const point_t point_a, const point_t point_b, const app_geom_t app_geom)
{
    if (!renderer) 
        return;
    
    line3D_t line3D = { point_a, point_b };
    line2D_t line2D;
    int is_visible = calc_visible_line_projection(line2D, line3D, app_geom.win_width, app_geom.win_height);

    if (is_visible)
        draw_line(renderer, line2D.p_a, line2D.p_b);
}

static void draw_line(SDL_Renderer *renderer, point2D_t point2D_a, point2D_t point2D_b)
{
    SDL_RenderDrawLine(renderer, point2D_a.x, point2D_a.y, point2D_b.x, point2D_b.y);
}