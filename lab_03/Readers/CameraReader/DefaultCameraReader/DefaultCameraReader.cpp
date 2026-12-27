#include "DefaultCameraReader.h"

DefaultCameraReader::DefaultCameraReader(std::shared_ptr<DefaultCameraReaderImplementor> implementor)
    : implementor_(std::move(implementor)),
    viewPosition_(0.0, 0.0, 0.0),
    forwardAxis_(0.0, 0.0, -1.0),
    upAxis_(0.0, 1.0, 0.0),
    fieldOfView_(45.0),
    nearPlane_(0.1),
    farPlane_(1000.0)
{
}

std::optional<Vertex> DefaultCameraReader::readViewPosition()
{
    if (!implementor_)
        return std::nullopt;
    try
    {
        viewPosition_ = implementor_->readViewPosition();
        return viewPosition_;
    }
    catch (...)
    {
        return std::nullopt;
    }
}

std::optional<Vec3<double>> DefaultCameraReader::readForwardAxis()
{
    if (!implementor_)
        return std::nullopt;
    try
    {
        forwardAxis_ = implementor_->readForwardAxis();
        return forwardAxis_;
    }
    catch (...)
    {
        return std::nullopt;
    }
}

std::optional<Vec3<double>> DefaultCameraReader::readUpAxis()
{
    if (!implementor_)
        return std::nullopt;
    try
    {
        upAxis_ = implementor_->readUpAxis();
        return upAxis_;
    }
    catch (...)
    {
        return std::nullopt;
    }
}

std::optional<double> DefaultCameraReader::readFieldOfView()
{
    if (!implementor_)
        return std::nullopt;
    try
    {
        fieldOfView_ = implementor_->readFieldOfView();
        return fieldOfView_;
    }
    catch (...)
    {
        return std::nullopt;
    }
}

std::optional<double> DefaultCameraReader::readFov()
{
    return readFieldOfView();
}

std::optional<double> DefaultCameraReader::readNearPlane()
{
    if (!implementor_)
        return std::nullopt;
    try
    {
        nearPlane_ = implementor_->readNearPlane();
        return nearPlane_;
    }
    catch (...)
    {
        return std::nullopt;
    }
}

std::optional<double> DefaultCameraReader::readFarPlane()
{
    if (!implementor_)
        return std::nullopt;
    try
    {
        farPlane_ = implementor_->readFarPlane();
        return farPlane_;
    }
    catch (...)
    {
        return std::nullopt;
    }
}

