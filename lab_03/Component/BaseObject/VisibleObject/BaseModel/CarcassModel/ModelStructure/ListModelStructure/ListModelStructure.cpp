#include "ListModelStructure.h"

ListModelStructure::ListModelStructure(const ListModelStructure &other)
    : vertices_(other.vertices_), edges_(other.edges_) {}

ListModelStructure::ListModelStructure(ListModelStructure &&other)
    : vertices_(std::move(other.vertices_)), edges_(std::move(other.edges_)) {}

ListModelStructure &ListModelStructure::operator=(const ListModelStructure &other)
{
    if (this != &other) 
    {
        vertices_ = other.vertices_;
        edges_ = other.edges_;
    }
    return *this;
}

ListModelStructure &ListModelStructure::operator=(ListModelStructure &&other)
{
    if (this != &other) 
    {
        vertices_ = std::move(other.vertices_);
        edges_ = std::move(other.edges_);
    }
    return *this;
}

void ListModelStructure::transform(const TransformData &transformData)
{
    const Matrix<double> &matrix = transformData.getMatrix();
    for (auto &vertex : vertices_) 
        vertex = matrix * vertex;
}

void ListModelStructure::addVertex(const Vertex &vertex)
{
    vertices_.push_back(vertex);
}

void ListModelStructure::addEdge(const Edge &edge)
{
    edges_.push_back(edge);
}

std::vector<Vertex> ListModelStructure::getVertices() const
{
    return vertices_;
}

std::vector<Edge> ListModelStructure::getEdges() const
{
    return edges_;
}

std::shared_ptr<BaseModelStructure> ListModelStructure::clone() const
{
    return std::make_shared<ListModelStructure>(*this);
}
