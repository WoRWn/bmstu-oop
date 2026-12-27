#include "DrawManager.h"
#include "SceneManager.h"
#include "ManagersContainer.h"
#include "CameraManager.h"
#include "DrawVisitor.h"
#include "DefaultCenterStrategy.h"
#include "DefaultProjectionStrategy.h"
#include "ZBufferStrategy.h"

std::shared_ptr<DrawManager> DrawManager::getInstance()
{
    class Proxy : public DrawManager {};
    static std::shared_ptr<DrawManager> instance = std::make_shared<Proxy>();
    return instance;
}

void DrawManager::setPainter(std::shared_ptr<BasePainter> painter)
{
    painter_ = painter;
}

void DrawManager::draw()
{
    if (!painter_)
        return;

    auto sceneManager = ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE);

    if (!sceneManager)
        return;

    auto cameraManager = ManagersContainer::getInstance()->getManager<CameraManager>(ManagerId::CAMERA);
    
    painter_->clearScene();

    auto visitor = std::make_shared<DrawVisitor>(
        cameraManager ? cameraManager->getActiveCamera() : nullptr,
        painter_,
        std::make_shared<DefaultCenterStrategy>(),
        std::make_shared<DefaultProjectionStrategy>(),
        std::make_shared<ZBufferStrategy>(),
        removeHiddenLines_);

    auto scene = sceneManager->getScene();
    if (scene)
        scene->accept(visitor);
}
