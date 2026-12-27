#pragma once

#include <memory>

#include "BaseVisitor.h"
#include "BaseCameraStructure.h"
#include "BaseModelStructure.h"
#include "TransformData.h"

class TransformVisitor : public BaseVisitor
{
protected:
    TransformData transformData_;
public:
    TransformVisitor() = delete;
    explicit TransformVisitor(const TransformData &transformData) noexcept;
    TransformVisitor(const TransformVisitor& other) = default;
    TransformVisitor(TransformVisitor&& other) = default;

    virtual ~TransformVisitor() noexcept = 0;

    TransformVisitor& operator=(const TransformVisitor& other) = default;
    TransformVisitor& operator=(TransformVisitor&& other) = default;

    void visit(std::shared_ptr<BaseCameraStructure> structure) override;
    void visit(std::shared_ptr<BaseModelStructure> structure) override;
};