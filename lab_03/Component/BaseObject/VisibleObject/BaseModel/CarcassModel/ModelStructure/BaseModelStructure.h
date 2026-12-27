#pragma once

#include <vector>
#include <memory>

#include "Vertex.h"
#include "Edge.h"
#include "TransformData.h"

class BaseModelStructure
{
protected:
    Vertex center_;
public:
    BaseModelStructure() noexcept = default;
    explicit BaseModelStructure(const BaseModelStructure &other) noexcept = default;
    BaseModelStructure(BaseModelStructure &&other) noexcept = default;

    BaseModelStructure &operator=(const BaseModelStructure &other) noexcept = default;
    BaseModelStructure &operator=(BaseModelStructure &&other) noexcept = default;

    virtual ~BaseModelStructure() noexcept = default;

    virtual void transform(const TransformData &transformData) = 0;

    virtual void addVertex(const Vertex &vertex) = 0;
    virtual void addEdge(const Edge &edge) = 0;

    virtual std::vector<Vertex> getVertices() const = 0;
    virtual std::vector<Edge> getEdges() const = 0;

    void setCenter(const Vertex &center) noexcept;
    Vertex getCenter() const noexcept;

    virtual std::shared_ptr<BaseModelStructure> clone() const = 0;
};  