#include "BuilderSolution.h"

bool BuilderSolution::registrateCreator(ComponentType kind, StructureType structureType, CreateCreator factory)
{
    const Pair pair = {kind, structureType};

    if (!factory || callbacks_.contains(pair))
        return false;

    callbacks_[pair] = factory;
    return true;
}

std::unique_ptr<BaseBuilderCreator> BuilderSolution::createCreator(ComponentType kind, StructureType structureType) const
{
    const Pair pair = {kind, structureType};

    if (!callbacks_.contains(pair))
        return nullptr;

    return callbacks_.at(pair)();
}