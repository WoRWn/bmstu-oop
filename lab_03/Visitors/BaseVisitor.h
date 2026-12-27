#pragma once

#include <memory>

#include "BaseCameraStructure.h"
#include "BaseModelStructure.h"

class BaseVisitor
{
public:
    BaseVisitor() noexcept = default;
    virtual ~BaseVisitor() noexcept = default;

    virtual void visit(std::shared_ptr<BaseCameraStructure> structure) = 0;
    virtual void visit(std::shared_ptr<BaseModelStructure> structure) = 0;
};