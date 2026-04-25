#pragma once

#include "Vertex.h"
#include <fstream>
#include <string>
#include "Vec3.h"

class DefaultCameraReaderImplementor
{
protected:
    std::ifstream file_;
public:
    DefaultCameraReaderImplementor() = delete;
    explicit DefaultCameraReaderImplementor(const std::string &filename);
    virtual ~DefaultCameraReaderImplementor() = default;

    virtual Vertex readViewPosition() = 0;
    virtual Vec3<double> readForwardAxis() = 0;
    virtual Vec3<double> readUpAxis() = 0;
    virtual double readFieldOfView() = 0;
    virtual double readNearPlane() = 0;
    virtual double readFarPlane() = 0;
};