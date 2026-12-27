#pragma once

#include <memory>
#include <deque>

#include "Memento.h"

class Caretaker
{
private:
    std::deque<std::pair<size_t, std::unique_ptr<BaseMemento>>> mementos_;
    size_t limit_ = 50;
public:
    Caretaker() = default;
    ~Caretaker() = default;

    std::unique_ptr<BaseMemento> getMemento(size_t id);
    void setMemento(size_t id, std::unique_ptr<BaseMemento> memento);

    size_t getLimit() const noexcept;
    void setLimit(size_t limit) noexcept;

    bool isEmpty() const noexcept;
    bool hasMemento(size_t id) const noexcept;
    void clear() noexcept;
};