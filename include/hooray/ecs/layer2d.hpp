#pragma once

#include "camera2d.hpp"
#include "../core/color.hpp"
#include "components.hpp"
#include <entt/entt.hpp>
#include <utility>
#include "../core/assets.hpp"

namespace hooray {

    class Layer2D {
    public:
        explicit Layer2D(entt::registry& registry, const AssetManager* assets = nullptr);

        void set_asset_manager(const AssetManager* assets) noexcept { assets_ = assets; }
        [[nodiscard]] const AssetManager* asset_manager() const noexcept { return assets_; }

        template <typename Self>
        class EntityBuilder {
        public:
            EntityBuilder(entt::registry& registry, entt::entity entity)
                : registry_(registry), entity_(entity) {}

            // Attach or replace any custom component, forwarding constructor args
            template <typename Component, typename... Args>
            Self& set(Args&&... args) {
                registry_.emplace_or_replace<Component>(entity_, std::forward<Args>(args)...);
                return static_cast<Self&>(*this);
            }

            // Common component helpers
            Self& set_transform(Vec2 position, float rotation = 0.0f, Vec2 scale = {1.0f, 1.0f}) {
                return set<Transform2D>(position, rotation, scale);
            }

            Self& set_position(float x, float y) {
                auto& tr = registry_.get_or_emplace<Transform2D>(entity_);
                tr.position = {x, y};
                return static_cast<Self&>(*this);
            }

            Self& set_rotation(float degrees) {
                auto& tr = registry_.get_or_emplace<Transform2D>(entity_);
                tr.rotation = degrees;
                return static_cast<Self&>(*this);
            }

            Self& set_scale(float sx, float sy) {
                auto& tr = registry_.get_or_emplace<Transform2D>(entity_);
                tr.scale = {sx, sy};
                return static_cast<Self&>(*this);
            }

            Self& set_fill_color(Color color) {
                return set<FillColor>(color);
            }

            Self& on_update(OnUpdate::Callback callback) {
                return set<OnUpdate>(std::move(callback));
            }

            [[nodiscard]] entt::entity entity() const noexcept { return entity_; }

        protected:
            entt::registry& registry_;
            entt::entity entity_;
        };

        class RectBuilder : public EntityBuilder<RectBuilder> {
        public:
            using EntityBuilder::EntityBuilder;

            RectBuilder& set_size(float width, float height);
        };

        class CircleBuilder : public EntityBuilder<CircleBuilder> {
        public:
            using EntityBuilder::EntityBuilder;

            CircleBuilder& set_radius(float radius);
        };

        class TriangleBuilder : public EntityBuilder<TriangleBuilder> {
        public:
            using EntityBuilder::EntityBuilder;

            TriangleBuilder& set_points(Vec2 p0, Vec2 p1, Vec2 p2);
        };

        class LineBuilder : public EntityBuilder<LineBuilder> {
        public:
            using EntityBuilder::EntityBuilder;

            LineBuilder& set_points(Vec2 start, Vec2 end);
            LineBuilder& set_thickness(float thickness);
        };

        class EllipseBuilder : public EntityBuilder<EllipseBuilder> {
        public:
            using EntityBuilder::EntityBuilder;

            EllipseBuilder& set_radii(float radius_x, float radius_y);
        };

        class RingBuilder : public EntityBuilder<RingBuilder> {
        public:
            using EntityBuilder::EntityBuilder;

            RingBuilder& set_radii(float inner_radius, float outer_radius);
            RingBuilder& set_angles(float start_angle, float end_angle);
            RingBuilder& set_segments(int segments);
        };

        class PolyBuilder : public EntityBuilder<PolyBuilder> {
        public:
            using EntityBuilder::EntityBuilder;

            PolyBuilder& set_sides(int sides);
            PolyBuilder& set_radius(float radius);
        };

        class SpriteBuilder : public EntityBuilder<SpriteBuilder> {
        public:
            using EntityBuilder::EntityBuilder;

            SpriteBuilder& set_texture(const std::string &texture_id);
            SpriteBuilder& set_region(TextureRegion region);
            SpriteBuilder& clear_region();
            SpriteBuilder& set_origin(Vec2 origin);
        };

        Camera2D& camera() noexcept { return camera_; }
        [[nodiscard]] const Camera2D& camera() const noexcept { return camera_; }

        RectBuilder make_rect() const;
        CircleBuilder make_circle() const;
        TriangleBuilder make_triangle() const;
        LineBuilder make_line() const;
        EllipseBuilder make_ellipse() const;
        RingBuilder make_ring() const;
        PolyBuilder make_poly() const;

        SpriteBuilder make_sprite();
        SpriteBuilder make_sprite(const std::string &texture_id) const;

        void update(float dt) const;

        void render();

    private:
        const AssetManager* assets_{nullptr};
        entt::registry& registry_;
        Camera2D camera_{};
    };

}