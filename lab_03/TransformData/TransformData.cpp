#include "TransformData.h"
#include "MovingParams.h"
#include "ScalingParams.h"
#include "RotationParams.h"

TransformData::TransformData(const Matrix<double> &matrix, TransformType type) noexcept
    : matrix_(matrix), type_(type) {}

TransformData::TransformData(const MovingParams &params)
    : matrix_(Matrix<double>::movingTransformation(params)), type_(TransformType::MOVE) {}

TransformData::TransformData(const ScalingParams &params)
    : matrix_(Matrix<double>::scalingTransformation(params)), type_(TransformType::SCALE) {}

TransformData::TransformData(const RotationParams &params)
    : matrix_(Matrix<double>::rotationTransformation(params)), type_(TransformType::ROTATE) {}
