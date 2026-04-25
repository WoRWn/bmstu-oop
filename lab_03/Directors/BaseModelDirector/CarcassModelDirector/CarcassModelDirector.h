#pragma once 

#include <memory>

#include "BaseModelDirector.h"
#include "Component.h"

class CarcassModelDirector : public BaseModelDirector
{
public:
    CarcassModelDirector() = delete;
    explicit CarcassModelDirector(const std::shared_ptr<BaseReader> &reader, StructureType structureType);

    ~CarcassModelDirector() override = default;

    std::shared_ptr<Component> create() const override;
};