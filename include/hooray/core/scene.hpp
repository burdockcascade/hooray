#pragma once

#include "hooray/core/assets.hpp"
#include "hooray/ecs/layer2d.hpp"
#include <entt/entt.hpp>
#include <memory>
#include <string>
#include <vector>

namespace hooray {

    class Scene {
    public:
        explicit Scene(std::string name, const AssetManager* assets = nullptr);

        [[nodiscard]] const std::string& name() const noexcept { return name_; }
        [[nodiscard]] entt::registry& registry() noexcept { return registry_; }
        [[nodiscard]] const entt::registry& registry() const noexcept { return registry_; }

        void set_asset_manager(const AssetManager* assets) noexcept {
            assets_ = assets;
            for (auto& layer : layers2d_) {
                layer->set_asset_manager(assets_);
            }
        }
        [[nodiscard]] const AssetManager* asset_manager() const noexcept { return assets_; }

        Layer2D& create_layer2d();

        void update(float dt) const;

        void render() const;

    private:
        std::string name_;
        const AssetManager* assets_{nullptr};
        entt::registry registry_;
        std::vector<std::unique_ptr<Layer2D>> layers2d_;
    };

}