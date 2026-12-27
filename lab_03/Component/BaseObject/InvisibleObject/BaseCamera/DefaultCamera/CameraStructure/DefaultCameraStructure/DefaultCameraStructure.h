#pragma once

#include <memory>

#include "BaseCameraStructure.h"

class DefaultCameraStructure final : public BaseCameraStructure
{
public:
    DefaultCameraStructure() = default;
    explicit DefaultCameraStructure(const DefaultCameraStructure &other);
    DefaultCameraStructure(DefaultCameraStructure &&other);

    DefaultCameraStructure &operator=(const DefaultCameraStructure &other);
    DefaultCameraStructure &operator=(DefaultCameraStructure &&other);

    ~DefaultCameraStructure() override = default;

    void transform(const TransformData &transformData) override;

    const Matrix<double> getLookMatrix() const noexcept override;
    const Matrix<double> getProjectionMatrix(double aspectRatio) const noexcept override;

    std::shared_ptr<BaseCameraStructure> clone() const override;
};