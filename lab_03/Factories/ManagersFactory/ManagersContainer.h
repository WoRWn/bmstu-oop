#pragma once

#include <map>
#include <memory>

#include "BaseManager.h"
#include "Id.h"

class ManagersContainer
{
private:
    std::map<ManagerId, std::shared_ptr<BaseManager>> managers;

    ManagersContainer() = default;
public:
    static std::shared_ptr<ManagersContainer> getInstance()
    {
        class Proxy : public ManagersContainer {};
        static std::shared_ptr<ManagersContainer> instance = std::make_shared<Proxy>();
        return instance;
    }

    ManagersContainer(const ManagersContainer &other) = delete;
    ManagersContainer &operator=(const ManagersContainer &other) = delete;

    ~ManagersContainer() = default;

    void registerManager(ManagerId id, std::shared_ptr<BaseManager> manager);

    std::shared_ptr<BaseManager> getManager(ManagerId id) const;

    template<typename TManager>
    std::shared_ptr<TManager> getManager(ManagerId id) const;

    bool hasManager(ManagerId id) const;

    size_t count() const { return managers.size(); }
};

#include "ManagersContainer.hpp"
