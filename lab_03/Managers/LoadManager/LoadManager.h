#pragma once

#include <memory>

#include "BaseManager.h"
#include "LoadRequest.h"
#include "ReaderSolution.h"
#include "DirectorSolution.h"

class LoadManager : public BaseManager
{
private:
    std::shared_ptr<ReaderSolution> readerSolution;
    std::shared_ptr<DirectorSolution> directorSolution;

    LoadManager();
public:
    static std::shared_ptr<LoadManager> getInstance();

    LoadManager(const LoadManager &other) = delete;
    LoadManager &operator=(const LoadManager &other) = delete;

    ~LoadManager() = default;

    void loadComponent(size_t id, const LoadRequest &request);
};
