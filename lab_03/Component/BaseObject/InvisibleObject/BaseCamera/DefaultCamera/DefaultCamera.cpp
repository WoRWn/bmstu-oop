#include "DefaultCamera.h"
#include "DefaultCameraMemento.h"

DefaultCamera::DefaultCamera(const DefaultCamera &other)
{
    if (other.structure_)
    {
        structure_ = other.structure_->clone();
    }
}

DefaultCamera::DefaultCamera(DefaultCamera &&other)
{
    if (other.structure_)
    {
        structure_ = std::move(other.structure_);
    }
}

DefaultCamera &DefaultCamera::operator=(const DefaultCamera &other)
{
    if (this != &other)
    {
        if (other.structure_)
        {
            structure_ = other.structure_->clone();
        }
    }
    return *this;
}

DefaultCamera &DefaultCamera::operator=(DefaultCamera &&other)
{
    if (this != &other)
    {
        if (other.structure_)
        {
            structure_ = std::move(other.structure_);
        }
    }
    return *this;
}

std::optional<Vertex> DefaultCamera::getCenter() const
{
    return structure_->getViewPosition();
}

void DefaultCamera::accept(std::shared_ptr<BaseVisitor> visitor)
{
    visitor->visit(structure_);
}

std::unique_ptr<BaseMemento> DefaultCamera::createMemento() const
{
    auto memento = std::make_unique<DefaultCameraMemento>();
    memento->set(std::make_unique<DefaultCamera>(structure_->clone()));
    return memento;
}

void DefaultCamera::restoreMemento(std::unique_ptr<BaseMemento> memento)
{
    if (!memento)
        return;

    auto defaultCameraMemento = static_cast<DefaultCameraMemento *>(memento.get());
    auto componentPtr = defaultCameraMemento->get();

    if (!componentPtr)
        return;

    auto restoredCamera = std::unique_ptr<DefaultCamera>(static_cast<DefaultCamera *>(componentPtr.release()));
    *this = *restoredCamera;
}

std::shared_ptr<Component> DefaultCamera::clone() const
{
    if (!structure_)
        return std::make_shared<DefaultCamera>(nullptr);
    return std::make_shared<DefaultCamera>(structure_->clone());
}
