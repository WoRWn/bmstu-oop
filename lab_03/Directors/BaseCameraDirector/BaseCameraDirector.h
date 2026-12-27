#pragma once 

#include <memory>

#include "BaseDirector.h"

class BaseCameraDirector : public BaseDirector
{
public:
    BaseCameraDirector() : BaseDirector() {}
    virtual ~BaseCameraDirector() = default;

    virtual std::shared_ptr<Component> create() const = 0;
};