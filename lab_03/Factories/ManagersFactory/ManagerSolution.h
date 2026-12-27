#pragma once 

#include <functional>
#include <map>
#include <memory>
#include <initializer_list>
#include "Id.h"
#include "BaseManagerCreator.h"

using CreateCreator = std::function<std::shared_ptr<BaseManagerCreator>()>;
using CallBackMap = std::map<ManagerId, CreateCreator>;

class ManagerSolution
{
private:
    CallBackMap callbacks;
public:
    ManagerSolution() = default;
    ManagerSolution(std::initializer_list<std::pair<ManagerId, CreateCreator>> list);

    bool registrateCreator(ManagerId id, CreateCreator factory);
    bool unregistrateCreator(ManagerId id);

    std::shared_ptr<BaseManagerCreator> createCreator(ManagerId id);
};