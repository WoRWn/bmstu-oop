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

static void app_draw_line(SDL_Renderer *renderer, const point_t point_a, const point_t point_b, const app_geom_t app_geom);
static int point_is_visible(const point_t point, const int projection_dist);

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
    size_t points_cnt = points_arr_get_size(obj.vertices);
    size_t edges_cnt = edges_arr_get_size(obj.edges);

    if (points_cnt == 0 || edges_cnt == 0)
        return INVALID_ARGS;
    
    point_t *vertices = points_arr_get_data(obj.vertices);
    edge_t *edges = edges_arr_get_data(obj.edges);
    
    color_t pen_color = app.pen_color;
    SDL_SetRenderDrawColor(app.renderer, pen_color.r, pen_color.g, pen_color.b, pen_color.a);

    app_geom_t app_geom;
    app_geometry(app, app_geom);

    for (size_t i = 0; i < edges_cnt; i++)
    {
        int ind1 = edges[i].first_vertex;
        int ind2 = edges[i].second_vertex;
        app_draw_line(app.renderer, vertices[ind1], vertices[ind2], app_geom);
    }
    return exit_code;
}

static void app_draw_line(SDL_Renderer *renderer, const point_t point_a, const point_t point_b, const app_geom_t app_geom)
{
    if (!renderer) 
        return;
    
    int width = app_geom.win_width;
    int height = app_geom.win_height;
    
    int projection_dist = get_projection_dist();
    int point_a_is_vis = point_is_visible(point_a, projection_dist);
    int point_b_is_vis = point_is_visible(point_b, projection_dist);

    point2D_t point2D_a = point2D_init();
    point2D_t point2D_b = point2D_init();
    if (point_a_is_vis && point_b_is_vis) 
    {
        point2D_a = point_projection(point_a, width, height);
        point2D_b = point_projection(point_b, width, height);
    }
    else if (point_a_is_vis != point_b_is_vis)
    {
        point_t visible_point = (point_a_is_vis) ? point_a : point_b;
        point_t hidden_point = (point_a_is_vis) ? point_b : point_a;
        double t = (projection_dist - visible_point.x) / (hidden_point.x - visible_point.x);
        
        point_t clipped_point;
        clipped_point.x = projection_dist;
        clipped_point.y = visible_point.y + t * (hidden_point.y - visible_point.y);
        clipped_point.z = visible_point.z + t * (hidden_point.z - visible_point.z);
    
        point2D_a = point_projection(visible_point, width, height);
        point2D_b = point_projection(clipped_point, width, height);
    }

    if (point_a_is_vis || point_b_is_vis)
        SDL_RenderDrawLine(renderer, (int)point2D_a.x, (int)point2D_a.y, (int)point2D_b.x, (int)point2D_b.y);
}

static int point_is_visible(const point_t point, const int projection_dist)
{
    return point.x < projection_dist;
}
