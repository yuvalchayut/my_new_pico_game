#include "window_display.h"
#include "input_buffer.h"

WindowDisplay::WindowDisplay(const char* title, uint16_t internal_w, uint16_t internal_h, uint8_t scale_factor)
{
    this->_internal_width = internal_w;
    this->_internal_height = internal_h;
    this->_should_close = false;

    // Dynamically allocate the canvas pixel array matching your retro resolution constraints
    this->_local_canvas_buffer = new uint16_t[internal_w * internal_h];

    // Initialize SDL3 Video Subsystem
    SDL_Init(SDL_INIT_VIDEO);

    // Open standard Windows application handle and instantiate renderer pipeline context
    SDL_CreateWindowAndRenderer(
        title,
        internal_w * scale_factor,
        internal_h * scale_factor,
        0, 
        &this->_window,
        &this->_renderer
    );

    // Establish a streaming 16-bit RGB565 high-performance video texture target map
    this->_texture = SDL_CreateTexture(
        this->_renderer,
        SDL_PIXELFORMAT_RGB565, 
        SDL_TEXTUREACCESS_STREAMING,
        internal_w,
        internal_h
    );
}

WindowDisplay::~WindowDisplay()
{
    delete[] this->_local_canvas_buffer;
    SDL_DestroyTexture(this->_texture);
    SDL_DestroyRenderer(this->_renderer);
    SDL_DestroyWindow(this->_window);
    SDL_Quit();
}

bool WindowDisplay::keep_running()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT) 
        {
            this->_should_close = true;
        }
    }
    return !this->_should_close;
}

void WindowDisplay::clear_screen(uint16_t rgb565_color)
{
    // Explicitly loop through the exact width and height bounds
    for (uint32_t y = 0; y < this->_internal_height; y++)
    {
        for (uint32_t x = 0; x < this->_internal_width; x++)
        {
            this->_local_canvas_buffer[y * this->_internal_width + x] = rgb565_color;
        }
    }
}

void WindowDisplay::draw_rectangle(int16_t x, int16_t y, uint16_t width, uint16_t height, uint16_t rgb565_color)
{
    // Draw horizontal boundaries
    for (int16_t i = 0; i < width; i++)
    {
        int16_t top_x = x + i;
        int16_t bot_x = x + i;
        
        // Render Top Border row
        if (top_x >= 0 && top_x < this->_internal_width && y >= 0 && y < this->_internal_height)
        {
            this->_local_canvas_buffer[y * this->_internal_width + top_x] = rgb565_color;
        }
        // Render Bottom Border row
        int16_t bottom_y = y + height - 1;
        if (bot_x >= 0 && bot_x < this->_internal_width && bottom_y >= 0 && bottom_y < this->_internal_height)
        {
            this->_local_canvas_buffer[bottom_y * this->_internal_width + bot_x] = rgb565_color;
        }
    }

    // Draw vertical boundaries
    for (int16_t j = 0; j < height; j++)
    {
        int16_t left_y = y + j;
        int16_t right_y = y + j;

        // Render Left Border column
        if (x >= 0 && x < this->_internal_width && left_y >= 0 && left_y < this->_internal_height)
        {
            this->_local_canvas_buffer[left_y * this->_internal_width + x] = rgb565_color;
        }
        // Render Right Border column
        int16_t right_x = x + width - 1;
        if (right_x >= 0 && right_x < this->_internal_width && right_y >= 0 && right_y < this->_internal_height)
        {
            this->_local_canvas_buffer[right_y * this->_internal_width + right_x] = rgb565_color;
        }
    }
}

uint8_t WindowDisplay::read_keyboard_input()
{
    const bool* keyboard_state = SDL_GetKeyboardState(NULL);
    uint8_t packed_bits = 0;

    if (keyboard_state[SDL_SCANCODE_W])     packed_bits |= InputBits::INPUT_UP;
    if (keyboard_state[SDL_SCANCODE_S])     packed_bits |= InputBits::INPUT_DOWN;
    if (keyboard_state[SDL_SCANCODE_A])     packed_bits |= InputBits::INPUT_LEFT;
    if (keyboard_state[SDL_SCANCODE_D])     packed_bits |= InputBits::INPUT_RIGHT;
    if (keyboard_state[SDL_SCANCODE_J])     packed_bits |= InputBits::INPUT_PUNCH;
    if (keyboard_state[SDL_SCANCODE_K])     packed_bits |= InputBits::INPUT_KICK;
    if (keyboard_state[SDL_SCANCODE_I])     packed_bits |= InputBits::INPUT_BLOCK; // <-- READ THE 'I' KEY HERE!

    return packed_bits;
}

void WindowDisplay::render_present()
{
    // Clear the hardware backbuffer
    SDL_RenderClear(this->_renderer);

    // Push your local 16-bit buffer cleanly up to the video card instance memory layout
    SDL_UpdateTexture(this->_texture, NULL, this->_local_canvas_buffer, this->_internal_width * sizeof(uint16_t));

    // Stretch and draw
    SDL_RenderTexture(this->_renderer, this->_texture, NULL, NULL);
    
    // Present the frame safely synchronized
    SDL_RenderPresent(this->_renderer);
}