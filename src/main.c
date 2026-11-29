#include <SDL2/SDL.h>
#include <cglm/cglm.h>
#include <stdbool.h>
#include <stdio.h>

#define WIDTH 800
#define HEIGHT 600

static void draw_shape(SDL_Renderer *renderer, vec2 center, float size,
                       vec4 color, mat4 transform) {
    vec4 point = {center[0], center[1], 0.0f, 1.0f};
    vec4 result;
    glm_mat4_mulv(transform, point, result);

    SDL_SetRenderDrawColor(renderer, (Uint8)(color[0] * 255.0f),
                           (Uint8)(color[1] * 255.0f),
                           (Uint8)(color[2] * 255.0f),
                           (Uint8)(color[3] * 255.0f));

    SDL_Rect rect = {
        (int)(result[0] - size / 2.0f),
        (int)(result[1] - size / 2.0f),
        (int)size,
        (int)size
    };
    SDL_RenderFillRect(renderer, &rect);
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Simple 2D Image Generator", SDL_WINDOWPOS_CENTERED,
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

        // cglm transformation: center the generated composition and rotate it.
        mat4 transform;
        glm_mat4_identity(transform);
        vec3 translation = {WIDTH / 2.0f, HEIGHT / 2.0f, 0.0f};
        glm_translate(transform, translation);
        glm_rotate_z(transform, SDL_GetTicks() / 3000.0f, transform);

        const vec2 positions[] = {
            {-120.0f, -70.0f}, {-40.0f, -110.0f}, {55.0f, -75.0f},
            {115.0f, -10.0f}, {70.0f, 75.0f}, {-25.0f, 105.0f},
            {-110.0f, 45.0f}
        };
        const vec4 colors[] = {
            {0.95f, 0.32f, 0.36f, 1.0f}, {1.0f, 0.68f, 0.28f, 1.0f},
            {0.98f, 0.88f, 0.42f, 1.0f}, {0.35f, 0.78f, 0.62f, 1.0f},
            {0.30f, 0.66f, 0.92f, 1.0f}, {0.58f, 0.46f, 0.86f, 1.0f},
            {0.92f, 0.45f, 0.72f, 1.0f}
        };

        for (size_t i = 0; i < sizeof(positions) / sizeof(positions[0]); ++i) {
            draw_shape(renderer, (float *)positions[i], 58.0f, (float *)colors[i],
                       transform);
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}