#include <algorithm>
#include "Window.h"

Window::Window(std::string title, int width, int height) 
    : m_title(title), m_width(std::max(1,width)), m_height(std::max(1,height)), min_width(640), min_height(360)
{
    SDLWindow = SDL_CreateWindow(m_title.c_str(), m_width, m_height, SDL_WINDOW_RESIZABLE);
    if (!SDLWindow) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Window creation failed: %s", SDL_GetError());
        return;
    }

    // prevent the window from being small or unusable 0x0 viewport
    SDL_SetWindowMinimumSize(SDLWindow, min_width, min_height);
}

Window::~Window() {
    if (SDLWindow && SDL_WasInit(SDL_INIT_VIDEO)) {
        SDL_DestroyWindow(SDLWindow); // Destroy window 
        SDLWindow = nullptr;
    }
}

Window::Window(Window&& other) noexcept
    : m_title(std::move(other.m_title)),
      m_width(other.m_width),
      m_height(other.m_height),
      SDLWindow(other.SDLWindow),
      min_width(other.min_width),
      min_height(other.min_height) 
{
    other.SDLWindow = nullptr;
}

Window& Window::operator=(Window&& other) noexcept {
    if (this != &other) {
        if (SDLWindow) {
            SDL_DestroyWindow(SDLWindow);
        }
        m_title = std::move(other.m_title);
        m_width = other.m_width;
        m_height = other.m_height;
        SDLWindow = other.SDLWindow;
        min_width = other.min_width;
        min_height = other.min_height;
        other.SDLWindow = nullptr;
    }
    return *this;
}

bool Window::isMinimized() const { 

    if (!SDLWindow) return false;

    return (SDL_GetWindowFlags(SDLWindow) & SDL_WINDOW_MINIMIZED) != 0; 
}

void Window::setTitle(const std::string title) {
    if (title.empty()) return;
    m_title = title;
    if (SDLWindow) {
        SDL_SetWindowTitle(SDLWindow, m_title.c_str());
    }
}

void Window::onResize(int width, int height) {
    if (width > 0 && height > 0) { 
        m_width = width;
        m_height = height;
    }
}

void Window::setSize(int width, int height) {
    if (width <= 0 || height <= 0) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Invalid window size: %dx%d", width, height);
        return;
    }
    m_width = width;
    m_height = height;
    if (SDLWindow) {
        SDL_SetWindowSize(SDLWindow, width, height);
    }
}