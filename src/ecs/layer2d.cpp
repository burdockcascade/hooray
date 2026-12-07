#include "../../include/hooray/ecs/layer2d.hpp"
#include <raylib.h>
#include <cmath>

namespace hooray {
    namespace {
        constexpr ::Color to_raylib(Color c) noexcept {
            return ::Color{c.r, c.g, c.b, c.a};
        }

        Vec2 apply_transform(Vec2 local, const Transform2D &tr) noexcept {
            const float rad = tr.rotation * (DEG2RAD);
            const float cos_r = std::cos(rad);
            const float sin_r = std::sin(rad);

            const float sx = local.x * tr.scale.x;
            const float sy = local.y * tr.scale.y;

            const float rx = sx * cos_r - sy * sin_r;
            const float ry = sx * sin_r + sy * cos_r;

            return Vec2{
                .x = tr.position.x + rx,
                .y = tr.position.y + ry
            };
        }

        constexpr float average_scale(const Transform2D &tr) noexcept {
            return 0.5f * (tr.scale.x + tr.scale.y);
        }
    }

    Layer2D::Layer2D(entt::registry &registry, const AssetManager *assets) : registry_(registry), assets_(assets) {
    }

    Layer2D::RectBuilder &Layer2D::RectBuilder::set_size(float width, float height) {
        auto &rect = registry_.get<RectShape>(entity_);
        rect.width = width;
        rect.height = height;
        return *this;
    }

    Layer2D::CircleBuilder &Layer2D::CircleBuilder::set_radius(float radius) {
        auto &circle = registry_.get<CircleShape>(entity_);
        circle.radius = radius;
        return *this;
    }

    Layer2D::TriangleBuilder &Layer2D::TriangleBuilder::set_points(Vec2 p0, Vec2 p1, Vec2 p2) {
        auto &tri = registry_.get<TriangleShape>(entity_);
        tri.points = {p0, p1, p2};
        return *this;
    }

    Layer2D::LineBuilder &Layer2D::LineBuilder::set_points(Vec2 start, Vec2 end) {
        auto &line = registry_.get<LineShape>(entity_);
        line.start = start;
        line.end = end;
        return *this;
    }

    Layer2D::LineBuilder &Layer2D::LineBuilder::set_thickness(float thickness) {
        auto &line = registry_.get<LineShape>(entity_);
        line.thickness = thickness;
        return *this;
    }

    Layer2D::EllipseBuilder &Layer2D::EllipseBuilder::set_radii(float radius_x, float radius_y) {
        auto &ellipse = registry_.get<EllipseShape>(entity_);
        ellipse.radius_x = radius_x;
        ellipse.radius_y = radius_y;
        return *this;
    }

    Layer2D::RingBuilder &Layer2D::RingBuilder::set_radii(float inner_radius, float outer_radius) {
        auto &ring = registry_.get<RingShape>(entity_);
        ring.inner_radius = inner_radius;
        ring.outer_radius = outer_radius;
        return *this;
    }

    Layer2D::RingBuilder &Layer2D::RingBuilder::set_angles(float start_angle, float end_angle) {
        auto &ring = registry_.get<RingShape>(entity_);
        ring.start_angle = start_angle;
        ring.end_angle = end_angle;
        return *this;
    }

    Layer2D::RingBuilder &Layer2D::RingBuilder::set_segments(const int segments) {
        auto &ring = registry_.get<RingShape>(entity_);
        ring.segments = segments;
        return *this;
    }

    Layer2D::PolyBuilder &Layer2D::PolyBuilder::set_sides(const int sides) {
        auto &poly = registry_.get<PolyShape>(entity_);
        poly.sides = sides;
        return *this;
    }

    Layer2D::PolyBuilder &Layer2D::PolyBuilder::set_radius(const float radius) {
        auto &poly = registry_.get<PolyShape>(entity_);
        poly.radius = radius;
        return *this;
    }

    Layer2D::RectBuilder Layer2D::make_rect() const {
        const auto entity = registry_.create();
        registry_.emplace<Transform2D>(entity);
        registry_.emplace<FillColor>(entity, WHITE);
        registry_.emplace<RectShape>(entity);
        return RectBuilder{registry_, entity};
    }

    Layer2D::CircleBuilder Layer2D::make_circle() const {
        const auto entity = registry_.create();
        registry_.emplace<Transform2D>(entity);
        registry_.emplace<FillColor>(entity, WHITE);
        registry_.emplace<CircleShape>(entity);
        return CircleBuilder{registry_, entity};
    }

    Layer2D::TriangleBuilder Layer2D::make_triangle() const {
        const auto entity = registry_.create();
        registry_.emplace<Transform2D>(entity);
        registry_.emplace<FillColor>(entity, WHITE);
        registry_.emplace<TriangleShape>(entity);
        return TriangleBuilder{registry_, entity};
    }

    Layer2D::LineBuilder Layer2D::make_line() const {
        const auto entity = registry_.create();
        registry_.emplace<Transform2D>(entity);
        registry_.emplace<FillColor>(entity, WHITE);
        registry_.emplace<LineShape>(entity);
        return LineBuilder{registry_, entity};
    }

