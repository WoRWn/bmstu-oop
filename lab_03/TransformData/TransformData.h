#pragma once

#include "Matrix.h"
#include "TransformType.h"

class MovingParams;
class ScalingParams;
class RotationParams;

class TransformData
{
private:
    Matrix<double> matrix_;
    TransformType type_;

public:
    TransformData() = default;
    explicit TransformData(const Matrix<double> &matrix, TransformType type = TransformType::GENERIC) noexcept;
    explicit TransformData(const MovingParams &params);
    explicit TransformData(const ScalingParams &params);
    explicit TransformData(const RotationParams &params);

    TransformData(const TransformData &other) = default;
    TransformData(TransformData &&other) noexcept = default;

    TransformData &operator=(const TransformData &other) = default;
    TransformData &operator=(TransformData &&other) noexcept = default;

    ~TransformData() noexcept = default;

    const Matrix<double> &getMatrix() const noexcept { return matrix_; }
    TransformType getTransformType() const noexcept { return type_; }

    bool isMoveType() const noexcept { return type_ == TransformType::MOVE; }
    bool isScaleType() const noexcept { return type_ == TransformType::SCALE; }
    bool isRotateType() const noexcept { return type_ == TransformType::ROTATE; }
    bool isGenericType() const noexcept { return type_ == TransformType::GENERIC; }
};
