#pragma once

#include "DefaultCameraReaderImplementor.h"

class ObjDefaultCameraReaderImplementor : public DefaultCameraReaderImplementor
{
public:
    explicit ObjDefaultCameraReaderImplementor(const std::string &filename);
    ~ObjDefaultCameraReaderImplementor() = default;

    Vertex readViewPosition() override;
    Vec3<double> readForwardAxis() override;
    Vec3<double> readUpAxis() override;
    double readFieldOfView() override;
    double readNearPlane() override;
    double readFarPlane() override;
};