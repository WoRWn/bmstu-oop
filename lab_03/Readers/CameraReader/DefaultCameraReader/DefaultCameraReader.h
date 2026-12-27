#pragma once

#include "DefaultCameraReaderImplementor.h"
#include "BaseCameraReader.h"
#include "Vertex.h"
#include <memory>
#include <optional>
#include "Vec3.h"

class DefaultCameraReader: public BaseCameraReader 
{
private:
    std::shared_ptr<DefaultCameraReaderImplementor> implementor_;

    Vertex viewPosition_;
    Vec3<double> forwardAxis_;
    Vec3<double> upAxis_;
    double fieldOfView_;
    double nearPlane_;
    double farPlane_;
public:
    DefaultCameraReader() = delete;
    explicit DefaultCameraReader(std::shared_ptr<DefaultCameraReaderImplementor> implementor);
    ~DefaultCameraReader() = default;

    std::optional<Vertex> readViewPosition();
    std::optional<Vec3<double>> readForwardAxis();
    std::optional<Vec3<double>> readUpAxis();
    std::optional<double> readFieldOfView();
    std::optional<double> readFov();
    std::optional<double> readNearPlane();
    std::optional<double> readFarPlane();
};