#include "DrawVisitor.h"
#include "DefaultCamera.h"
#include "BaseRemovingInvisibleLinesStrategy.h"

#include <utility>
#include <vector>

DrawVisitor::DrawVisitor(std::shared_ptr<BaseCamera> activeCamera,
                         std::shared_ptr<BasePainter> painter,
                         std::shared_ptr<BaseCenterStrategy> centerStrategy,
                         std::shared_ptr<BaseProjectionStrategy> projectionStrategy,
                         std::shared_ptr<BaseRemovingInvisibleLinesStrategy> removingInvisibleLinesStrategy,
                         bool cullHiddenEdges):
    painter_(std::move(painter)),
    activeCamera_(std::move(activeCamera)),
    centerStrategy_(std::move(centerStrategy)),
    projectionStrategy_(std::move(projectionStrategy)),
    removingInvisibleLinesStrategy_(std::move(removingInvisibleLinesStrategy)),
    cullHiddenEdges_(cullHiddenEdges) {}

void DrawVisitor::visit(std::shared_ptr<BaseModelStructure> structure)
{
    if (!structure || !painter_ || !projectionStrategy_ || !centerStrategy_)
        return;
    if (cullHiddenEdges_ && !removingInvisibleLinesStrategy_)
        return;

    std::vector<Vertex> projected;
    std::shared_ptr<BaseCameraStructure> cameraStructure;

    if (activeCamera_)
    {
        auto camera = std::static_pointer_cast<DefaultCamera>(activeCamera_);
        if (camera)
            cameraStructure = camera->structure_;
    }

    const double width = static_cast<double>(painter_->getWidth());
    const double height = static_cast<double>(painter_->getHeight());
    const double aspectRatio = (height > 1e-9) ? (width / height) : 1.0;

    projectionStrategy_->prepare(projected, structure, cameraStructure, aspectRatio);
    centerStrategy_->prepare(projected, painter_->getWidth(), painter_->getHeight());

    const auto edges = structure->getEdges();
    if (cullHiddenEdges_ && removingInvisibleLinesStrategy_)
    {
        std::vector<BaseRemovingInvisibleLinesStrategy::Edge2D> visibleEdges;
        removingInvisibleLinesStrategy_->prepare(visibleEdges, projected, edges, activeCamera_);
        for (const auto& seg : visibleEdges)
            painter_->drawLine(seg.first, seg.second);
        return;
    }

    for (const auto& edge : edges)
    {
        size_t firstIdx = edge.getFirst();
        size_t secondIdx = edge.getSecond();

        if (firstIdx < projected.size() && secondIdx < projected.size())
            painter_->drawLine(projected[firstIdx], projected[secondIdx]);
    }
}

void DrawVisitor::visit(std::shared_ptr<BaseCameraStructure> structure)
{
    (void)structure;
}