    Layer2D::EllipseBuilder Layer2D::make_ellipse() const {
        const auto entity = registry_.create();
        registry_.emplace<Transform2D>(entity);
        registry_.emplace<FillColor>(entity, WHITE);
        registry_.emplace<EllipseShape>(entity);
        return EllipseBuilder{registry_, entity};
    }

    Layer2D::RingBuilder Layer2D::make_ring() const {
        const auto entity = registry_.create();
        registry_.emplace<Transform2D>(entity);
        registry_.emplace<FillColor>(entity, WHITE);
        registry_.emplace<RingShape>(entity);
        return RingBuilder{registry_, entity};
    }

    Layer2D::PolyBuilder Layer2D::make_poly() const {
        const auto entity = registry_.create();
        registry_.emplace<Transform2D>(entity);
        registry_.emplace<FillColor>(entity, WHITE);
        registry_.emplace<PolyShape>(entity);
        return PolyBuilder{registry_, entity};
    }

    void Layer2D::update(const float dt) const {
        auto view = registry_.view<OnUpdate>();
        for (const auto [entity, on_update]: view.each()) {
            if (on_update.callback) {
                on_update.callback(Entity{registry_, entity}, dt);
            }
        }
    }

    Layer2D::SpriteBuilder &Layer2D::SpriteBuilder::set_texture(const std::string &texture_id) {
        auto &sprite = registry_.get<Sprite>(entity_);
        sprite.texture_id = texture_id;
        return *this;
    }

    Layer2D::SpriteBuilder &Layer2D::SpriteBuilder::set_region(TextureRegion region) {
        auto &sprite = registry_.get<Sprite>(entity_);
        sprite.region = region;
        sprite.use_region = true;
        return *this;
    }

    Layer2D::SpriteBuilder &Layer2D::SpriteBuilder::clear_region() {
        auto &sprite = registry_.get<Sprite>(entity_);
        sprite.use_region = false;
        return *this;
    }

    Layer2D::SpriteBuilder &Layer2D::SpriteBuilder::set_origin(Vec2 origin) {
        auto &sprite = registry_.get<Sprite>(entity_);
        sprite.origin = origin;
        return *this;
    }

    Layer2D::SpriteBuilder Layer2D::make_sprite() {
        return make_sprite(std::string{});
    }

    Layer2D::SpriteBuilder Layer2D::make_sprite(const std::string &texture_id) const {
        const auto entity = registry_.create();
        registry_.emplace<Transform2D>(entity);
        registry_.emplace<FillColor>(entity, WHITE);
        registry_.emplace<Sprite>(entity, Sprite{.texture_id = texture_id});
        return SpriteBuilder{registry_, entity};
    }

