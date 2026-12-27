#include "CarcassModelBuilder.h"
#include "CarcassModel.h"
#include "Id.h"

CarcassModelBuilder::CarcassModelBuilder(const std::shared_ptr<CarcassModelReader> &reader_,
                                         const std::shared_ptr<BaseModelStructure> &structure_)
    : BaseModelBuilder(std::move(reader_)), structure_(std::move(structure_))
{ }

std::shared_ptr<Component> CarcassModelBuilder::buildComponent()
{
    return std::make_shared<CarcassModel>(structure_);
}

bool CarcassModelBuilder::buildVertices()
{
    if (!reader_ || !structure_)
        return false;

    auto vertices = reader_->readVertices();

    if (!vertices)
        return false;

    for (const auto& v : *vertices)
        structure_->addVertex(v);

    componentPart_ = static_cast<size_t>(CarcassModelBuildPartType::EDGES);
    return true;
}

bool CarcassModelBuilder::buildEdges()
{
    if (!reader_ || !structure_)
        return false;

    auto edges = reader_->readEdges();

    if (!edges)
        return false;

    for (const auto& e : *edges)
        structure_->addEdge(e);

    componentPart_ = static_cast<size_t>(CarcassModelBuildPartType::CENTER);
    return true;
}

bool CarcassModelBuilder::buildCenter()
{
    if (!structure_)
        return false;

    auto vertices = structure_->getVertices();

    if (vertices.empty())
    {
        structure_->setCenter(Vertex(0.0, 0.0, 0.0));
        return true;
    }
    
    Vertex center(0.0, 0.0, 0.0);
    for (const auto& v : vertices)
        center += v;
    center.setX(center.getX() / static_cast<double>(vertices.size()));
    center.setY(center.getY() / static_cast<double>(vertices.size()));
    center.setZ(center.getZ() / static_cast<double>(vertices.size()));
    structure_->setCenter(center);

    componentPart_ = static_cast<size_t>(CarcassModelBuildPartType::CENTER) + 1;
    return true;
}