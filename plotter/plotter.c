#include "tinyexpr/tinyexpr.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <stdbool.h>

#define WIDTH 900
#define HEIGHT 600

#define GREY 0x181818

#define X_START -10
#define X_END 10
#define X_SCALE WIDTH / (X_END - X_START)
#define Y_START -5
#define Y_END 5
#define Y_SCALE HEIGHT / (Y_END - Y_START)
#define X_STEP 0.1

void draw_at_grid_coordinate(SDL_Surface *psurface, SDL_Rect *prect, Uint32 color)
{
    int x_disp = WIDTH / 2 + (prect->x * X_SCALE);
    int y_disp = HEIGHT / 2 - (prect->y * Y_SCALE);

    SDL_Rect shifted_rect = (SDL_Rect) {x_disp, y_disp, prect->w, prect->h};
    SDL_FillRect(psurface, &shifted_rect, color);
}

void draw_grid(SDL_Surface *psurface)
{

    for(double x = X_START; x < X_END; x+=STEP/100);
    {
        draw_at_grid_coordinate(psurface ,&x_axis, GREY);
        SDL_Rect x_axis;
    }
    x_axis.x = X_START;
    x_axis.y = 0;
    x_axis.w = X_END;
    x_axis.h = 2;
    draw_at_grid_coordinate(psurface ,&x_axis, GREY);

    SDL_Rect y_axis;
    y_axis.x = 0;
    y_axis.y = Y_START;
    y_axis.w = 2;
    y_axis.h = Y_END;
    draw_at_grid_coordinate(psurface ,&y_axis, GREY);
}

void draw_expression(SDL_Surface *psurface, char *expr)
{
    double x;
    int err;

    te_variable vars[] ={{"x", &x}};

    te_expr *pexpr = te_compile(expr, vars,
                                          1, &err);
    if(pexpr)
    {
        for(x = X_START; x< X_END; x+=X_STEP)
        {

        double y = te_eval(pexpr);
        SDL_Rect rect = (SDL_Rect) {x,y,2,2};
        draw_at_grid_coordinate(psurface, &rect, 0xFFFFFF);
        printf("Result:%f\n",y);

        }
    }
    else
    {
        fprintf(stderr, "Error evalutaing expression: %s\n", expr);
        exit(-1);
    }

}

int main(int argc, char* argv[])
{
    if(argc != 2)
    {
        printf("Usage %s <expression>\n", argv[0]);
        return 0;
    }

    char *expr = argv[1];
    printf("Hello plotter\n");
    SDL_Window *pwindow = SDL_CreateWindow("Math Expression Plotter", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    SDL_Surface *psurface = SDL_GetWindowSurface(pwindow);

    draw_grid(psurface);
    draw_expression(psurface, expr);

    SDL_Event event;
    bool app_running = true;
    SDL_UpdateWindowSurface(pwindow);
    while(app_running)
    {
        while (SDL_PollEvent(&event))
        {
            if(event.type == SDL_QUIT)
            {
                app_running = false;
            }
        }
    }

}
