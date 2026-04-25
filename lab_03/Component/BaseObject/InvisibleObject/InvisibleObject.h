#pragma once

#include "BaseObject.h"

class InvisibleObject : public BaseObject
{
public:
    virtual ~InvisibleObject() noexcept = default;

    bool isVisible() const noexcept override{ return false; }
};