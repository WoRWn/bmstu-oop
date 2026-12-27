#pragma once 

#include <memory>

#include "BaseDirector.h"

class BaseModelDirector : public BaseDirector
{
public:
    BaseModelDirector() : BaseDirector() {}
    virtual ~BaseModelDirector() = default;

    virtual std::shared_ptr<Component> create() const = 0;
};