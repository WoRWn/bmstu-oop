#include "CarcassModelReader.h"

CarcassModelReader::CarcassModelReader(std::shared_ptr<CarcassModelReaderImplementor> implementor):
    implementor_(std::move(implementor))
{ }

std::shared_ptr<std::vector<Vertex>> CarcassModelReader::readVertices()
{
    if (!vertices_.empty())
        return std::make_shared<std::vector<Vertex>>(vertices_);

    if (!implementor_)
        return std::make_shared<std::vector<Vertex>>();

    auto values = implementor_->readVertices();

    if (values)
        vertices_ = *values;

    return std::make_shared<std::vector<Vertex>>(vertices_);
}

std::shared_ptr<std::vector<Edge>> CarcassModelReader::readEdges()
{
    if (!edges_.empty())
        return std::make_shared<std::vector<Edge>>(edges_);

    if (!implementor_)
        return std::make_shared<std::vector<Edge>>();

    auto values = implementor_->readEdges();
    if (values)
        edges_ = *values;
    return std::make_shared<std::vector<Edge>>(edges_);
}