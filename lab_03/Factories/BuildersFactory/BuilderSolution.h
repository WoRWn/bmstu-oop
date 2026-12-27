#pragma once

#include "BuilderCreators.h"
#include "Id.h"

#include <map>
#include <memory>
#include <utility>

class BuilderSolution 
{
public:
    using Pair = std::pair<ComponentType, StructureType>;
    using CreateCreator = std::unique_ptr<BaseBuilderCreator>(*)();
    using CallBackMap = std::map<Pair, CreateCreator>;
private:
    CallBackMap callbacks_;
public:
    BuilderSolution() = default;
    ~BuilderSolution() = default;

    bool registrateCreator(ComponentType componentType, StructureType structureType, CreateCreator factory);
    std::unique_ptr<BaseBuilderCreator> createCreator(ComponentType componentType, StructureType structureType) const;
};