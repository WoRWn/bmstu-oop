#pragma once

#include <memory>

#include "../../Concepts/Concepts.h"
#include "../../Managers/BaseManager.h"
#include "BaseManagerCreator.h"

template<Derivative<BaseManager> TManager>
requires NotAbstract<TManager>
class ConcreteManagerCreator : public BaseManagerCreator
{
public:
    ConcreteManagerCreator() = default;

    ~ConcreteManagerCreator() override = default;

    std::shared_ptr<BaseManager> createManager() const override
    {
        return TManager::getInstance();
    }
};