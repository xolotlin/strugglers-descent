#include <SDL3/SDL.h>

#ifdef USE_SDL_CALLBACKS
    #define SDL_MAIN_USE_CALLBACKS 1
#endif

#include <SDL3/SDL_main.h>

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#include "Window.h"
#include "Renderer.h"
#include "World.h"
#include "WorldRenderer.h"
//#include "Camera.h"
#include "Debug.h"

#include <iostream>

// window properties
constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;
constexpr float TILE_SIZE = 32.0f;

 struct AppState {
    Window window;
    Renderer renderer;
    World world;
    WorldRenderer worldRenderer;
    DebugUI debugUI;

    // initialize all members directly
    AppState(const std::string title, int width, int height, float tileSize) 
        : window(title, width, height), 
          renderer(window), 
          world(width / static_cast<int>(tileSize), height / static_cast<int>(tileSize), tileSize)
          {}
};

/*
#ifdef USE_SDL_CALLBACKS

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_Init failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    AppState *state = new AppState("roguelite", WINDOW_WIDTH, WINDOW_HEIGHT, TILE_SIZE);
    if (!state) return SDL_APP_FAILURE;

    *appstate = state;

    // setup imgui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    // ImGui_ImplSDL3_InitForSDLRenderer(state->window.getRaw(), state->renderer.getRaw());
    // ImGui_ImplSDLRenderer3_Init(state->renderer.getRaw());

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    AppState *state = static_cast<AppState*>(appstate);

    // forward events to imgui
    ImGui_ImplSDL3_ProcessEvent(event);


    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    if (event->type == SDL_EVENT_KEY_DOWN && event->key.key == SDLK_F1) {
        state->debugUI.visible = !state->debugUI.visible;
        SDL_Log("F1 key pressed. debugUI.visible = %d", state->debugUI.visible);
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    AppState *state = static_cast<AppState*>(appstate);
    // start imgui frame
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    state->debugUI.render(state->world);

    // render ImGui
    ImGui::Render();

    // present back buffer
    // SDL_RenderPresent(state->renderer.getRaw());

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    AppState* state = static_cast<AppState*>(appstate);

    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    // clean up resources
    delete state;
    SDL_Quit();
}

#else
*/

int main(int argc, char* argv[]) {
    // initialize SDL video subsystem
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL couldn't initialize: " << SDL_GetError() << "\n";
        return 1;
    }

    Window window("roguelite", WINDOW_WIDTH, WINDOW_HEIGHT);
    if (!window.isValid()) {
        std::cerr << "window creation failed\n";
        SDL_Quit();
        return 1;
    }

    Renderer renderer(window);
    if (!renderer.isValid()) {
        std::cerr << "renderer creation failed\n";
        SDL_Quit();
        return 1;
    }
    
    // world properies
    int gridWidth = WINDOW_WIDTH / static_cast<int>(TILE_SIZE);
    int gridHeight = WINDOW_HEIGHT / static_cast<int>(TILE_SIZE);

    World world(gridWidth, gridHeight, TILE_SIZE); // Create world object
    WorldRenderer worldRenderer;

    // set up imgui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGui_ImplSDL3_InitForSDLRenderer(window.getSDLWindow(), renderer.getSDLRenderer());
    ImGui_ImplSDLRenderer3_Init(renderer.getSDLRenderer());

    // Debug UI
    DebugUI debugUI;

    // game loop variables
    bool running = true;
    SDL_Event event;
    while (running) {  
        // handle events 
        while(SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);

            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }

            if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_F1) {
                debugUI.visible = !debugUI.visible; // switch visibility
                SDL_Log("F1 pressed. debugUI.visible = %d", debugUI.visible);
            }
        } 

        // imgui frame section
        ImGui_ImplSDLRenderer3_NewFrame(); // renderer
        ImGui_ImplSDL3_NewFrame(); // frame
        ImGui::NewFrame();

        debugUI.render(world); // build UI
        
        // clear the back buffer with the draw color
        SDL_SetRenderDrawColor(renderer.getSDLRenderer(), 20, 20, 25, 255);
        SDL_RenderClear(renderer.getSDLRenderer());

        // draw world tiles
        worldRenderer.render(renderer.getSDLRenderer(), world);

        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer.getSDLRenderer());
 
        // present the back buffer to screen
        SDL_RenderPresent(renderer.getSDLRenderer());
    }

    // clean up resources
    SDL_DestroyRenderer(renderer.getSDLRenderer());
    SDL_DestroyWindow(window.getSDLWindow()); 
    SDL_Quit();

    return 0;
}

//#endif 