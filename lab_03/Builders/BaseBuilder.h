#pragma once

#include <memory>

#include "Component.h"

class BaseBuilder
{
protected:
    std::shared_ptr<Component> component_;
    size_t componentPart_ = 0;

    virtual std::shared_ptr<Component>buildComponent() = 0;
public:
    BaseBuilder() = default;

    virtual ~BaseBuilder() = default;

    std::shared_ptr<Component> getComponent();
};