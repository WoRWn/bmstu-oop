#pragma once

#include "ManagersContainer.h"
#include "ManagersContainerExceptions.h"

template<typename TManager>
std::shared_ptr<TManager> ManagersContainer::getManager(ManagerId id) const
{
    auto manager = getManager(id);
    if (!manager)
        throw ManagerNotFoundException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    auto casted = std::static_pointer_cast<TManager>(manager);
    if (!casted)
        throw ManagerCastFailedException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    return casted;
}