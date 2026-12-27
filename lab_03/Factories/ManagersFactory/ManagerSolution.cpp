#include "ManagerSolution.h"

ManagerSolution::ManagerSolution(std::initializer_list<std::pair<ManagerId, CreateCreator>> list)
{
    for (auto &&elem : list)
        registrateCreator(elem.first, elem.second);
}

bool ManagerSolution::registrateCreator(ManagerId id, CreateCreator factory)
{
    return callbacks.insert(CallBackMap::value_type(id, factory)).second;
}

bool ManagerSolution::unregistrateCreator(ManagerId id)
{
    return callbacks.erase(id) == 1;
}

std::shared_ptr<BaseManagerCreator> ManagerSolution::createCreator(ManagerId id)
{
    CallBackMap::const_iterator it = callbacks.find(id);

    return it != callbacks.end() ? std::shared_ptr<BaseManagerCreator>(it->second()) : nullptr;
}   