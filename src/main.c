#include <SDL2/SDL.h>
#include <cglm/cglm.h>
#include <math.h>
#include <stdio.h>

#include "sdf_primitives.h"
#include "multiphase.h"
#include "multiphase_examples.h"

#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 1000

static Uint8 clamp255(float value)
{
    if (value < 0.0f)
        return 0;
    if (value > 255.0f)
        return 255;
    return (Uint8)value;
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    SDL_Window *window = SDL_CreateWindow(
        "SDF Primitive Gallery", SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL)
    {
        fprintf(stderr, "Window creation failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL)
    {
        fprintf(stderr, "Renderer creation failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;
    const int FPS = 1;
    const Uint32 frameDuration = 1000 / FPS;

    while (running)
    {
        Uint32 frameStart = SDL_GetTicks();

        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE)
            {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 20, 24, 38, 255);
        SDL_RenderClear(renderer);

        for (int y = 0; y < WINDOW_HEIGHT; ++y)
        {
            for (int x = 0; x < WINDOW_WIDTH; ++x)
            {
                vec2 point = {(float)x, (float)y};

                // get the multiphase setup for the current point
                // float *phases = ExampleMultiphaseSetup(point);
                float *phases = circleOperations(point);

                float sdf = MinPhase(phases);
                int phaseIndex = MinPhaseIndex(phases);

                Uint8 red;
                Uint8 green;
                Uint8 blue;
                static const Uint8 PHASE_COLOURS[NUM_PHASES][3] = {
                    {255, 0, 0},
                    {0, 255, 0},
                    {0, 0, 255},
                    {255, 255, 0},
                    {255, 0, 255},
                    {0, 255, 255},
                    {0, 0, 0}};

                if (fabsf(sdf) < 1.0f) // SDF surface
                {
                    red = 255;
                    green = 255;
                    blue = 255;
                }
                else if (sdf < 0.0f) // Inside the nearest phase
                {
                    float shade = 200.0f + sdf * 2.0f;
                    red = clamp255(PHASE_COLOURS[phaseIndex][0] * shade / 200.0f);
                    green = clamp255(PHASE_COLOURS[phaseIndex][1] * shade / 200.0f);
                    blue = clamp255(PHASE_COLOURS[phaseIndex][2] * shade / 200.0f);
                }
                else // Outside all phases
                {
                    float shade = 255.0f - fminf(sdf, 230.0f);
                    red = clamp255(shade);
                    green = clamp255(shade);
                    blue = clamp255(shade);
                }

                SDL_SetRenderDrawColor(renderer, red, green, blue, 255);
                SDL_RenderDrawPoint(renderer, x, y);
                free(phases);
            }
        }

        SDL_SetRenderDrawColor(renderer, 70, 78, 96, 255);
        SDL_RenderPresent(renderer);

        Uint32 frameElapsed = SDL_GetTicks() - frameStart;
        if (frameElapsed < frameDuration)
        {
            SDL_Delay(frameDuration - frameElapsed);
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}