#pragma once

#include <memory>

#include "BaseVisitor.h"
#include "Component.h"

class BaseScene
{
protected:
    ComponentsMap components_;
public:
    using iterator = ComponentsMap::iterator;

    BaseScene() noexcept = default;
    virtual ~BaseScene() noexcept = 0;

    virtual iterator begin() noexcept = 0;
    virtual iterator end() noexcept = 0;

    virtual std::shared_ptr<Component> getComponent(size_t id) const = 0;
    virtual void addComponent(std::shared_ptr<Component> component) = 0;
    virtual void removeComponent(size_t id) = 0;

    virtual void clear() { components_.clear(); }

    virtual void accept(std::shared_ptr<BaseVisitor>) = 0;
};