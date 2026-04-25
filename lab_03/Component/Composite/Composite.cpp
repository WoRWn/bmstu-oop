#include "Composite.h"
#include "CompositeMemento.h"
#include <cstdarg>

Composite::Composite(ComponentPtr first, ...) 
{
    if (!first)
        return;

    components_[components_.size()] = std::move(first);

    va_list args;
    va_start(args, first);
    while (auto* raw = va_arg(args, Component*))
        components_[components_.size()] = ComponentPtr(raw);
    va_end(args);
}

Composite::Composite(const Composite& other)
{
    for (const auto& component : other.components_)
    {
        auto cloned = component.second ? component.second->clone() : nullptr;
        if (cloned)
            components_[components_.size()] = cloned;
    }
}

Composite::Composite(Composite&& other) : components_(std::move(other.components_)) {}

Composite& Composite::operator=(const Composite& other)
{
    if (this != &other)
    {
        components_.clear();
        for (const auto& component : other.components_)
        {
            auto cloned = component.second ? component.second->clone() : nullptr;
            if (cloned)
                components_[components_.size()] = cloned;
        }
    }
    return *this;
}

Composite& Composite::operator=(Composite&& other)
{
    if (this != &other)
        components_ = std::move(other.components_);

    return *this;
}


bool Composite::add(std::initializer_list<ComponentPtr> list)
{
    for (auto&& component : list)
        if (component)
            components_[components_.size()] = component;
    return true;
}

bool Composite::remove(const_iterator &it) noexcept
{
    if (it == components_.end())
        return false;

    components_.erase(it);
    return true;
}

Composite::iterator Composite::begin() 
{
    return const_cast<Composite*>(this)->components_.begin();
}

Composite::iterator Composite::end() 
{
    return const_cast<Composite*>(this)->components_.end();
}

Composite::const_iterator Composite::cbegin() const
{
    return components_.cbegin();
}

Composite::const_iterator Composite::cend() const
{
    return components_.cend();
}

std::optional<Vertex> Composite::getCenter() const
{
    Vertex sum(0.0, 0.0, 0.0);
    size_t count = 0;
    for (auto it = components_.cbegin(); it != components_.cend(); ++it)
    {
        auto center = it->second ? it->second->getCenter() : std::nullopt;
        if (!center)
            continue;
        sum += *center;
        ++count;
    }
    if (count == 0)
        return std::nullopt;
    sum.setX(sum.getX() / static_cast<double>(count));
    sum.setY(sum.getY() / static_cast<double>(count));
    sum.setZ(sum.getZ() / static_cast<double>(count));
    return sum;
}

void Composite::accept(std::shared_ptr<BaseVisitor> visitor)
{
    for (auto& component : components_)
        component.second->accept(visitor);
}

std::unique_ptr<BaseMemento> Composite::createMemento() const
{
    auto memento = std::make_unique<CompositeMemento>();
    memento->set(std::make_unique<Composite>(*this));
    return memento;
}

void Composite::restoreMemento(std::unique_ptr<BaseMemento> memento)
{
    if (!memento)
        return;

    auto compositeMemento = static_cast<CompositeMemento *>(memento.get());
    auto componentPtr = compositeMemento->get();

    if (!componentPtr)
        return;

    auto restoredComposite = std::unique_ptr<Composite>(static_cast<Composite *>(componentPtr.release()));
    *this = *restoredComposite;
}

std::shared_ptr<Component> Composite::clone() const
{
    return std::make_shared<Composite>(*this);
}