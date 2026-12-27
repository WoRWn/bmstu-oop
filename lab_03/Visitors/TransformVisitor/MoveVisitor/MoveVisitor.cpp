#include "MoveVisitor.h"

MoveVisitor::MoveVisitor(const MovingParams &params) noexcept 
    : TransformVisitor(TransformData(params)) {}
