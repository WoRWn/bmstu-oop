#include "Memento.h"
#include "Component.h"

BaseMemento::~BaseMemento() = default;

void BaseMemento::set(std::unique_ptr<Component> component)
{
    component_ = std::move(component);
}

std::unique_ptr<Component> BaseMemento::get()
{
    return std::move(component_);
}
