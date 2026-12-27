#include "DirectorSolution.h"

DirectorSolution::DirectorSolution(std::initializer_list<std::pair<ComponentType, CreateCreator>> list) : callbacks_()
{
    for (const auto& item : list)
        callbacks_[item.first] = item.second;
}

bool DirectorSolution::registrateCreator(ComponentType componentType, CreateCreator factory)
{
    if (!factory || callbacks_.contains(componentType))
        return false;
    callbacks_[componentType] = factory;
    return true;
}

std::unique_ptr<BaseDirectorCreator> DirectorSolution::createCreator(ComponentType componentType) const
{
    if (!callbacks_.contains(componentType))
        return nullptr;
    return callbacks_.at(componentType)();
}