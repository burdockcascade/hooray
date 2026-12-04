#pragma once

#include "../core/color.hpp"
#include <array>
#include <functional>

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

    struct OnUpdate {
        using Callback = std::function<void(Entity, float dt)>;
        Callback callback{};
    };

}
