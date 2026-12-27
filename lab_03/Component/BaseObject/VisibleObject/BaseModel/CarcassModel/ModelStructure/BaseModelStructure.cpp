#include "BaseModelStructure.h"

void BaseModelStructure::setCenter(const Vertex &center) noexcept
{
    center_ = center;
}

Vertex BaseModelStructure::getCenter() const noexcept
{
    return center_;
}