    void Layer2D::render() {
        ::Camera2D rl_cam;
        rl_cam.offset = ::Vector2{camera_.offset().x, camera_.offset().y};
        rl_cam.target = ::Vector2{camera_.target().x, camera_.target().y};
        rl_cam.rotation = camera_.rotation();
        rl_cam.zoom = camera_.zoom();

        BeginMode2D(rl_cam);

        // Sprites
        auto sprite_view = registry_.view<const Transform2D, const FillColor, const Sprite>();
        for (const auto [entity, tr, fill, sprite]: sprite_view.each()) {
            const Texture *tex = sprite.texture;
            if (!tex && !sprite.texture_id.empty() && assets_ != nullptr) {
                tex = assets_->get_texture(sprite.texture_id);
                sprite.texture = tex; // cache resolved pointer for subsequent frames
            }

            if (!tex || !tex->is_valid()) {
                continue;
            }

            const auto &handle = tex->handle();
            ::Texture2D rl_tex{
                .id = handle.id,
                .width = handle.width,
                .height = handle.height,
                .mipmaps = handle.mipmaps,
                .format = handle.format
            };

            const ::Rectangle src = sprite.use_region
                                        ? ::Rectangle{
                                            sprite.region.x, sprite.region.y, sprite.region.width, sprite.region.height
                                        }
                                        : ::Rectangle{
                                            0.0f, 0.0f, static_cast<float>(handle.width),
                                            static_cast<float>(handle.height)
                                        };

            const float w = std::abs(src.width) * tr.scale.x;
            const float h = std::abs(src.height) * tr.scale.y;

            const ::Rectangle dst{
                .x = tr.position.x,
                .y = tr.position.y,
                .width = w,
                .height = h
            };

            const ::Vector2 rl_origin{
                sprite.origin.x * tr.scale.x,
                sprite.origin.y * tr.scale.y
            };

            DrawTexturePro(rl_tex, src, dst, rl_origin, tr.rotation, to_raylib(fill.color));
        }

        // Rectangles
        auto rect_view = registry_.view<const Transform2D, const FillColor, const RectShape>();
        for (const auto [entity, tr, fill, rect]: rect_view.each()) {
            const float w = rect.width * tr.scale.x;
            const float h = rect.height * tr.scale.y;
            const ::Rectangle rl_rect{
                .x = tr.position.x,
                .y = tr.position.y,
                .width = w,
                .height = h
            };
            DrawRectanglePro(rl_rect, ::Vector2{0.0f, 0.0f}, tr.rotation, to_raylib(fill.color));
        }

        // Circles
        auto circle_view = registry_.view<const Transform2D, const FillColor, const CircleShape>();
        for (const auto [entity, tr, fill, circle]: circle_view.each()) {
            DrawCircleV(
                ::Vector2{tr.position.x, tr.position.y},
                circle.radius * average_scale(tr),
                to_raylib(fill.color)
            );
        }

        // Triangles (raylib DrawTriangle expects counter-clockwise winding in 2D space)
        auto tri_view = registry_.view<const Transform2D, const FillColor, const TriangleShape>();
        for (const auto [entity, tr, fill, tri]: tri_view.each()) {
            const Vec2 a = apply_transform(tri.points[0], tr);
            const Vec2 b = apply_transform(tri.points[1], tr);
            const Vec2 c = apply_transform(tri.points[2], tr);

            const float cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
            if (cross > 0.0f) {
                DrawTriangle(
                    ::Vector2{a.x, a.y},
                    ::Vector2{c.x, c.y},
                    ::Vector2{b.x, b.y},
                    to_raylib(fill.color)
                );
            } else {
                DrawTriangle(
                    ::Vector2{a.x, a.y},
                    ::Vector2{b.x, b.y},
                    ::Vector2{c.x, c.y},
                    to_raylib(fill.color)
                );
            }
        }

        // Lines
        auto line_view = registry_.view<const Transform2D, const FillColor, const LineShape>();
        for (const auto [entity, tr, fill, line]: line_view.each()) {
            const Vec2 start = apply_transform(line.start, tr);
            const Vec2 end = apply_transform(line.end, tr);
            DrawLineEx(
                ::Vector2{start.x, start.y},
                ::Vector2{end.x, end.y},
                line.thickness * average_scale(tr),
                to_raylib(fill.color)
            );
        }

        // Ellipses (raylib DrawEllipse is axis-aligned; if rotated, draw a rotated polygon approximation)
        auto ellipse_view = registry_.view<const Transform2D, const FillColor, const EllipseShape>();
        for (const auto [entity, tr, fill, ellipse]: ellipse_view.each()) {
            const float rx = ellipse.radius_x * tr.scale.x;
            const float ry = ellipse.radius_y * tr.scale.y;
            const ::Color rl_color = to_raylib(fill.color);

            if (std::abs(tr.rotation) < 0.001f) {
                DrawEllipse(
                    static_cast<int>(std::lround(tr.position.x)),
                    static_cast<int>(std::lround(tr.position.y)),
                    rx,
                    ry,
                    rl_color
                );
            } else {
                constexpr int kSegments = 36;
                const float rad = tr.rotation * DEG2RAD;
                const float cos_r = std::cos(rad);
                const float sin_r = std::sin(rad);
                const ::Vector2 center{tr.position.x, tr.position.y};

                for (int i = 0; i < kSegments; ++i) {
                    const float a0 = (static_cast<float>(i) / kSegments) * (2.0f * PI);
                    const float a1 = (static_cast<float>(i + 1) / kSegments) * (2.0f * PI);

                    const float lx0 = std::cos(a0) * rx;
                    const float ly0 = std::sin(a0) * ry;
                    const float lx1 = std::cos(a1) * rx;
                    const float ly1 = std::sin(a1) * ry;

                    const ::Vector2 p0{
                        tr.position.x + lx0 * cos_r - ly0 * sin_r,
                        tr.position.y + lx0 * sin_r + ly0 * cos_r
                    };
                    const ::Vector2 p1{
                        tr.position.x + lx1 * cos_r - ly1 * sin_r,
                        tr.position.y + lx1 * sin_r + ly1 * cos_r
                    };

                    DrawTriangle(center, p1, p0, rl_color);
                }
            }
        }

        // Rings / Arcs
        auto ring_view = registry_.view<const Transform2D, const FillColor, const RingShape>();
        for (const auto [entity, tr, fill, ring]: ring_view.each()) {
            const float scale = average_scale(tr);
            float a0 = ring.start_angle + tr.rotation;
            float a1 = ring.end_angle + tr.rotation;

            // Normalize so a1 >= a0 for a positive sweep
            while (a1 < a0) {
                a1 += 360.0f;
            }

            DrawRing(
                ::Vector2{tr.position.x, tr.position.y},
                ring.inner_radius * scale,
                ring.outer_radius * scale,
                a0,
                a1,
                ring.segments,
                to_raylib(fill.color)
            );
        }

        // Regular Polygons
        auto poly_view = registry_.view<const Transform2D, const FillColor, const PolyShape>();
        for (const auto [entity, tr, fill, poly]: poly_view.each()) {
            DrawPoly(
                ::Vector2{tr.position.x, tr.position.y},
                poly.sides,
                poly.radius * average_scale(tr),
                tr.rotation,
                to_raylib(fill.color)
            );
        }

        EndMode2D();
    }
}
