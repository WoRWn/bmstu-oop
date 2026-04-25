#pragma once

#include <memory>

#include "Vertex.h"
#include "Vec3.h"
#include "Matrix.h"
#include "TransformData.h"

class BaseCameraStructure
{
protected:
    Vertex viewPosition_{0, 0, 400};

    Vec3<double> forwardAxis_{0, 0, -1};
    Vec3<double> upAxis_{0, 1, 0};

    double fieldOfView_{60.0};
    double nearPlane_{0.1};
    double farPlane_{2000.0};
public:
    BaseCameraStructure() = default;
    explicit BaseCameraStructure(const BaseCameraStructure &other);
    BaseCameraStructure(BaseCameraStructure &&other);

    BaseCameraStructure &operator=(const BaseCameraStructure &other);
    BaseCameraStructure &operator=(BaseCameraStructure &&other);

    virtual ~BaseCameraStructure() = default;

    virtual void transform(const TransformData &transformData) = 0;

    virtual const Vertex &getViewPosition() const noexcept;
    virtual const Vec3<double> &getForwardAxis() const noexcept;
    virtual const Vec3<double> &getUpAxis() const noexcept;

    virtual double getFieldOfView() const noexcept;
    virtual double getnearPlane() const noexcept;
    virtual double getFarPlane() const noexcept;  
    
    virtual const Matrix<double> getLookMatrix() const noexcept = 0;
    virtual const Matrix<double> getProjectionMatrix(double aspectRatio) const noexcept = 0;

    virtual void setViewPosition(const Vertex &position) noexcept;
    virtual void setForwardAxis(const Vec3<double> &forwardAxis) noexcept;
    virtual void setUpAxis(const Vec3<double> &upAxis) noexcept;
    virtual void setFieldOfView(double fieldOfView) noexcept;
    virtual void setNearPlane(double nearPlane) noexcept;
    virtual void setFarPlane(double farPlane) noexcept;

    virtual std::shared_ptr<BaseCameraStructure> clone() const = 0;
};