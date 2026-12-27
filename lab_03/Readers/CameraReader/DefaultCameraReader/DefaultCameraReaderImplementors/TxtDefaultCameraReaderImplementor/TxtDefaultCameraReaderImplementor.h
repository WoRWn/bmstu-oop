#pragma once

#include "DefaultCameraReaderImplementor.h"

class TxtDefaultCameraReaderImplementor : public DefaultCameraReaderImplementor
{
public:
    explicit TxtDefaultCameraReaderImplementor(const std::string &filename);
    ~TxtDefaultCameraReaderImplementor() = default;

    Vertex readViewPosition() override;
    Vec3<double> readForwardAxis() override;
    Vec3<double> readUpAxis() override;
    double readFieldOfView() override;
    double readNearPlane() override;
    double readFarPlane() override;
};