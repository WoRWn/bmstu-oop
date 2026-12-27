#include "SceneManager.h"
#include "Component.h"
#include "Composite.h"
#include "DefaultScene.h"
#include <exception>
#include <limits>
#include <set>

SceneManager::SceneManager() : scene_(DefaultScene::getInstance()) {}

std::shared_ptr<SceneManager> SceneManager::getInstance()
{
    class Proxy : public SceneManager {};
    static std::shared_ptr<SceneManager> instance = std::make_shared<Proxy>();
    return instance;
}

std::shared_ptr<BaseScene> SceneManager::getScene()
{
    return scene_;
}

void SceneManager::setScene(std::shared_ptr<BaseScene> newScene)
{
    if (newScene)
        scene_ = std::move(newScene);
}

std::shared_ptr<Component> SceneManager::getComponent(size_t id)
{
    if (!scene_)
        return nullptr;
    try
    {
        return scene_->getComponent(id);
    }
    catch (const std::exception&)
    {
        return nullptr;
    }
    return nullptr;
}



void SceneManager::addComponent(std::shared_ptr<Component> component)
{
    if (scene_ && component)
        scene_->addComponent(component);
}

void SceneManager::removeComponent(size_t id)
{
    if (scene_)
        scene_->removeComponent(id);
}

void SceneManager::composeComponents(const std::vector<size_t> &ids)
{
    if (!scene_ || ids.size() < 2)
        return;

    auto composite = std::make_shared<Composite>();
    std::vector<size_t> composedIds;

    size_t added = 0;
    for (const auto id : ids)
    {
        auto component = scene_->getComponent(id);

        if (!component || !component->isVisible())
            continue;

        composite->add({component});
        composedIds.push_back(id);
        ++added;
    }

    if (added < 2)
        return;

    scene_->addComponent(composite);

    for (const auto id : composedIds)
        scene_->removeComponent(id);
}

std::vector<size_t> SceneManager::decomposeComponent(size_t id)
{
    std::vector<size_t> newIds;

    if (!scene_)
        return newIds;

    auto component = getComponent(id);
    if (!component || !component->isComposite())
        return newIds;

    std::vector<std::shared_ptr<Component>> children;
    for (auto it = component->cbegin(); it != component->cend(); ++it)
    {
        if (it->second)
            children.push_back(it->second);
    }

    if (children.empty())
    {
        scene_->removeComponent(id);
        return newIds;
    }

    for (const auto &child : children)
    {
        std::set<size_t> beforeIds;
        for (auto it = scene_->begin(); it != scene_->end(); ++it)
            beforeIds.insert(it->first);

        scene_->addComponent(child);

        size_t addedId = std::numeric_limits<size_t>::max();
        for (auto it = scene_->begin(); it != scene_->end(); ++it)
        {
            if (!beforeIds.contains(it->first) && it->second == child)
            {
                addedId = it->first;
                break;
            }
        }

        if (addedId != std::numeric_limits<size_t>::max())
            newIds.push_back(addedId);
    }

    scene_->removeComponent(id);
    return newIds;
}


void SceneManager::clear()
{
    if (scene_)
        scene_->clear();
}
