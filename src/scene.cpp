#include "../include/hooray/ecs/scene.hpp"
#include <utility>

namespace hooray {

    Scene::Scene(std::string name)
        : name_(std::move(name)) {}

    Layer2D& Scene::create_layer2d() {
        auto layer = std::make_unique<Layer2D>(registry_);
        Layer2D& ref = *layer;
        layers2d_.push_back(std::move(layer));
        return ref;
    }

    void Scene::render() {
        for (auto& layer : layers2d_) {
            layer->render();
        }
    }

}