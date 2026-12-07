#include "../../include/hooray/core/scene.hpp"
#include <utility>

namespace hooray {
    Scene::Scene(std::string name, const AssetManager *assets)
        : name_(std::move(name)), assets_(assets) {
    }

    Layer2D &Scene::create_layer2d() {
        auto layer = std::make_unique<Layer2D>(registry_, assets_);
        Layer2D &ref = *layer;
        layers2d_.push_back(std::move(layer));
        return ref;
    }

    void Scene::update(const float dt) const {
        for (auto &layer: layers2d_) {
            layer->update(dt);
        }
    }

    void Scene::render() const {
        for (auto &layer: layers2d_) {
            layer->render();
        }
    }
}
