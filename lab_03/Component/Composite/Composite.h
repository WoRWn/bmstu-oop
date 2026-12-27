#pragma once

#include "Component.h"

class Composite final : public Component
{
private:
    ComponentsMap components_;
public:
    Composite() noexcept = default;
    explicit Composite(ComponentPtr first, ...);
    Composite(const Composite &other);
    Composite(Composite &&other);

    Composite &operator=(const Composite &other);
    Composite &operator=(Composite &&other);

    ~Composite() noexcept = default;

    iterator begin() override;
    iterator end() override;

    const_iterator cbegin() const override;
    const_iterator cend() const override;

    bool isComposite() const override { return true; }

    bool add(std::initializer_list<ComponentPtr> comp) override;
    bool remove(const_iterator &it) noexcept override;

    bool isVisible() const noexcept override { return true; }

    std::optional<Vertex> getCenter() const override;

    void accept(std::shared_ptr<BaseVisitor> visitor) override;

    std::unique_ptr<BaseMemento> createMemento() const override;
    void restoreMemento(std::unique_ptr<BaseMemento> memento) override;

    virtual std::shared_ptr<Component> clone() const override;
};
