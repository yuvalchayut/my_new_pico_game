#pragma once
#include <cstdint>
#include <SDL3/SDL.h>

class WindowDisplay 
{
public:
    // Configures the desktop window, internal game engine resolution, and window magnification scale
    WindowDisplay(const char* title, uint16_t internal_w, uint16_t internal_h, uint8_t scale_factor);
    ~WindowDisplay();

    // Monitors OS events; returns false if the user clicks the window's close "X" button
    bool keep_running();

    // Deep clears the window drawing memory layout
    void clear_screen(uint16_t rgb565_color);

    // Draws a colored rectangle onto your raw canvas buffer (Perfect for drawing Hitboxes/Hurtboxes!)
    void draw_rectangle(int16_t x, int16_t y, uint16_t width, uint16_t height, uint16_t rgb565_color);

    // Present the final array to the Windows screen monitor
    void render_present();

    // Packs active keyboard actions into your custom input bitmask profile
    uint8_t read_keyboard_input();

private:
    SDL_Window* _window;
    SDL_Renderer* _renderer;
    SDL_Texture* _texture;

    uint16_t _internal_width;
    uint16_t _internal_height;
    bool _should_close;

    // Local 16-bit pixel buffer array replicating the Raspberry Pi Pico's VRAM display
    uint16_t* _local_canvas_buffer;
};