#pragma once

#include <initializer_list>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include "Id.h"
#include "ReaderCreators.h"

class ReaderSolution 
{
public: 
    using CreateCreator = std::unique_ptr<BaseReaderCreator>(*)();
    using Pair = std::pair<std::string, ComponentType>;
    using CallBackMap = std::map<Pair, CreateCreator>;
private:
    CallBackMap callbacks_;
public:
    ReaderSolution() = default;
    ReaderSolution(std::initializer_list<std::pair<Pair, CreateCreator>>);
    ~ReaderSolution() = default;

    bool registrateCreator(const std::string& finename, ComponentType componentType, CreateCreator factory);

    std::unique_ptr<BaseReaderCreator> createCreator(const std::string &filename, ComponentType componentType) const;
};