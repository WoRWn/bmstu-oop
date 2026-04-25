#pragma once

#include <cstddef>

class BaseGraphicsScene
{
public:
    virtual ~BaseGraphicsScene() = default;

    virtual void clear() = 0;
    virtual size_t width() const noexcept = 0;
    virtual size_t height() const noexcept = 0;
};