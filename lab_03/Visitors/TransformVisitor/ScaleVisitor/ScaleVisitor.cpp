#include "ScaleVisitor.h"

ScaleVisitor::ScaleVisitor(const ScalingParams &params) noexcept 
    : TransformVisitor(TransformData(params)) {}
