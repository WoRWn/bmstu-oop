#include "ReaderSolution.h"

#include <filesystem>

ReaderSolution::ReaderSolution(std::initializer_list<std::pair<Pair, CreateCreator>> list) : callbacks_()
{
    for (const auto& item : list)
        callbacks_[item.first] = item.second;
}

bool ReaderSolution::registrateCreator(const std::string& filename, ComponentType componentType, CreateCreator factory)
{
    const Pair key = {filename, componentType};

    if (!factory || callbacks_.contains(key))
        return false;

    callbacks_[key] = factory;
    return true;
}

std::unique_ptr<BaseReaderCreator> ReaderSolution::createCreator(const std::string &filename, ComponentType componentType) const
{
    auto extension = std::filesystem::path(filename).extension().string();

    if (!extension.empty() && extension.front() == '.')
        extension = extension.substr(1);

    const Pair key = {extension, componentType};

    if (!callbacks_.contains(key))
        return nullptr;

    return callbacks_.at(key)();
}