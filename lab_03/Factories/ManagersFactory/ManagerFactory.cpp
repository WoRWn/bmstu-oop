#include "ManagerFactory.h"
#include <vector>

#include "ManagerCreatorMaker.h"
#include "CameraManager.h"
#include "DrawManager.h"
#include "SceneManager.h"
#include "TransformManager.h"
#include "HistoryManager.h"
#include "LoadManager.h"

ManagerFactory::ManagerFactory()
    : container_(ManagersContainer::getInstance()),
      solution_(std::make_unique<ManagerSolution>())
{
    registerCreators();
    instantiateManagers();
}

void ManagerFactory::registerCreators()
{
    solution_->registrateCreator(ManagerId::CAMERA, 
        []() { return ManagerCreatorMaker::createManagerCreator<CameraManager>(); });
    solution_->registrateCreator(ManagerId::DRAW,
        []() { return ManagerCreatorMaker::createManagerCreator<DrawManager>(); });
    solution_->registrateCreator(ManagerId::SCENE,
        []() { return ManagerCreatorMaker::createManagerCreator<SceneManager>(); });
    solution_->registrateCreator(ManagerId::TRANSFORM,
        []() { return ManagerCreatorMaker::createManagerCreator<TransformManager>(); });
    solution_->registrateCreator(ManagerId::HISTORY,
        []() { return ManagerCreatorMaker::createManagerCreator<HistoryManager>(); });
    solution_->registrateCreator(ManagerId::LOAD,
        []() { return ManagerCreatorMaker::createManagerCreator<LoadManager>(); });
}

void ManagerFactory::instantiateManagers()
{
    const std::vector<ManagerId> managerIds = {
        ManagerId::LOAD,
        ManagerId::CAMERA,
        ManagerId::DRAW,
        ManagerId::TRANSFORM,
        ManagerId::SCENE,
        ManagerId::HISTORY
    };

    for (ManagerId id : managerIds)
    {
        auto creator = solution_->createCreator(id);
        if (creator)
        {
            auto manager = creator->createManager();
            if (manager)
                container_->registerManager(id, manager);
        }
    }
}

std::shared_ptr<BaseManager> ManagerFactory::getManager(ManagerId id) const
{
    return container_->getManager(id);
}