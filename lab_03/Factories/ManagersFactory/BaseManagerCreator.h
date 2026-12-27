#pragma once

#include <memory>

#include "../../Managers/BaseManager.h"

class BaseManagerCreator
{
public:
    BaseManagerCreator() = default;

    virtual ~BaseManagerCreator() = default;

    virtual std::shared_ptr<BaseManager> createManager() const = 0;
};