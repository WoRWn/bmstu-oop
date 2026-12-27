#include "TransformVisitor.h"

TransformVisitor::TransformVisitor(const TransformData &transformData) noexcept : transformData_(transformData) {}

TransformVisitor::~TransformVisitor() noexcept = default;

void TransformVisitor::visit(std::shared_ptr<BaseModelStructure> structure)
{
    if (structure)
        structure->transform(transformData_);
}

void TransformVisitor::visit(std::shared_ptr<BaseCameraStructure> structure)
{
    if (structure)
        structure->transform(transformData_);
}
