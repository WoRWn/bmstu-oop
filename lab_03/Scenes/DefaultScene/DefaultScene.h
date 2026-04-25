#pragma once

#include <memory>

#include "BaseVisitor.h"
#include "Component.h"
#include "BaseScene.h"

class DefaultScene : public BaseScene
{
private:
    size_t nextId_ = 0;
    DefaultScene() = default;
public:
    DefaultScene(const DefaultScene &other) = delete;
    DefaultScene &operator=(const DefaultScene &other) = delete;

    static std::shared_ptr<DefaultScene> getInstance()
    {
        class Proxy : public DefaultScene {};
        static std::shared_ptr<DefaultScene> instance = std::make_shared<Proxy>();
        return instance;
    }

    ~DefaultScene() noexcept override = 0;

    iterator begin() noexcept override;
    iterator end() noexcept override;

    std::shared_ptr<Component> getComponent(size_t id) const override;
    void addComponent(std::shared_ptr<Component> component) override;
    void removeComponent(size_t id) noexcept override;

    void accept(std::shared_ptr<BaseVisitor> visitor) override;
};