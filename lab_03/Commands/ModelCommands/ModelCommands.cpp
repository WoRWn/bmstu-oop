#include "ModelCommands.h"
#include "ManagersContainer.h"

RotateModelCommand::RotateModelCommand(size_t modelId, const RotationParams& params) :
    manager_(ManagersContainer::getInstance()->getManager<TransformManager>(ManagerId::TRANSFORM)), 
    modelId_(modelId), 
    params_(params),
    call_(manager_, &TransformManager::rotateComponent)
{
}

void RotateModelCommand::execute()
{
    ((*call_.first).*call_.second)(modelId_, params_);
}

MoveModelCommand::MoveModelCommand(size_t modelId, const MovingParams& params) :
    manager_(ManagersContainer::getInstance()->getManager<TransformManager>(ManagerId::TRANSFORM)), 
    modelId_(modelId), 
    params_(params),
    call_(manager_, &TransformManager::moveComponent)
{
}

void MoveModelCommand::execute()
{
    ((*call_.first).*call_.second)(modelId_, params_);
}

ScaleModelCommand::ScaleModelCommand(size_t modelId, const ScalingParams& params) :
    manager_(ManagersContainer::getInstance()->getManager<TransformManager>(ManagerId::TRANSFORM)), 
    modelId_(modelId), 
    params_(params),
    call_(manager_, &TransformManager::scaleComponent)
{
}

void ScaleModelCommand::execute()
{
    ((*call_.first).*call_.second)(modelId_, params_);
}

LoadModelCommand::LoadModelCommand(size_t modelId, const LoadRequest &req) :
    manager_(ManagersContainer::getInstance()->getManager<LoadManager>(ManagerId::LOAD)), 
    modelId_(modelId), 
    req_(req),
    call_(manager_, &LoadManager::loadComponent)
{
}

void LoadModelCommand::execute()
{
    ((*call_.first).*call_.second)(modelId_, req_);
}    

ComposeModelCommand::ComposeModelCommand(std::vector<size_t> modelIds) :
    manager_(ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE)), 
    modelIds_(modelIds),
    call_(manager_, &SceneManager::composeComponents)
{
}

void ComposeModelCommand::execute()
{
    ((*call_.first).*call_.second)(modelIds_);
}

AddModelCommand::AddModelCommand(std::shared_ptr<Component> model) :
    manager_(ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE)), 
    model_(model),
    call_(manager_, &SceneManager::addComponent)
{
}

void AddModelCommand::execute()
{
    ((*call_.first).*call_.second)(model_);
}

DecomposeModelCommand::DecomposeModelCommand(size_t modelId, std::vector<size_t> &decomposedIds) :
    manager_(ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE)),
    modelId_(modelId),
    decomposedIds_(decomposedIds),
    call_(manager_, &SceneManager::decomposeComponent)
{
}

void DecomposeModelCommand::execute()
{
    decomposedIds_ = ((*call_.first).*call_.second)(modelId_);
}

RemoveModelCommand::RemoveModelCommand(size_t modelId) :
    manager_(ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE)), 
    modelId_(modelId),
    call_(manager_, &SceneManager::removeComponent)
{
}

void RemoveModelCommand::execute()
{
    ((*call_.first).*call_.second)(modelId_);
}

RestoreStateModelCommand::RestoreStateModelCommand(size_t modelId) :
    manager_(ManagersContainer::getInstance()->getManager<HistoryManager>(ManagerId::HISTORY)), 
    modelId_(modelId),
    call_(manager_, &HistoryManager::restoreState)
{
}

void RestoreStateModelCommand::execute()
{
    ((*call_.first).*call_.second)(modelId_);
}