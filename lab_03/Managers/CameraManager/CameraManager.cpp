#include "CameraManager.h"
#include "SceneManager.h"
#include "ManagersContainer.h"
#include "CameraManagerExceptions.h"

std::shared_ptr<CameraManager> CameraManager::getInstance()
{
    class Proxy : public CameraManager {};
    static std::shared_ptr<CameraManager> instance = std::make_shared<Proxy>();
    return instance;
}

std::shared_ptr<BaseCamera> CameraManager::getActiveCamera() const
{
    return activeCamera_;
}

size_t CameraManager::getActiveCameraId() const noexcept
{
    return activeCameraId_;
}

void CameraManager::setActiveCamera(size_t id)
{   
    auto sceneManager = ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE);
    if (!sceneManager)
        throw CameraManagerException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    auto component = sceneManager->getComponent(id);
    auto camera = std::static_pointer_cast<BaseCamera>(component);
    if (!camera)
        throw CameraManagerInvalidIdException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    activeCamera_ = camera;
    activeCameraId_ = id;
}
