#include "BaseCameraStructure.h"

BaseCameraStructure::BaseCameraStructure(const BaseCameraStructure &other)
    : viewPosition_(other.viewPosition_),
      forwardAxis_(other.forwardAxis_),
      upAxis_(other.upAxis_),
      fieldOfView_(other.fieldOfView_),
      nearPlane_(other.nearPlane_),
      farPlane_(other.farPlane_) {}

BaseCameraStructure::BaseCameraStructure(BaseCameraStructure &&other)
    : viewPosition_(std::move(other.viewPosition_)),
      forwardAxis_(std::move(other.forwardAxis_)),
      upAxis_(std::move(other.upAxis_)),
      fieldOfView_(other.fieldOfView_),
      nearPlane_(other.nearPlane_),
      farPlane_(other.farPlane_) {}

BaseCameraStructure &BaseCameraStructure::operator=(const BaseCameraStructure &other)
{
    if (this != &other)
    {
        viewPosition_ = other.viewPosition_;
        forwardAxis_ = other.forwardAxis_;
        upAxis_ = other.upAxis_;
        fieldOfView_ = other.fieldOfView_;
        nearPlane_ = other.nearPlane_;
        farPlane_ = other.farPlane_;
    }
    return *this;
}

BaseCameraStructure &BaseCameraStructure::operator=(BaseCameraStructure &&other)
{
    if (this != &other)
    {
        viewPosition_ = std::move(other.viewPosition_);
        forwardAxis_ = std::move(other.forwardAxis_);
        upAxis_ = std::move(other.upAxis_);
        fieldOfView_ = other.fieldOfView_;
        nearPlane_ = other.nearPlane_;
        farPlane_ = other.farPlane_;
    }
    return *this;
}

const Vertex &BaseCameraStructure::getViewPosition() const noexcept
{
    return viewPosition_;
}

const Vec3<double> &BaseCameraStructure::getForwardAxis() const noexcept
{
    return forwardAxis_;
}

const Vec3<double> &BaseCameraStructure::getUpAxis() const noexcept
{
    return upAxis_;
}

double BaseCameraStructure::getFieldOfView() const noexcept
{
    return fieldOfView_;
}

double BaseCameraStructure::getnearPlane() const noexcept
{
    return nearPlane_;
}

double BaseCameraStructure::getFarPlane() const noexcept
{
    return farPlane_;
}

void BaseCameraStructure::setViewPosition(const Vertex &position) noexcept
{
    viewPosition_ = position;
}

void BaseCameraStructure::setForwardAxis(const Vec3<double> &forwardAxis) noexcept
{
    forwardAxis_ = forwardAxis;
}

void BaseCameraStructure::setUpAxis(const Vec3<double> &upAxis) noexcept
{
    upAxis_ = upAxis;
}

void BaseCameraStructure::setFieldOfView(double fieldOfView) noexcept
{
    fieldOfView_ = fieldOfView;
}

void BaseCameraStructure::setNearPlane(double nearPlane) noexcept
{
    nearPlane_ = nearPlane;
}

void BaseCameraStructure::setFarPlane(double farPlane) noexcept
{
    farPlane_ = farPlane;
}