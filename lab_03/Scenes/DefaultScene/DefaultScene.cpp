#include "DefaultScene.h"
#include "SceneExceptions.h"

DefaultScene::~DefaultScene() noexcept = default;

DefaultScene::iterator DefaultScene::begin() noexcept
{
    return components_.begin();
}

DefaultScene::iterator DefaultScene::end() noexcept
{
    return components_.end();
}

std::shared_ptr<Component> DefaultScene::getComponent(size_t id) const
{
    try
    {
        return components_.at(id);
    }
    catch (const std::out_of_range &ex)
    {
        throw SceneIdOutOfRangeException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    }
}

void DefaultScene::addComponent(std::shared_ptr<Component> component)
{
    if (!component)
        return;
    components_.insert({nextId_++, component});
}

void DefaultScene::removeComponent(size_t id) noexcept
{
    components_.erase(id);
}

void DefaultScene::accept(std::shared_ptr<BaseVisitor> visitor)
{
    for (auto &[id, component] : components_)
        component->accept(visitor);
}