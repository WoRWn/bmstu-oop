#pragma once

#include "Id.h"
#include "DirectorCreators.h"

#include <initializer_list>
#include <map>
#include <memory>
#include <utility>

class DirectorSolution 
{
private:
    using CreateCreator = std::unique_ptr<BaseDirectorCreator>(*)();
    using CallBackMap = std::map<ComponentType, CreateCreator>;
    CallBackMap callbacks_;
public:
    DirectorSolution() = default;
    DirectorSolution(std::initializer_list<std::pair<ComponentType, CreateCreator>>);

    ~DirectorSolution() = default;

    bool registrateCreator(ComponentType componentType, CreateCreator factory);
    std::unique_ptr<BaseDirectorCreator> createCreator(ComponentType componentType) const;
};