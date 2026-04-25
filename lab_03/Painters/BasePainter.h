#pragma once

#include <cstddef>

#include "Vertex.h"

class BasePainter
{
protected:
    size_t sceneWidth;
    size_t sceneHeight;
public:
    virtual ~BasePainter() = default;

    virtual void drawLine(const Vertex &vertex1, const Vertex &vertex2) = 0;
    virtual void clearScene() = 0;

    size_t getWidth() const noexcept { return sceneWidth; }
    size_t getHeight() const noexcept { return sceneHeight; }
};