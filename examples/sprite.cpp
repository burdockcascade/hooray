#include <hooray.hpp>

int main() {
    hooray::App app;
    app.set_title("hooray Sprite Demo");
    app.set_window_size(800, 600);
    app.set_fps_target(60);
    app.set_background_color(hooray::colors::SKY_BLUE);

    app.get_asset_manager().add_texture("sample_img1", R"(..\..\examples\assets\sample1.png)");

    auto &scene = app.create_scene("main");
    auto &layer = scene.create_layer2d();

    layer.make_sprite("sample_img1")
            .set_position(20.0f, 10.0f);

    return app.run();
}
