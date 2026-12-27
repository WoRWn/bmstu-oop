#pragma once

#include "Vec3.h"

class MovingParams final
{
private:
    Vec3<double> shift_;
public:
    MovingParams() noexcept = default;
    MovingParams(double dx, double dy, double dz) noexcept;
    explicit MovingParams(const Vec3<double> &vector) noexcept;
    ~MovingParams() noexcept = default;

    double getDx() const noexcept;
    double getDy() const noexcept;
    double getDz() const noexcept;
};