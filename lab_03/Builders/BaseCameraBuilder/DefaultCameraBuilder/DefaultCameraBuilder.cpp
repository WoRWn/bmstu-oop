#include "DefaultCameraBuilder.h"
#include "DefaultCamera.h"
#include "DefaultCameraStructure.h"
#include "Id.h"

DefaultCameraBuilder::DefaultCameraBuilder(const std::shared_ptr<DefaultCameraReader> &reader, const std::shared_ptr<DefaultCameraStructure> &structure)
    : BaseCameraBuilder(reader), structure_(structure) {}

std::shared_ptr<Component> DefaultCameraBuilder::buildComponent()
{
    if (!structure_)
        return nullptr;
    return std::make_shared<DefaultCamera>(structure_);
}

bool DefaultCameraBuilder::buildViewPosition()
{
    if (!reader_ || !structure_)
        return false;

    auto viewPosition = reader_->readViewPosition();
    if (!viewPosition)
        return false;

    structure_->setViewPosition(*viewPosition);
    componentPart_ = static_cast<size_t>(DefaultCameraBuildPartType::VIEW_POSITION);
    return true;
}

bool DefaultCameraBuilder::buildForwardAxis()
{
    if (!reader_ || !structure_)
        return false;

    auto forwardAxis = reader_->readForwardAxis();
    if (!forwardAxis)
        return false;

    structure_->setForwardAxis(*forwardAxis);
    componentPart_ = static_cast<size_t>(DefaultCameraBuildPartType::FORWARD_AXIS);
    return true;
}

bool DefaultCameraBuilder::buildUpAxis()
{
    if (!reader_ || !structure_)
        return false;

    auto upAxis = reader_->readUpAxis();
    if (!upAxis)
        return false;

    structure_->setUpAxis(*upAxis);
    componentPart_ = static_cast<size_t>(DefaultCameraBuildPartType::UP_AXIS);
    return true;
}

bool DefaultCameraBuilder::buildNearPlane()
{
    if (!reader_ || !structure_)
        return false;

    auto nearPlane = reader_->readNearPlane();
    if (!nearPlane)
        return false;

    structure_->setNearPlane(*nearPlane);
    componentPart_ = static_cast<size_t>(DefaultCameraBuildPartType::NEAR_PLANE);
    return true;
}

bool DefaultCameraBuilder::buildFarPlane()
{
    if (!reader_ || !structure_)
        return false;

    auto farPlane = reader_->readFarPlane();
    if (!farPlane)
        return false;

    structure_->setFarPlane(*farPlane);
    componentPart_ = static_cast<size_t>(DefaultCameraBuildPartType::FAR_PLANE);
    return true;
}

bool DefaultCameraBuilder::buildFieldOfView()
{
    if (!reader_ || !structure_)
        return false;

    auto fov = reader_->readFieldOfView();
    if (!fov)
        return false;

    structure_->setFieldOfView(*fov);
    componentPart_ = static_cast<size_t>(DefaultCameraBuildPartType::FIELD_OF_VIEW);
    return true;
}
