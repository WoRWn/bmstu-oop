#pragma once

#include <vector>

#include "BaseModelStructure.h"

class ListModelStructure final : public BaseModelStructure
{
private:
    std::vector<Vertex> vertices_;
    std::vector<Edge> edges_;
public:
    ListModelStructure() noexcept = default;
    explicit ListModelStructure(const ListModelStructure &other);
    ListModelStructure(ListModelStructure &&other);

    ListModelStructure &operator=(const ListModelStructure &other);
    ListModelStructure &operator=(ListModelStructure &&other);

    ~ListModelStructure() noexcept override = default;

    void transform(const TransformData &transformData) override;

    void addVertex(const Vertex &vertex) override;
    void addEdge(const Edge &edge) override;

    std::vector<Vertex> getVertices() const override;
    std::vector<Edge> getEdges() const override;

    std::shared_ptr<BaseModelStructure> clone() const override;
};