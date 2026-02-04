#include<stdio.h>
#include<stdlib.h>
#include<SDL2/SDL.h>

int main()
{
    FILE *pin = stdin;
    char *premove = calloc(1000, sizeof(char));
    char *pdimentions = calloc(1000, sizeof(char));

    // get first line specifier (p3 or p6)
    fgets(premove, 1000, pin); 
    // get second line: comment
    fgets(pdimentions, 1000, pin); 
    // get third line: width and height
    fgets(premove, 1000, pin); 

    free(premove);

    int width = -1;
    int height = -1;

    sscanf(pdimentions, "%d %d\n", &width, &height); // magic lines
    printf("%d %d", width, height);


    printf("Hello world\n");
    SDL_Window *pwindow = SDL_CreateWindow("Image Viewer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height,0);
    SDL_Surface *psurface = SDL_GetWindowSurface(pwindow); 
    Uint8 r,g,b;

    Uint32 color = 0;
    SDL_Rect pixel = (SDL_Rect){0,0,1,1};
    for(int y = 0; y < height; y++)
    {
        for(int x = 0; x < width;x++)
        {
            r = (char) getchar();
            g = (char) getchar();
            b = (char) getchar();

            color = SDL_MapRGB(psurface->format,r,g,b);

            pixel.x = x;
            pixel.y = y;
            SDL_FillRect(psurface, &pixel,color );
        }
    }
    
    SDL_UpdateWindowSurface(pwindow);

    int app_running = true;
    while (app_running) 
    {
        SDL_Event event;
        while (SDL_PollEvent(&event)) 
        {
            if(event.type == SDL_QUIT)
            {
                app_running = 0;
            }

        }
        SDL_Delay(100);
    }
}
