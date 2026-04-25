#pragma once

#include <memory>

#include "BaseCommand.h"

#include "DrawManager.h"

class BaseSceneCommand : public BaseCommand
{
public:
    BaseSceneCommand() = default;

    virtual ~BaseSceneCommand() = default;

    virtual void execute() = 0;
};

class DrawSceneCommand final : public BaseSceneCommand
{
    using Action = void (DrawManager::*)();
    using Pair = std::pair<std::shared_ptr<DrawManager>, Action>;
private:
    std::shared_ptr<DrawManager> manager_;

    Pair call_;
public:
    DrawSceneCommand();

    ~DrawSceneCommand() override = default;

    void execute() override;
};
