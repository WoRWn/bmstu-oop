#pragma once

#include <memory>

#include "BaseCameraBuilder.h"
#include "DefaultCameraStructure.h"
#include "DefaultCameraReader.h"

class DefaultCameraBuilder : public BaseCameraBuilder
{
private:
    std::shared_ptr<DefaultCameraStructure> structure_;

    std::shared_ptr<Component> buildComponent() override;
public:
    DefaultCameraBuilder() = delete;
    explicit DefaultCameraBuilder(const std::shared_ptr<DefaultCameraReader> &reader, const std::shared_ptr<DefaultCameraStructure> &structure);

    ~DefaultCameraBuilder() override = default;

    bool buildViewPosition() override;
    bool buildForwardAxis() override;
    bool buildUpAxis() override;
    bool buildNearPlane() override;
    bool buildFarPlane() override;
    bool buildFieldOfView() override;
};