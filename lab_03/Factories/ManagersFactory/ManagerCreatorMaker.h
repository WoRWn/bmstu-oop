#pragma once

#include <memory>

#include "Concepts.h"
#include "BaseManager.h"
#include "ConcreteManagerCreator.h"

class ManagerCreatorMaker
{
public:
    template<Derivative<BaseManager> TManager>
    requires NotAbstract<TManager>
    static std::shared_ptr<BaseManagerCreator> createManagerCreator()
    {
        return std::make_shared<ConcreteManagerCreator<TManager>>();
    }
};