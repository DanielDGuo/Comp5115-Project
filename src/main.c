#include <SDL2/SDL.h>
#include <cglm/cglm.h>
#include <stdbool.h>
#include <stdio.h>

#include "sdf_primitives.h"

#define WIDTH 800
#define HEIGHT 600

static Uint8 clamp255(float value) {
    if (value < 0.0f) return 0;
    if (value > 255.0f) return 255;
    return (Uint8)value;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Circle and Box SDF", SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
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
            if (event.type == SDL_QUIT ||
                (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) {
                running = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 20, 24, 38, 255);
        SDL_RenderClear(renderer);

        vec2 circle_center = {290.0f, 300.0f};
        vec2 box_center = {510.0f, 300.0f};

        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                vec2 point = {(float)x, (float)y};

                float circle_sdf = circle(point, circle_center, 120.0f);
                float box_sdf = box(point, box_center, 220.0f, 180.0f);
                float sdf = Union(circle_sdf, box_sdf);

                Uint8 red;
                Uint8 green;
                Uint8 blue;

                if (fabsf(sdf) < 2.0f) {
                    red = 255;
                    green = 255;
                    blue = 255;
                } else if (sdf < 0.0f) {
                    float shade = 190.0f - fminf(-sdf, 80.0f);
                    red = clamp255(shade * 0.35f);
                    green = clamp255(shade * 0.75f);
                    blue = clamp255(shade);
                } else {
                    float shade = 240.0f - fminf(sdf, 160.0f);
                    red = clamp255(shade * 0.35f);
                    green = clamp255(shade * 0.45f);
                    blue = clamp255(shade * 0.55f);
                }

                SDL_SetRenderDrawColor(renderer, red, green, blue, 255);
                SDL_RenderDrawPoint(renderer, x, y);
            }
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}