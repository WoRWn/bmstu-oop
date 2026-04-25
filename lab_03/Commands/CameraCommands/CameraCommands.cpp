#include "CameraCommands.h"
#include "ManagersContainer.h"

RotateCameraCommand::RotateCameraCommand(size_t cameraId, const RotationParams& params) :
    manager_(ManagersContainer::getInstance()->getManager<TransformManager>(ManagerId::TRANSFORM)), 
    cameraId_(cameraId), 
    params_(params),
    call_(manager_, &TransformManager::rotateComponent) 
{
}

void RotateCameraCommand::execute()
{
    ((*call_.first).*call_.second)(cameraId_, params_);
}

// MoveCameraCommand
MoveCameraCommand::MoveCameraCommand(size_t cameraId, const MovingParams& params) :
    manager_(ManagersContainer::getInstance()->getManager<TransformManager>(ManagerId::TRANSFORM)), 
    cameraId_(cameraId), 
    params_(params),
    call_(manager_, &TransformManager::moveComponent) 
{
}

void MoveCameraCommand::execute()
{
    ((*call_.first).*call_.second)(cameraId_, params_);
}

LoadCameraCommand::LoadCameraCommand(size_t cameraId, const LoadRequest &req) :
    manager_(ManagersContainer::getInstance()->getManager<LoadManager>(ManagerId::LOAD)), 
    cameraId_(cameraId), 
    req_(req),
    call_(manager_, &LoadManager::loadComponent)
{
}

void LoadCameraCommand::execute()
{
    ((*call_.first).*call_.second)(cameraId_, req_);
}

AddCameraCommand::AddCameraCommand(std::shared_ptr<Component> camera) :
    manager_(ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE)), 
    camera_(camera),
    call_(manager_, &SceneManager::addComponent) 
{
}

void AddCameraCommand::execute()
{
    ((*call_.first).*call_.second)(camera_);
}

RemoveCameraCommand::RemoveCameraCommand(size_t cameraId) :
    manager_(ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE)), 
    cameraId_(cameraId),
    call_(manager_, &SceneManager::removeComponent)
{
}

void RemoveCameraCommand::execute()
{
    ((*call_.first).*call_.second)(cameraId_);
}

SetActiveCameraCommand::SetActiveCameraCommand(size_t cameraId) :
    manager_(ManagersContainer::getInstance()->getManager<CameraManager>(ManagerId::CAMERA)), 
    cameraId_(cameraId),
    call_(manager_, &CameraManager::setActiveCamera) 
{
}

void SetActiveCameraCommand::execute()
{
    ((*call_.first).*call_.second)(cameraId_);
}

GetActiveCameraIdCommand::GetActiveCameraIdCommand(size_t &cameraId) :
    manager_(ManagersContainer::getInstance()->getManager<CameraManager>(ManagerId::CAMERA)), 
    activeCameraId_(cameraId),
    call_(manager_, &CameraManager::getActiveCameraId)
{
}

void GetActiveCameraIdCommand::execute()
{
    activeCameraId_ = ((*call_.first).*call_.second)();
}