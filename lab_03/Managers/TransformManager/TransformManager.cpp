#include "TransformManager.h"
#include "SceneManager.h"
#include "ManagersContainer.h"
#include "HistoryManager.h"
#include "MoveVisitor.h"
#include "ScaleVisitor.h"
#include "RotateVisitor.h"

std::shared_ptr<TransformManager> TransformManager::getInstance()
{
    class Proxy : public TransformManager {};
    static std::shared_ptr<TransformManager> instance = std::make_shared<Proxy>();
    return instance;
}

void TransformManager::moveComponent(size_t id, const MovingParams &params)
{
    auto sceneManager = ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE);

    if (!sceneManager)
        return;

    auto component = sceneManager->getComponent(id);

    if (!component)
        return;

    auto historyManager = ManagersContainer::getInstance()->getManager<HistoryManager>(ManagerId::HISTORY);

    if (historyManager)
        historyManager->saveState(id);

    component->accept(std::make_shared<MoveVisitor>(params));
}

void TransformManager::rotateComponent(size_t id, const RotationParams &params)
{
    auto sceneManager = ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE);

    if (!sceneManager)
        return;

    auto component = sceneManager->getComponent(id);

    if (!component)
        return;

    auto historyManager = ManagersContainer::getInstance()->getManager<HistoryManager>(ManagerId::HISTORY);

    const bool isCamera = !component->isVisible() && !component->isComposite();

    if (historyManager)
        historyManager->saveState(id);

    if (isCamera)
    {
        component->accept(std::make_shared<RotateVisitor>(params));
        return;
    }

    auto center = component->getCenter();

    if (!center)
        return;

    RotationParams centeredParams(center->getX(), center->getY(), center->getZ(), params.getAlpha(), params.getBeta(), params.getGamma());
    component->accept(std::make_shared<RotateVisitor>(centeredParams));
}

void TransformManager::scaleComponent(size_t id, const ScalingParams &params)
{
    auto sceneManager = ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE);

    if (!sceneManager)
        return;

    auto component = sceneManager->getComponent(id);

    if (!component)
        return;

    auto historyManager = ManagersContainer::getInstance()->getManager<HistoryManager>(ManagerId::HISTORY);

    const bool isCamera = !component->isVisible() && !component->isComposite();

    if (isCamera)
        return;

    if (historyManager)
        historyManager->saveState(id);

    auto center = component->getCenter();

    if (!center)
        return;

    ScalingParams centeredParams(center->getX(), center->getY(), center->getZ(), params.getKx(), params.getKy(), params.getKz());
    component->accept(std::make_shared<ScaleVisitor>(centeredParams));
}
