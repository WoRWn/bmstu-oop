#include "Edge.h"

size_t Edge::getFirst() const noexcept
{
    return firstInd_;
} 

size_t Edge::getSecond() const noexcept
{
    return secondInd_;
}

void Edge::setFirst(size_t first) noexcept
{
    firstInd_ = first;
}

void Edge::setSecond(size_t second) noexcept
{
    secondInd_ = second;
}

void Edge::set(size_t first, size_t second) noexcept
{
    firstInd_ = first;
    secondInd_ = second;
}