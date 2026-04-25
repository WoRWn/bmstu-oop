#pragma once

#include "../TransformVisitor.h"
#include "RotationParams.h"

class RotateVisitor final : public TransformVisitor
{
public:
    RotateVisitor() noexcept = delete;
    explicit RotateVisitor(const RotationParams &params) noexcept;
    ~RotateVisitor() noexcept override = default;
};
