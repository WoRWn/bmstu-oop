#pragma once

#include "InvisibleObject.h"

class BaseCamera : public InvisibleObject
{
public:
    virtual ~BaseCamera() = default;

    virtual void accept(std::shared_ptr<BaseVisitor>) = 0;
};