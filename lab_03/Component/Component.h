#pragma once

#include <map>
#include <cstddef>
#include <memory>
#include <initializer_list>
#include <optional>

#include "BaseVisitor.h"
#include "Memento.h"

class Component;
using ComponentPtr = std::shared_ptr<Component>;
using ComponentsMap = std::map<size_t, ComponentPtr>;

class Component
{
public:
    using value_type = ComponentPtr;
    using size_type = size_t;
    using iterator = ComponentsMap::iterator;
    using const_iterator = ComponentsMap::const_iterator;

    virtual ~Component() = default;

    virtual iterator begin() { return iterator(); }
    virtual iterator end() { return iterator(); }

    virtual const_iterator cbegin() const { return const_iterator(); }
    virtual const_iterator cend() const { return const_iterator(); }

    virtual bool isComposite() const { return false; }

    virtual bool add(std::initializer_list<ComponentPtr> comp) { return false; }
    virtual bool remove(const_iterator &it) { return false; };

    virtual bool isVisible() const noexcept { return true; }

    virtual std::optional<Vertex> getCenter() const { return std::nullopt; }

    virtual void accept(std::shared_ptr<BaseVisitor> visitor) = 0;

    virtual std::unique_ptr<BaseMemento> createMemento() const = 0;
    virtual void restoreMemento(std::unique_ptr<BaseMemento> memento) = 0;

    virtual std::shared_ptr<Component> clone() const = 0;
};
