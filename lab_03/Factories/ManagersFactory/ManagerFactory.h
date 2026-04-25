#pragma once

#include <memory>
#include "Id.h"
#include "BaseManager.h"
#include "ManagersContainer.h"
#include "ManagerSolution.h"

class ManagerFactory
{
private:
    std::shared_ptr<ManagersContainer> container_;
    std::unique_ptr<ManagerSolution> solution_;

    void registerCreators();
    void instantiateManagers();

public:
    ManagerFactory();
    ~ManagerFactory() = default;

    std::shared_ptr<BaseManager> getManager(ManagerId id) const;

    template<typename TManager>
    std::shared_ptr<TManager> getManager(ManagerId id)
    {
        return container_->getManager<TManager>(id);
    }
};
