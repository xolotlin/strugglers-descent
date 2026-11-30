#ifndef RENDERER_H
#define RENDERER_H

#include <SDL3/SDL.h>

class Window;

class Renderer {
private:
    SDL_Renderer* SDLRenderer = nullptr;
public:
    // Renderer construct
    explicit Renderer(const Window& window);
    ~Renderer();

    bool isValid() const { return SDLRenderer != nullptr; }

    // getters
    SDL_Renderer* getSDLRenderer() const { return SDLRenderer; }
};

#endif // RENDERER_H
