#pragma once

#include <memory>

#include "BaseCamera.h"
#include "BaseVisitor.h"
#include "BaseCameraStructure.h"
#include "BaseModelStructure.h"
#include "BasePainter.h"
#include "BaseCenterStrategy.h"
#include "BaseProjectionStrategy.h"
#include "BaseRemovingInvisibleLinesStrategy.h"

class DrawVisitor : public BaseVisitor
{
private:
    std::shared_ptr<BasePainter> painter_;
    std::shared_ptr<BaseCamera> activeCamera_;
    std::shared_ptr<BaseCenterStrategy> centerStrategy_;
    std::shared_ptr<BaseProjectionStrategy> projectionStrategy_;
    std::shared_ptr<BaseRemovingInvisibleLinesStrategy> removingInvisibleLinesStrategy_;
    bool cullHiddenEdges_ = true;
public:
    DrawVisitor() = delete;
    DrawVisitor(std::shared_ptr<BaseCamera> activeCamera, 
        std::shared_ptr<BasePainter> painter,
        std::shared_ptr<BaseCenterStrategy> centerStrategy,
        std::shared_ptr<BaseProjectionStrategy> projectionStrategy,
        std::shared_ptr<BaseRemovingInvisibleLinesStrategy> removingInvisibleLinesStrategy,
        bool cullHiddenEdges = true);

    DrawVisitor(const DrawVisitor& other) = delete;
    DrawVisitor(DrawVisitor&& other) = default;

    DrawVisitor& operator=(const DrawVisitor& other) = delete;
    DrawVisitor& operator=(DrawVisitor&& other) = default;

    ~DrawVisitor() noexcept override = default;

    void visit(std::shared_ptr<BaseCameraStructure> structure) override;
    void visit(std::shared_ptr<BaseModelStructure> structure) override;
};