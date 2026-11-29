#pragma once

#include "components.hpp"

namespace hooray {

    class Camera2D {
    public:
        Camera2D& set_offset(float x, float y) {
            offset_ = {x, y};
            return *this;
        }

        Camera2D& set_target(float x, float y) {
            target_ = {x, y};
            return *this;
        }

        Camera2D& set_rotation(float degrees) {
            rotation_ = degrees;
            return *this;
        }

        Camera2D& set_zoom(float zoom) {
            zoom_ = zoom;
            return *this;
        }

        [[nodiscard]] Vec2 offset() const noexcept { return offset_; }
        [[nodiscard]] Vec2 target() const noexcept { return target_; }
        [[nodiscard]] float rotation() const noexcept { return rotation_; }
        [[nodiscard]] float zoom() const noexcept { return zoom_; }

    private:
        Vec2 offset_{0.0f, 0.0f};
        Vec2 target_{0.0f, 0.0f};
        float rotation_{0.0f};
        float zoom_{1.0f};
    };

}