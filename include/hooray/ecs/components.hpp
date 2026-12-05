#pragma once

#include "../core/assets.hpp"
#include "../core/color.hpp"
#include <array>
#include <functional>
#include <string>

#include "entity.hpp"

namespace hooray {

    struct Vec2 {
        float x{0.0f};
        float y{0.0f};
    };

    struct Transform2D {
        Vec2 position{0.0f, 0.0f};
        float rotation{0.0f};
        Vec2 scale{1.0f, 1.0f};
    };

    struct FillColor {
        Color color{colors::WHITE};
    };

    struct RectShape {
        float width{100.0f};
        float height{100.0f};
    };

    struct CircleShape {
        float radius{50.0f};
    };

    struct TriangleShape {
        std::array<Vec2, 3> points{{
            {0.0f, -50.0f},
            {-50.0f, 50.0f},
            {50.0f, 50.0f}
        }};
    };

    struct LineShape {
        Vec2 start{0.0f, 0.0f};
        Vec2 end{50.0f, 0.0f};
        float thickness{2.0f};
    };

    struct EllipseShape {
        float radius_x{30.0f};
        float radius_y{20.0f};
    };

    struct RingShape {
        float inner_radius{15.0f};
        float outer_radius{30.0f};
        float start_angle{0.0f};
        float end_angle{360.0f};
        int segments{64};
    };

    struct PolyShape {
        int sides{6};
        float radius{30.0f};
    };

    struct Sprite {
        std::string texture_id;
        mutable const Texture *texture{nullptr};
        TextureRegion region{};
        bool use_region{false};
        Vec2 origin{0.0f, 0.0f};
    };

    struct OnUpdate {
        using Callback = std::function<void(Entity, float dt)>;
        Callback callback{};
    };

}
