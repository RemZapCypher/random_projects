#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <stdbool.h>

#define WIDTH 900
#define HEIGHT 600
#define TARGET_FPS 60

void draw_circle(SDL_Surface *psurface, int x_center, int y_center, int radius, Uint32 color)
{
    for(int i = 0; i <
}

int main() {

    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *pwindow = SDL_CreateWindow("Ultra Paint", SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WIDTH, HEIGHT, 0);
    SDL_Surface *psurface = SDL_GetWindowSurface(pwindow);


    float delay_millis = (1.0 / TARGET_FPS) * 1000;
    bool done = false;
    bool draw = false;
    int x,y;

    while (!done) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    done = true;
                    break;
                case SDL_MOUSEMOTION:
                    draw = true;
                    x = event.motion.x;
                    y = event.motion.y;
                    break;
            }
        }
        if (draw)
        {
            draw_circle(psurface,x,y,color);
            SDL_Rect rect = {x,y,100,100};
            SDL_FillRect(psurface, &rect, 0xFFFFFF);
            SDL_UpdateWindowSurface(pwindow);
        }

        SDL_Delay(delay_millis);
    }

    return 0;
}
