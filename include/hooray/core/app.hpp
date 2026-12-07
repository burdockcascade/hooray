#pragma once

#include "color.hpp"
#include "scene.hpp"
#include <memory>
#include <string>
#include <vector>

#include "assets.hpp"

namespace hooray {
    class App {
    public:
        App();

        ~App();

        App(const App &) = delete;

        App &operator=(const App &) = delete;

        App &set_title(const std::string &title);

        App &set_window_size(int width, int height);

        App &set_fps_target(int fps);

        App &set_background_color(Color color);

        Scene &create_scene();

        Scene &create_scene(const std::string &name);

        AssetManager &get_asset_manager() {
            return asset_manager_;
        }

        int run();

    private:
        std::string title_ = "Hooray Application";
        int width_ = 800;
        int height_ = 600;
        int target_fps_ = 60;
        Color bg_color_{colors::WHITE};
        std::vector<std::unique_ptr<Scene> > scenes_;
        Scene *active_scene_ = nullptr;
        AssetManager asset_manager_;
    };
}
