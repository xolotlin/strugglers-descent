#ifndef WINDOW_H
#define WINDOW_H

#include <SDL3/SDL.h>
#include <string>

class Window {
private:
    std::string m_title;
    int m_width, m_height;
    
    SDL_Window* SDLWindow = nullptr;

public:

    int min_width, min_height;

    Window(std::string title, int width, int height);
    ~Window();
    // disable copying
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    // allow moving if stored in containers
    Window(Window&& other) noexcept;
    Window& operator=(Window&& other) noexcept;

    bool isValid() const { return SDLWindow != nullptr; }
    bool isMinimized() const;

    // setters
    void onResize(int width, int height);
    void setSize(int width, int height);
    void setTitle(const std::string title);

    // getters
    SDL_Window* getSDLWindow() const { return SDLWindow; }
    const std::string getWindowTitle() { return m_title; }
    int getWindowWidth() { return m_width; }
    int getWindowHeight() { return m_height; }


};

#endif // Window_h