#pragma once

#include <memory>

class Component;

class BaseMemento
{
protected:
    std::unique_ptr<Component> component_;  

    void set(std::unique_ptr<Component> component);
    std::unique_ptr<Component> get();
public:
    BaseMemento() = default;
    ~BaseMemento();
}; 