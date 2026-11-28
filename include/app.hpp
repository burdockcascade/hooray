#pragma once

#include "color.hpp"
#include <memory>
#include <string>

namespace hooray {

    class App {
    public:
        App();
        ~App();

        App(const App&) = delete;
        App& operator=(const App&) = delete;

        App& set_title(const std::string& title);
        App& set_window_size(int width, int height);
        App& set_fps_target(int fps);
        App& set_background_color(Color color);

        int run();

    private:
        std::string title_ = "Hooray Application";
        int width_ = 800;
        int height_ = 600;
        int target_fps_ = 60;
        Color bg_color_{colors::WHITE};
    };

}