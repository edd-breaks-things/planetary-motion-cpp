#include <SDL2/SDL.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <numbers>
#include <memory>
#include <array>

struct Circle {
    float x, y, radius;
    SDL_Color color;
    
    void draw(SDL_Renderer* renderer) const {
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
        for (int w = 0; w < radius * 2; w++) {
            for (int h = 0; h < radius * 2; h++) {
                int dx = radius - w;
                int dy = radius - h;
                if ((dx*dx + dy*dy) <= (radius * radius)) {
                    SDL_RenderDrawPoint(renderer, x + dx, y + dy);
                }
            }
        }
    }
};

struct Square {
    float x, y, size, angle;
    SDL_Color color;
    
    void draw(SDL_Renderer* renderer) const {
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
        
        // Calculate rotated corners
        float cos_a = std::cos(angle);
        float sin_a = std::sin(angle);
        float half_size = size / 2;
        
        std::array<std::pair<float, float>, 4> corners = {{
            {-half_size, -half_size},
            {half_size, -half_size},
            {half_size, half_size},
            {-half_size, half_size}
        }};
        
        std::array<SDL_Point, 5> points;
        for (size_t i = 0; i < 4; ++i) {
            float rx = corners[i].first * cos_a - corners[i].second * sin_a;
            float ry = corners[i].first * sin_a + corners[i].second * cos_a;
            points[i] = {static_cast<int>(x + rx), static_cast<int>(y + ry)};
        }
        points[4] = points[0]; // Close the shape
        
        SDL_RenderDrawLines(renderer, points.data(), 5);
    }
};

int main(int argc, char* argv[]) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
        return 1;
    }
    
    // Create window
    auto window = std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)>(
        SDL_CreateWindow("SDL2 with C++23", 
                        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                        800, 600, SDL_WINDOW_SHOWN),
        SDL_DestroyWindow
    );
    
    if (!window) {
        std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
    
    // Create renderer
    auto renderer = std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)>(
        SDL_CreateRenderer(window.get(), -1, SDL_RENDERER_ACCELERATED),
        SDL_DestroyRenderer
    );
    
    if (!renderer) {
        std::cerr << "Renderer creation failed: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
    
    // Create a green circle
    Circle circle{400, 300, 50, {0, 255, 0, 255}};
    
    // Create rotating squares using C++23 features
    std::vector<Square> squares;
    constexpr auto pi = std::numbers::pi_v<float>;
    
    for (int i = 0; i < 5; ++i) {
        float angle = (2 * pi * i) / 5;
        squares.push_back({
            400 + 150 * std::cos(angle),
            300 + 150 * std::sin(angle),
            30,
            0,
            {static_cast<Uint8>(50 + i * 40), 100, static_cast<Uint8>(200 - i * 30), 255}
        });
    }
    
    bool running = true;
    SDL_Event event;
    Uint32 start_time = SDL_GetTicks();
    
    while (running) {
        // Handle events
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            } else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_LEFT:
                        circle.x -= 10;
                        break;
                    case SDLK_RIGHT:
                        circle.x += 10;
                        break;
                    case SDLK_UP:
                        circle.y -= 10;
                        break;
                    case SDLK_DOWN:
                        circle.y += 10;
                        break;
                    case SDLK_ESCAPE:
                        running = false;
                        break;
                }
            }
        }
        
        // Update animation
        float time = (SDL_GetTicks() - start_time) / 1000.0f;
        for (size_t i = 0; i < squares.size(); ++i) {
            squares[i].angle = time * (i + 1);
            float orbit_angle = (2 * pi * i) / 5 + time;
            squares[i].x = 400 + 150 * std::cos(orbit_angle);
            squares[i].y = 300 + 150 * std::sin(orbit_angle);
        }
        
        // Clear screen
        SDL_SetRenderDrawColor(renderer.get(), 0, 0, 0, 255);
        SDL_RenderClear(renderer.get());
        
        // Draw everything
        circle.draw(renderer.get());
        for (const auto& square : squares) {
            square.draw(renderer.get());
        }
        
        // Present
        SDL_RenderPresent(renderer.get());
        SDL_Delay(16); // ~60 FPS
    }
    
    SDL_Quit();
    return 0;
}