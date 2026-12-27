#pragma once

#include "Component.h"

class BaseObject : public Component
{
public:
    virtual ~BaseObject() noexcept = default;
};
