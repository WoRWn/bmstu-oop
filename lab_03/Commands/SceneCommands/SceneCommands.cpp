#include "SceneCommands.h"
#include "ManagersContainer.h"

DrawSceneCommand::DrawSceneCommand() :
    manager_(ManagersContainer::getInstance()->getManager<DrawManager>(ManagerId::DRAW)),
    call_(manager_, &DrawManager::draw) {}

void DrawSceneCommand::execute()
{
    ((*call_.first).*call_.second)();
}
