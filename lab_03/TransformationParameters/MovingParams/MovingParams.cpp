#include "MovingParams.h"

MovingParams::MovingParams(double dx, double dy, double dz) noexcept : shift_(dx, dy, dz) {}

MovingParams::MovingParams(const Vec3<double> &vector) noexcept : shift_(vector) {}


double MovingParams::getDx() const noexcept
{
    return shift_.getDx();
}

double MovingParams::getDy() const noexcept
{
    return shift_.getDy();
}

double MovingParams::getDz() const noexcept
{
    return shift_.getDz();
}