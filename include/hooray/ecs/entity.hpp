#pragma once

#include <entt/entt.hpp>
#include <utility>

namespace hooray {

    class Entity {
    public:
        Entity() noexcept = default;
        Entity(entt::registry& registry, entt::entity handle) noexcept
            : registry_(&registry), handle_(handle) {}

        template <typename Component, typename... Args>
        Component& set_component(Args&&... args) {
            return registry_->emplace_or_replace<Component>(handle_, std::forward<Args>(args)...);
        }

        template <typename Component, typename... Args>
        Component& get_or_emplace_component(Args&&... args) {
            return registry_->get_or_emplace<Component>(handle_, std::forward<Args>(args)...);
        }

        template <typename Component, typename... Func>
        Component& patch_component(Func&&... func) {
            return registry_->patch<Component>(handle_, std::forward<Func>(func)...);
        }

        template <typename Component>
        [[nodiscard]] Component& get_component() {
            return registry_->get<Component>(handle_);
        }

        template <typename Component>
        [[nodiscard]] const Component& get_component() const {
            return registry_->get<Component>(handle_);
        }

        template <typename Component>
        [[nodiscard]] Component* try_get_component() noexcept {
            return registry_ ? registry_->try_get<Component>(handle_) : nullptr;
        }

        template <typename Component>
        [[nodiscard]] const Component* try_get_component() const noexcept {
            return registry_ ? registry_->try_get<Component>(handle_) : nullptr;
        }

        template <typename... Components>
        [[nodiscard]] bool has_component() const noexcept {
            return registry_ && registry_->all_of<Components...>(handle_);
        }

        template <typename... Components>
        [[nodiscard]] bool has_any_component() const noexcept {
            return registry_ && registry_->any_of<Components...>(handle_);
        }

        template <typename... Components>
        size_t remove_component() {
            return registry_->remove<Components...>(handle_);
        }

        void destroy() {
            if (valid()) {
                registry_->destroy(handle_);
                handle_ = entt::null;
            }
        }

        [[nodiscard]] bool valid() const noexcept {
            return registry_ != nullptr && registry_->valid(handle_);
        }

        [[nodiscard]] explicit operator bool() const noexcept {
            return valid();
        }

        [[nodiscard]] entt::entity handle() const noexcept {
            return handle_;
        }

        [[nodiscard]] bool operator==(const Entity& other) const noexcept = default;

    private:
        entt::registry* registry_ = nullptr;
        entt::entity handle_ = entt::null;
    };

}