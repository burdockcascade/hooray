#include "hooray.hpp"
#include <raylib.h>

namespace hooray {
    
    App::App() {}
    App::~App() = default;

    App& App::set_title(const std::string& title) {
        title_ = title;
        return *this;
    }

    App& App::set_window_size(const int width, const int height) {
        width_ = width;
        height_ = height;
        return *this;
    }

    App& App::set_fps_target(const int fps) {
        target_fps_ = fps;
        return *this;
    }

    App& App::set_background_color(const Color color) {
        bg_color_ = color;
        return *this;
    }

    int App::run() {
        InitWindow(width_, height_, title_.c_str());
        SetTargetFPS(target_fps_);

        const ::Color ray_bg{
            .r = bg_color_.r,
            .g = bg_color_.g,
            .b = bg_color_.b,
            .a = bg_color_.a
        };

        while (!WindowShouldClose()) {
            BeginDrawing();
            ClearBackground(ray_bg);
            EndDrawing();
        }

        CloseWindow();
        return 0;
    }

}