#pragma once

#include <memory>

#include "BaseManager.h"
#include "BaseScene.h"

class SceneManager : public BaseManager
{
private:
    std::shared_ptr<BaseScene> scene_;

    SceneManager();
public: 
    static std::shared_ptr<SceneManager> getInstance();

    SceneManager(const SceneManager &other) = delete;
    SceneManager &operator=(const SceneManager &other) = delete;

    ~SceneManager() = default;

    std::shared_ptr<Component> getComponent(size_t id);
    void addComponent(std::shared_ptr<Component> component);
    void removeComponent(size_t id);

    std::shared_ptr<BaseScene> getScene();
    void setScene(std::shared_ptr<BaseScene>);

    void composeComponents(const std::vector<size_t> &ids);
    std::vector<size_t> decomposeComponent(size_t id);

    void clear();
};
