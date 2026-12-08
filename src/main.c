#include <SDL2/SDL.h>
#include <cglm/cglm.h>
#include <math.h>
#include <stdio.h>

#include "sdf_primitives.h"
#include "multiphase.h"
#include "multiphase_examples.h"

#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 1000

#define SHADING false

#define CONTOURS false
#define CONTOUR_SPACING 10.0f
#define CONTOUR_THICKNESS 0.1f


static Uint8 clampColour(float value)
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
        "2D Phasetree", SDL_WINDOWPOS_CENTERED,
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

    const Uint64 render_start = SDL_GetPerformanceCounter();

    SDL_RenderClear(renderer);

    const PhaseColours *phase_colours = GetPhaseColours(Default);
    // const PhaseColours *phase_colours = GetPhaseColours(Greyscale);
    // const PhaseColours *phase_colours = GetPhaseColours(Neapolitan);
    // const PhaseColours *phase_colours = GetPhaseColours(SandTimer);

    for (int y = 0; y < WINDOW_HEIGHT; ++y)
    {
        for (int x = 0; x < WINDOW_WIDTH; ++x)
        {
            vec2 point = {(float)x, (float)y};

            // get the multiphase setup for the current point
            // float *phases = ExampleMultiphaseSetup(point);
            float *phases = CircleOperations(point);
            // float *phases = SinglePhaseExample(point);
            // float *phases = SinglePhaseUnionExample(point);
            // float *phases = OtherShapes(point);
            // float *phases = IceCone(point);
            // float *phases = Hourglass(point);

            float sdf = MinPhase(phases);
            int phaseIndex = MinPhaseIndex(phases);

            Uint8 red;
            Uint8 green;
            Uint8 blue;

            if (fabsf(sdf) < 0.5f) // SDF surface
            {
                red = 0;
                green = 0;
                blue = 0;
            }
            else if (sdf < 0.0f) // Inside the nearest phase
            {
                float shade = 200.0f;
                if (SHADING){
                    shade = 200.0f + sdf * 2.0f;
                }
                if (CONTOURS && sdf / CONTOUR_SPACING - floor(sdf / CONTOUR_SPACING) < CONTOUR_THICKNESS)
                {
                    shade *= 0.2f;
                }
                red = clampColour((*phase_colours)[phaseIndex][0] * shade / 200.0f);
                green = clampColour((*phase_colours)[phaseIndex][1] * shade / 200.0f);
                blue = clampColour((*phase_colours)[phaseIndex][2] * shade / 200.0f);
            }
            else // Outside all phases
            {
                float shade = 200.0f;
                if (SHADING){
                    shade = 255.0f - fminf(sdf, 230.0f);
                }
                if (CONTOURS && sdf / CONTOUR_SPACING - floor(sdf / CONTOUR_SPACING) < CONTOUR_THICKNESS)
                {
                    shade *= 0.2f;
                }
                red = clampColour(shade);
                green = clampColour(shade);
                blue = clampColour(shade);
            }

            SDL_SetRenderDrawColor(renderer, red, green, blue, 255);
            SDL_RenderDrawPoint(renderer, x, y);
            free(phases);
        }
    }

    SDL_RenderPresent(renderer);

    const Uint64 render_end = SDL_GetPerformanceCounter();
    const double elapsed_seconds =
        (double)(render_end - render_start) /
        (double)SDL_GetPerformanceFrequency();

    FILE *log_file = fopen("render_time.log", "a");
    if (log_file != NULL)
    {
        fprintf(log_file, "Image generated in %.3f seconds (%.0f ms)\n",
                elapsed_seconds, elapsed_seconds * 1000.0);
        fclose(log_file);
    }
    else
    {
        fprintf(stderr, "Failed to open render_time.log for writing\n");
    }

    bool running = true;
    while (running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.key.keysym.sym == SDLK_ESCAPE || event.type == SDL_QUIT)
            {
                running = false;
            }
        }

        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}