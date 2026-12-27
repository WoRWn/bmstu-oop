#pragma once

#include "VisibleObject.h"

class BaseModel : public VisibleObject
{
public:
    virtual ~BaseModel() = default;

    virtual void accept(std::shared_ptr<BaseVisitor> visitor) = 0;
};