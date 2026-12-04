#pragma once

#include "hooray/ecs/layer2d.hpp"
#include <entt/entt.hpp>
#include <memory>
#include <string>
#include <vector>

namespace hooray {

    class Scene {
    public:
        explicit Scene(std::string name);

        [[nodiscard]] const std::string& name() const noexcept { return name_; }
        [[nodiscard]] entt::registry& registry() noexcept { return registry_; }
        [[nodiscard]] const entt::registry& registry() const noexcept { return registry_; }

        Layer2D& create_layer2d();

        void update(float dt) const;

        void render() const;

    private:
        std::string name_;
        entt::registry registry_;
        std::vector<std::unique_ptr<Layer2D>> layers2d_;
    };

}