#include "ManagersContainer.h"

void ManagersContainer::registerManager(ManagerId id, std::shared_ptr<BaseManager> manager)
{
    if (!manager)
        throw InvalidManagerException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    managers[id] = manager;
}

std::shared_ptr<BaseManager> ManagersContainer::getManager(ManagerId id) const
{
    auto it = managers.find(id);
    if (it == managers.end())
        return nullptr;
    return it->second;
}

bool ManagersContainer::hasManager(ManagerId id) const
{
    return managers.find(id) != managers.end();
}
