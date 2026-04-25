#include "MatrixModelStructure.h"

MatrixModelStructure::MatrixModelStructure(const MatrixModelStructure &other) 
    : vertices_(other.vertices_), adjacencyMatrix_(other.adjacencyMatrix_) {}

MatrixModelStructure::MatrixModelStructure(MatrixModelStructure &&other) 
    : vertices_(std::move(other.vertices_)), adjacencyMatrix_(std::move(other.adjacencyMatrix_)) {}

MatrixModelStructure &MatrixModelStructure::operator=(const MatrixModelStructure &other)
{
    if (this != &other) 
    {
        vertices_ = other.vertices_;
        adjacencyMatrix_ = other.adjacencyMatrix_;
    }
    return *this;
}

MatrixModelStructure &MatrixModelStructure::operator=(MatrixModelStructure &&other)
{
    if (this != &other) 
    {
        vertices_ = std::move(other.vertices_);
        adjacencyMatrix_ = std::move(other.adjacencyMatrix_);
    }
    return *this;
}

void MatrixModelStructure::transform(const TransformData &transformData)
{
    const Matrix<double> &matrix = transformData.getMatrix();
    for (auto &vertex : vertices_)
        vertex = matrix * vertex;
}

void MatrixModelStructure::addVertex(const Vertex &vertex)
{
    size_t n = vertices_.size();
    vertices_.push_back(vertex);
    
    for (auto &row : adjacencyMatrix_) 
        row.push_back(false);
    
    std::vector<bool> newRow(n + 1, false);
    adjacencyMatrix_.push_back(newRow);
}

void MatrixModelStructure::addEdge(const Edge &edge)
{
    size_t first = edge.getFirst();
    size_t second = edge.getSecond();
    
    if (first < adjacencyMatrix_.size() && second < adjacencyMatrix_.size()) 
    {
        adjacencyMatrix_[first][second] = true;
        adjacencyMatrix_[second][first] = true;
    }
}

std::vector<Vertex> MatrixModelStructure::getVertices() const
{
    return vertices_;
}

std::vector<Edge> MatrixModelStructure::getEdges() const
{
    std::vector<Edge> edges;
    size_t n = adjacencyMatrix_.size();
    
    for (size_t i = 0; i < n; ++i) 
        for (size_t j = i + 1; j < n; ++j)
            if (adjacencyMatrix_[i][j])
                edges.push_back({i, j});
    
    return edges;
}

std::shared_ptr<BaseModelStructure> MatrixModelStructure::clone() const
{
    return std::make_shared<MatrixModelStructure>(*this);
}