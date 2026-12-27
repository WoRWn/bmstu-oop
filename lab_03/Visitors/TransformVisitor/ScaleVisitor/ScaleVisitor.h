#pragma once

#include "../TransformVisitor.h"
#include "ScalingParams.h"

class ScaleVisitor final : public TransformVisitor
{
public:
    ScaleVisitor() noexcept = delete;
    explicit ScaleVisitor(const ScalingParams &params) noexcept;
    ~ScaleVisitor() noexcept override = default;
};
