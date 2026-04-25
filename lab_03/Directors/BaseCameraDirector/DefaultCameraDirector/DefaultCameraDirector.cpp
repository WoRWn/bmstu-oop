#include "DefaultCameraDirector.h"

#include "BaseCameraBuilder.h"

DefaultCameraDirector::DefaultCameraDirector(const std::shared_ptr<BaseReader> &reader, StructureType structureType)
    : BaseCameraDirector()
{
    builder_ = createBuilder(reader, ComponentType::CAMERA, structureType);
}

std::shared_ptr<Component> DefaultCameraDirector::create() const
{
    auto cameraBuilder = std::static_pointer_cast<BaseCameraBuilder>(builder_);

    if (!cameraBuilder)
        return nullptr;

    cameraBuilder->buildViewPosition();

    return cameraBuilder->getComponent();
}