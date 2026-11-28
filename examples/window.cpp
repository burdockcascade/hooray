#include <hooray.hpp>

int main() {

    hooray::App app;
    app.set_title("hooray Demo");
    app.set_window_size(800, 600);
    app.set_fps_target(60);
    app.set_background_color(hooray::colors::SKY_BLUE);

    return app.run();
}