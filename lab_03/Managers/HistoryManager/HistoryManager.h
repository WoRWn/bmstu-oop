#pragma once

#include <memory>

#include "BaseManager.h"
#include "Caretaker.h"

class HistoryManager : public BaseManager
{
private:
    std::unique_ptr<Caretaker> caretaker_;

    HistoryManager() = default;
public:
    static std::shared_ptr<HistoryManager> getInstance();

    HistoryManager(const HistoryManager &other) = delete;
    HistoryManager &operator=(const HistoryManager &other) = delete;

    ~HistoryManager() = default;

    size_t getHistoryLimit() const { return caretaker_->getLimit(); }
    bool hasState(size_t id) const;

    void saveState(size_t id);
    void restoreState(size_t id);

    void clearHistory() noexcept;
};