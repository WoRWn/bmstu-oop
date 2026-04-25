#pragma once

#include <cstddef>

class Edge
{
private:
    size_t firstInd_;
    size_t secondInd_;
public:
    Edge() noexcept = default;
    Edge(size_t first, size_t second) noexcept : firstInd_(first), secondInd_(second) {}
    explicit Edge(const Edge &other) noexcept = default;
    Edge(Edge &&other) noexcept = default;

    ~Edge() noexcept = default;

    Edge &operator=(const Edge &other) noexcept = default;
    Edge &operator=(Edge &&other) noexcept = default;

    size_t getFirst() const noexcept; 
    size_t getSecond() const noexcept; 

    void setFirst(size_t first) noexcept;
    void setSecond(size_t second) noexcept;
    void set(size_t first, size_t second) noexcept;
};