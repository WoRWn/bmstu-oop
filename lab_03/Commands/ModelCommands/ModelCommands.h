#pragma once

#include <memory>
#include <vector>

#include "BaseCommand.h"

#include "TransformManager.h"
#include "LoadManager.h"
#include "SceneManager.h"
#include "HistoryManager.h"

class BaseModelCommand : public BaseCommand
{
public:
    BaseModelCommand() = default;

    virtual ~BaseModelCommand() = default;
};

class RotateModelCommand final : public BaseModelCommand
{
    using Action = void (TransformManager::*)(size_t, const RotationParams &);
    using Pair = std::pair<std::shared_ptr<TransformManager>, Action>;
private:
    std::shared_ptr<TransformManager> manager_;
    size_t modelId_;
    RotationParams params_;

    Pair call_;
public:
    RotateModelCommand(size_t modelId, const RotationParams &params);

    ~RotateModelCommand() override = default;

    void execute() override;
};

class MoveModelCommand final : public BaseModelCommand
{
    using Action = void (TransformManager::*)(size_t, const MovingParams &);
    using Pair = std::pair<std::shared_ptr<TransformManager>, Action>;
private:
    std::shared_ptr<TransformManager> manager_;
    size_t modelId_;
    MovingParams params_;

    Pair call_;
public:
    MoveModelCommand(size_t modelId, const MovingParams &params);

    ~MoveModelCommand() override = default;

    void execute() override;
};

class ScaleModelCommand final : public BaseModelCommand
{
    using Action = void (TransformManager::*)(size_t, const ScalingParams &);
    using Pair = std::pair<std::shared_ptr<TransformManager>, Action>;
private:
    std::shared_ptr<TransformManager> manager_;
    size_t modelId_;
    ScalingParams params_;

    Pair call_;
public:
    ScaleModelCommand(size_t modelId, const ScalingParams &params);

    ~ScaleModelCommand() override = default;

    void execute() override;
};

class LoadModelCommand final : public BaseModelCommand
{
    using Action = void (LoadManager::*)(size_t, const LoadRequest &);
    using Pair = std::pair<std::shared_ptr<LoadManager>, Action>;
private:
    std::shared_ptr<LoadManager> manager_;
    size_t modelId_;
    LoadRequest req_;

    Pair call_;
public:
    LoadModelCommand(size_t modelId, const LoadRequest &req);

    ~LoadModelCommand() override = default;

    void execute() override;
};

class ComposeModelCommand final : public BaseModelCommand
{
    using Action = void (SceneManager::*)(const std::vector<size_t> &);
    using Pair = std::pair<std::shared_ptr<SceneManager>, Action>;
private:
    std::shared_ptr<SceneManager> manager_;
    std::vector<size_t> modelIds_;

    Pair call_;
public:
    ComposeModelCommand(std::vector<size_t> modelIds);

    ~ComposeModelCommand() override = default;

    void execute() override;  
};

class AddModelCommand final : public BaseModelCommand
{
    using Action = void (SceneManager::*)(std::shared_ptr<Component>);
    using Pair = std::pair<std::shared_ptr<SceneManager>, Action>;
private:
    std::shared_ptr<SceneManager> manager_;
    std::shared_ptr<Component> model_;

    Pair call_;
public:
    AddModelCommand(std::shared_ptr<Component>);

    ~AddModelCommand() override = default;

    void execute() override;    
};

class DecomposeModelCommand final : public BaseModelCommand
{
    using Action = std::vector<size_t> (SceneManager::*)(size_t);
    using Pair = std::pair<std::shared_ptr<SceneManager>, Action>;
private:
    std::shared_ptr<SceneManager> manager_;
    size_t modelId_;
    std::vector<size_t> &decomposedIds_;

    Pair call_;
public:
    DecomposeModelCommand(size_t modelId, std::vector<size_t> &decomposedIds);

    ~DecomposeModelCommand() override = default;

    void execute() override;
};

class RemoveModelCommand final : public BaseModelCommand
{
    using Action = void (SceneManager::*)(size_t);
    using Pair = std::pair<std::shared_ptr<SceneManager>, Action>;  
private:
    std::shared_ptr<SceneManager> manager_;
    size_t modelId_;

    Pair call_;
public:
    RemoveModelCommand(size_t model_);

    ~RemoveModelCommand() override = default;

    void execute() override;    
};

class RestoreStateModelCommand final : public BaseModelCommand
{
    using Action = void (HistoryManager::*)(size_t);
    using Pair = std::pair<std::shared_ptr<HistoryManager>, Action>;  
private:
    std::shared_ptr<HistoryManager> manager_;
    size_t modelId_;

    Pair call_;
public:
    RestoreStateModelCommand(size_t model_);

    ~RestoreStateModelCommand() override = default;

    void execute() override;    
};