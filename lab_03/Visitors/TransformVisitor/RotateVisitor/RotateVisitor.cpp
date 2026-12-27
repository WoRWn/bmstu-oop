#include "RotateVisitor.h"

RotateVisitor::RotateVisitor(const RotationParams &params) noexcept 
    : TransformVisitor(TransformData(params)) {}
