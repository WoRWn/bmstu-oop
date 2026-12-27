#pragma once

#include <memory>
#include <cstddef>

#include "BaseCommand.h"

#include "TransformManager.h"
#include "LoadManager.h"
#include "SceneManager.h"
#include "CameraManager.h"

class BaseCameraCommand : public BaseCommand
{
public:
    BaseCameraCommand() = default;

    virtual ~BaseCameraCommand() = default;

    virtual void execute() = 0;
};

class RotateCameraCommand final : public BaseCameraCommand
{
    using Action = void (TransformManager::*)(size_t, const RotationParams &);
    using Pair = std::pair<std::shared_ptr<TransformManager>, Action>;
private:
    std::shared_ptr<TransformManager> manager_;
    size_t cameraId_;
    RotationParams params_;

    Pair call_;
public:
    RotateCameraCommand(size_t cameraId, const RotationParams &params);

    ~RotateCameraCommand() override = default;

    void execute() override;
};

class MoveCameraCommand final : public BaseCameraCommand
{
    using Action = void (TransformManager::*)(size_t, const MovingParams &);
    using Pair = std::pair<std::shared_ptr<TransformManager>, Action>;    
private:
    std::shared_ptr<TransformManager> manager_;
    size_t cameraId_;
    MovingParams params_;

    Pair call_;  
public:
    MoveCameraCommand(size_t cameraId, const MovingParams &params);

    ~MoveCameraCommand() override = default;

    void execute() override;
};

class LoadCameraCommand final : public BaseCameraCommand
{
    using Action = void (LoadManager::*)(size_t, const LoadRequest &);
    using Pair = std::pair<std::shared_ptr<LoadManager>, Action>;
private:
    std::shared_ptr<LoadManager> manager_;
    size_t cameraId_;
    LoadRequest req_;

    Pair call_;
public:
    LoadCameraCommand(size_t cameraId, const LoadRequest &req);

    ~LoadCameraCommand() override = default;

    void execute() override;
};

class AddCameraCommand final : public BaseCameraCommand
{
    using Action = void (SceneManager::*)(std::shared_ptr<Component>);
    using Pair = std::pair<std::shared_ptr<SceneManager>, Action>;
private:
    std::shared_ptr<SceneManager> manager_;
    std::shared_ptr<Component> camera_;

    Pair call_;
public:
    AddCameraCommand(std::shared_ptr<Component>);

    ~AddCameraCommand() override = default;

    void execute() override;    
};

class RemoveCameraCommand final : public BaseCameraCommand
{
    using Action = void (SceneManager::*)(size_t);
    using Pair = std::pair<std::shared_ptr<SceneManager>, Action>;  
private:
    std::shared_ptr<SceneManager> manager_;
    size_t cameraId_;

    Pair call_;
public:
    RemoveCameraCommand(size_t cameraId);

    ~RemoveCameraCommand() override = default;

    void execute() override;    
};

class SetActiveCameraCommand final : public BaseCameraCommand
{
    using Action = void (CameraManager::*)(size_t);
    using Pair = std::pair<std::shared_ptr<CameraManager>, Action>;   
private:
    std::shared_ptr<CameraManager> manager_;
    size_t cameraId_;

    Pair call_;
public:
    SetActiveCameraCommand(size_t cameraId);

    ~SetActiveCameraCommand() override = default;

    void execute() override; 
};

class GetActiveCameraIdCommand final : public BaseCameraCommand
{
    using Action = size_t (CameraManager::*)() const;
    using Pair = std::pair<std::shared_ptr<CameraManager>, Action>;   
private:
    std::shared_ptr<CameraManager> manager_;
    size_t activeCameraId_;

    Pair call_;
public:
    GetActiveCameraIdCommand(size_t &activeCameraId);

    ~GetActiveCameraIdCommand() override = default;

    void execute() override; 
};