#pragma once

#include <memory>

#include "BaseCamera.h"
#include "BaseCameraStructure.h"
#include "Memento.h"

class DefaultCamera : public BaseCamera
{
    friend class DrawVisitor;
private:
    std::shared_ptr<BaseCameraStructure> structure_;
public:
    DefaultCamera() = default;
    explicit DefaultCamera(std::shared_ptr<BaseCameraStructure> structure) noexcept : structure_(structure) {}
    explicit DefaultCamera(const DefaultCamera &other);
    DefaultCamera(DefaultCamera &&other);

    DefaultCamera &operator=(const DefaultCamera &other);
    DefaultCamera &operator=(DefaultCamera &&other);

    ~DefaultCamera() override = default;

    std::optional<Vertex> getCenter() const override;

    void accept(std::shared_ptr<BaseVisitor> visitor) override;

    std::unique_ptr<BaseMemento> createMemento() const override;
    void restoreMemento(std::unique_ptr<BaseMemento> memento) override;

    virtual std::shared_ptr<Component> clone() const override;
};
