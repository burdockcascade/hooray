#include <hooray.hpp>

int main() {

    hooray::App app;
    app.set_title("hooray Shapes Demo");
    app.set_window_size(800, 600);
    app.set_fps_target(60);
    app.set_background_color(hooray::colors::SKY_BLUE);

    auto& scene = app.create_scene("main");
    auto& layer = scene.create_layer2d();
    layer.camera().set_offset(400.0f, 300.0f);

    layer.spawn_rect()
        .set_position(10.0f, 10.0f)
        .set_size(200.0f, 150.0f)
        .set_fill_color(hooray::colors::RED);

    layer.spawn_circle()
        .set_position(40.0f, 30.0f)
        .set_radius(75.0f)
        .set_fill_color(hooray::colors::GREEN);

    layer.spawn_triangle()
        .set_position(60.0f, 40.0f)
        .set_points({0.0f, -50.0f}, {-50.0f, 50.0f}, {50.0f, 50.0f})
        .set_fill_color(hooray::colors::BLUE);

    return app.run();
}