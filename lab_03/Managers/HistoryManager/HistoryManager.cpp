#include "HistoryManager.h"
#include "Caretaker.h"
#include "SceneManager.h"
#include "ManagersContainer.h"

std::shared_ptr<HistoryManager> HistoryManager::getInstance()
{
    class Proxy : public HistoryManager {};
    static std::shared_ptr<HistoryManager> instance = std::make_shared<Proxy>();
    if (!instance->caretaker_)
        instance->caretaker_ = std::make_unique<Caretaker>();
    return instance;
}

bool HistoryManager::hasState(size_t id) const
{
    return caretaker_ && caretaker_->hasMemento(id);
}

void HistoryManager::saveState(size_t id)
{
    auto sceneManager = ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE);
    
    if (!sceneManager)
        return;

    auto component = sceneManager->getComponent(id);

    if (!component)
        return;

    caretaker_->setMemento(id, component->createMemento());
}

void HistoryManager::restoreState(size_t id)
{
    auto sceneManager = ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE);
    
    if (!sceneManager)
        return;

    auto component = sceneManager->getComponent(id);

    if (!component)
        return;

    component->restoreMemento(caretaker_->getMemento(id));
}

void HistoryManager::clearHistory() noexcept
{
    if (caretaker_)
        caretaker_->clear();
}
