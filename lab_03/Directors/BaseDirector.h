#pragma once

#include <memory>

#include "BaseBuilder.h"
#include "Component.h"
#include "BuilderSolution.h"

class BaseDirector 
{
protected:
    std::shared_ptr<BaseBuilder> builder_;
    std::shared_ptr<BuilderSolution> builderSolution_;

    std::shared_ptr<BaseBuilder> createBuilder(const std::shared_ptr<BaseReader> &reader, ComponentType componentType, StructureType structureType) const;
public:
    explicit BaseDirector(std::shared_ptr<BuilderSolution> builderSolution = nullptr);
    virtual ~BaseDirector() = default;

    virtual std::shared_ptr<Component> create() const = 0;
};