#include "Renderer.h"
#include "Window.h"

Renderer::Renderer(const Window& window) {

    if (!window.isValid()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Renderer initialization failed: invalid Window.");
        return;
    }

    SDLRenderer = SDL_CreateRenderer(window.getSDLWindow(), nullptr);
    if (!SDLRenderer) {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "SDL Renderer creation failed: %s", SDL_GetError());
        return;
    }

    if (!SDL_SetRenderVSync(SDLRenderer, true)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_RENDER, "Couldn't enable vsync: %s", SDL_GetError());
        return;
    }
}

Renderer::~Renderer() {
    if (SDLRenderer) {
        SDL_DestroyRenderer(SDLRenderer);
        SDLRenderer = nullptr;
    }
}