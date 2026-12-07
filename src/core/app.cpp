#include "hooray.hpp"
#include <raylib.h>
#include <utility>

namespace hooray {
    App::App() = default;

    App::~App() = default;

    App &App::set_title(const std::string &title) {
        title_ = title;
        return *this;
    }

    App &App::set_window_size(const int width, const int height) {
        width_ = width;
        height_ = height;
        return *this;
    }

    App &App::set_fps_target(const int fps) {
        target_fps_ = fps;
        return *this;
    }

    App &App::set_background_color(const Color color) {
        bg_color_ = color;
        return *this;
    }

    Scene &App::create_scene() {
        return create_scene("scene" + std::to_string(scenes_.size()));
    }

    Scene &App::create_scene(const std::string &name) {
        auto scene = std::make_unique<Scene>(name, &asset_manager_);
        Scene &ref = *scene;
        scenes_.push_back(std::move(scene));
        if (active_scene_ == nullptr) {
            active_scene_ = &ref;
        }
        return ref;
    }

    int App::run() {
        InitWindow(width_, height_, title_.c_str());
        SetTargetFPS(target_fps_);

        asset_manager_.load_all();

        const ::Color ray_bg{
            .r = bg_color_.r,
            .g = bg_color_.g,
            .b = bg_color_.b,
            .a = bg_color_.a
        };

        while (!WindowShouldClose()) {
            const float dt = GetFrameTime();
            if (active_scene_ != nullptr) {
                active_scene_->update(dt);
            }

            BeginDrawing();
            ClearBackground(ray_bg);

            if (active_scene_ != nullptr) {
                active_scene_->render();
            }

            EndDrawing();
        }

        asset_manager_.unload_all();

        CloseWindow();
        return 0;
    }
}
