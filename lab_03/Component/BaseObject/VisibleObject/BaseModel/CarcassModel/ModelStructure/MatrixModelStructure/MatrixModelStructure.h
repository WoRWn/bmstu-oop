#pragma once

#include <vector>

#include "BaseModelStructure.h"

class MatrixModelStructure final : public BaseModelStructure
{
private:
    std::vector<Vertex> vertices_;
    std::vector<std::vector<bool>> adjacencyMatrix_;
public:
    MatrixModelStructure() noexcept = default;
    explicit MatrixModelStructure(const MatrixModelStructure &other);
    MatrixModelStructure(MatrixModelStructure &&other);

    MatrixModelStructure &operator=(const MatrixModelStructure &other);
    MatrixModelStructure &operator=(MatrixModelStructure &&other);

    ~MatrixModelStructure() noexcept override = default;

    void transform(const TransformData &transformData) override;

    void addVertex(const Vertex &vertex) override;
    void addEdge(const Edge &edge) override;

    std::vector<Vertex> getVertices() const override;
    std::vector<Edge> getEdges() const override;

    std::shared_ptr<BaseModelStructure> clone() const override;
};