#pragma once

#include "../TransformVisitor.h"
#include "MovingParams.h"

class MoveVisitor final : public TransformVisitor
{
public:
    MoveVisitor() noexcept = delete;
    explicit MoveVisitor(const MovingParams &params) noexcept;
    ~MoveVisitor() noexcept override = default;
};
