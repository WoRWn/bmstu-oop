#pragma once

#include <memory>

#include "BaseBuilder.h"
#include "DefaultCameraReader.h"

class BaseCameraBuilder : public BaseBuilder
{
protected:
    std::shared_ptr<DefaultCameraReader> reader_;
public:
    BaseCameraBuilder() = delete;
    explicit BaseCameraBuilder(const std::shared_ptr<DefaultCameraReader> &reader);
    virtual ~BaseCameraBuilder() = default;

    virtual bool buildViewPosition() = 0;
    virtual bool buildForwardAxis() = 0;
    virtual bool buildUpAxis() = 0;
    virtual bool buildNearPlane() = 0;
    virtual bool buildFarPlane() = 0;
    virtual bool buildFieldOfView() = 0;
};