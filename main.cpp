#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <algorithm>
#include <iostream>

constexpr int columns = 32, rows = 18, cell = 28;
constexpr int worldWidth = 64, worldHeight = 36;

class Camera {
    // World coordinates of the top-left visible cell.
    int x = 0, y = 0;
public:
    int left() const { return x; }
    int top() const { return y; }

    void move(int dx, int dy) {
        x = std::clamp(x + dx, 0, worldWidth - columns);
        y = std::clamp(y + dy, 0, worldHeight - rows);
    }
    void reset() {
        x = (worldWidth - columns) / 2;
        y = (worldHeight - rows) / 2;
    }
    Camera() { reset(); }
};

void handleKey(SDL_Keycode key, Camera& camera) {
    switch (key) {
        case SDLK_w: case SDLK_UP:    camera.move(0, -1); break;
        case SDLK_s: case SDLK_DOWN:  camera.move(0,  1); break;
        case SDLK_a: case SDLK_LEFT:  camera.move(-1, 0); break;
        case SDLK_d: case SDLK_RIGHT: camera.move( 1, 0); break;
        case SDLK_r: camera.reset(); break;
    }
}

SDL_Color tileColor(int x, int y) {
    if (x == worldWidth / 2 && y == worldHeight / 2)
        return {255, 190, 74, 255}; // Home
    if (x % 8 == 0 && y % 6 == 0)
        return {73, 211, 187, 255}; // Survey markers
    if ((x / 4 + y / 4) % 2 == 0)
        return {34, 62, 85, 255};
    return {26, 48, 69, 255};
}

void draw(SDL_Renderer* renderer, const Camera& camera) {
    SDL_SetRenderDrawColor(renderer, 10, 22, 36, 255);
    SDL_RenderClear(renderer);
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            SDL_Color color = tileColor(camera.left() + col, camera.top() + row);
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
            // Leave one pixel of background visible between cells.
            SDL_Rect box{col * cell, row * cell, cell - 1, cell - 1};
            SDL_RenderFillRect(renderer, &box);
        }
    }
    SDL_RenderPresent(renderer);
}

int main() {
    SDL_SetMainReady();
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << SDL_GetError() << '\n';
        return 1;
    }
    SDL_Window* window = SDL_CreateWindow("Pixel World   |   WASD / Arrows    R Reset    Esc Quit",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, columns * cell, rows * cell, 0);
    SDL_Renderer* renderer = window ? SDL_CreateRenderer(window, -1, 0) : nullptr;
    if (!renderer) {
        std::cerr << SDL_GetError() << '\n';
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    Camera camera;
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) running = false;
                else handleKey(event.key.keysym.sym, camera);
            }
        }
        draw(renderer, camera);
        SDL_Delay(16);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
