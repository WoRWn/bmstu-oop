#include "Caretaker.h"

std::unique_ptr<BaseMemento> Caretaker::getMemento(size_t id)
{
    for (auto it = mementos_.rbegin(); it != mementos_.rend(); ++it)
    {
        if (it->first == id)
        {
            auto memento = std::move(it->second);
            mementos_.erase(std::next(it).base());
            return memento;
        }
    }
    return nullptr;
}

void Caretaker::setMemento(size_t id, std::unique_ptr<BaseMemento> memento)
{
    if (!memento)
        return;

    mementos_.emplace_back(id, std::move(memento));
    while (mementos_.size() > limit_)
        mementos_.pop_front();
}

size_t Caretaker::getLimit() const noexcept
{
    return limit_;
}

void Caretaker::setLimit(size_t limit) noexcept
{
    limit_ = limit;
}

bool Caretaker::isEmpty() const noexcept
{   
    return mementos_.size() == 0;
}

bool Caretaker::hasMemento(size_t id) const noexcept
{
    for (auto it = mementos_.rbegin(); it != mementos_.rend(); ++it)
        if (it->first == id && it->second)
            return true;

    return false;
}

void Caretaker::clear() noexcept
{   
    mementos_.clear();
}