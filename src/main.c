#include <SDL2/SDL.h>
#include <cglm/cglm.h>
#include <math.h>
#include <stdio.h>

#include "sdf_primitives.h"
#include "multiphase.h"

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

static Uint8 clamp255(float value) {
    if (value < 0.0f) return 0;
    if (value > 255.0f) return 255;
    return (Uint8)value;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    SDL_Window *window = SDL_CreateWindow(
        "SDF Primitive Gallery", SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        fprintf(stderr, "Window creation failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL) {
        fprintf(stderr, "Renderer creation failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT || event.key.keysym.sym == SDLK_ESCAPE) {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 20, 24, 38, 255);
        SDL_RenderClear(renderer);

        for (int y = 0; y < WINDOW_HEIGHT; ++y) {
            for (int x = 0; x < WINDOW_WIDTH; ++x) {
                vec2 point = {(float)x, (float)y};

                float circle1 = circle(point, (vec2){200.0f, 150.0f}, 80.0f);
                float box1 = box(point, (vec2){300.0f, 300.0f}, 200.0f, 160.0f);
                float capsule1 = capsule(point, (vec2){525.0f, 450.0f}, (vec2){675.0f, 450.0f}, 32.0f);
                float slab1 = slab(point, (vec2){200.0f, 450.0f}, (vec2){0.6f, 0.8f}, 50.0f);

                float boxPhase = box1;
                float slabPhase = slab1;

                float *boxPhases = SetPhase(boxPhase, 1);
                float *slabPhases = SetPhase(slabPhase, 2);
                float *slabOverBox = Over(boxPhases, slabPhases);

                float phases[NUM_PHASES] = {
                    circle1,
                    slabOverBox[1],
                    slabOverBox[2],
                    capsule1,
                    INFINITY,
                    INFINITY,
                    INFINITY
                };

                free(boxPhases);
                free(slabPhases);
                free(slabOverBox);

                float sdf = MinPhase(phases);
                int phaseIndex = MinPhaseIndex(phases);

                Uint8 red;
                Uint8 green;
                Uint8 blue;

                // SDF surface
                if (fabsf(sdf) < 1.0f) {
                    red = 255;
                    green = 255;
                    blue = 255;
                // Inside the nearest phase
                } else if (sdf < 0.0f) {
                    static const Uint8 phaseColours[NUM_PHASES][3] = {
                        {255, 60, 60},
                        {60, 255, 120},
                        {60, 120, 255},
                        {255, 255, 60},
                        {255, 60, 255},
                        {60, 255, 255},
                        {180, 180, 180}
                    };
                    float shade = 200.0f + sdf * 2.0f;
                    red = clamp255(phaseColours[phaseIndex][0] * shade / 200.0f);
                    green = clamp255(phaseColours[phaseIndex][1] * shade / 200.0f);
                    blue = clamp255(phaseColours[phaseIndex][2] * shade / 200.0f);
                // Outside all phases
                } else {
                    float shade = 255.0f - fminf(sdf, 230.0f);
                    red = clamp255(shade);
                    green = clamp255(shade);
                    blue = clamp255(shade);
                }

                SDL_SetRenderDrawColor(renderer, red, green, blue, 255);
                SDL_RenderDrawPoint(renderer, x, y);
            }
        }

        SDL_SetRenderDrawColor(renderer, 70, 78, 96, 255);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}