#pragma once 

#include <memory>

#include "BaseCameraDirector.h"
#include "Component.h"
#include "BaseBuilder.h"

class DefaultCameraDirector : public BaseCameraDirector
{
public:
    DefaultCameraDirector() = delete;
    explicit DefaultCameraDirector(const std::shared_ptr<BaseReader> &reader, StructureType structureType);

    ~DefaultCameraDirector() override = default;

    std::shared_ptr<Component> create() const override;
};