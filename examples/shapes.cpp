#include <hooray.hpp>

int main() {
    hooray::App app;
    app.set_title("hooray Shapes Demo");
    app.set_window_size(800, 600);
    app.set_fps_target(60);
    app.set_background_color(hooray::colors::SKY_BLUE);

    auto &scene = app.create_scene("main");
    auto &layer = scene.create_layer2d();
    layer.camera().set_offset(400.0f, 300.0f);

    layer.make_rect()
            .set_position(10.0f, 10.0f)
            .set_size(200.0f, 150.0f)
            .set_fill_color(hooray::colors::RED)
            .on_update([](hooray::Entity entity, float dt) {
                auto &transform = entity.get_component<hooray::Transform2D>();
                transform.rotation += 45.0f * dt; // Rotate 45 degrees per second
            });

    layer.make_circle()
            .set_position(40.0f, 30.0f)
            .set_radius(75.0f)
            .set_fill_color(hooray::colors::GREEN);

    layer.make_triangle()
            .set_position(60.0f, 40.0f)
            .set_points({0.0f, -50.0f}, {-50.0f, 50.0f}, {50.0f, 50.0f})
            .set_fill_color(hooray::colors::BLUE)
            .on_update([](hooray::Entity entity, float dt) {
                auto &transform = entity.get_component<hooray::Transform2D>();
                transform.position.x += 100.0f * dt; // Move right at 100 units per second
                if (transform.position.x > 800.0f) {
                    transform.position.x = -50.0f; // Wrap around to the left
                }
            });

    layer.make_line()
            .set_points({0.0f, 0.0f}, {120.0f, 40.0f})
            .set_thickness(4.0f)
            .set_fill_color(hooray::colors::RED);

    layer.make_ellipse()
            .set_radii(60.0f, 30.0f)
            .set_position(200.0f, 150.0f)
            .set_rotation(25.0f)
            .set_fill_color(hooray::colors::GOLD);

    layer.make_ring()
            .set_radii(20.0f, 45.0f)
            .set_angles(0.0f, 270.0f)
            .set_position(350.0f, 150.0f)
            .set_fill_color(hooray::colors::PURPLE);

    layer.make_poly()
            .set_position(50.0f, 150.0f)
            .set_sides(6)
            .set_radius(40.0f)
            .set_fill_color(hooray::colors::BURGUNDY);

    return app.run();
}
